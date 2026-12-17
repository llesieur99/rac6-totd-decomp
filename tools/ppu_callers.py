"""Evidence about a function's result from the code of its callers.

Keep observations separate by instruction site and by caller. Only a
direct, unmodified result (possibly zero-extended) can supply a base.
Nothing here decides whether a proposed source matches.
"""
from __future__ import annotations

from dataclasses import dataclass, field

WIDTHS = {"unsigned char": 1, "signed char": 1, "unsigned short": 2, "short": 2,
          "int": 4, "unsigned int": 4, "float": 4, "void *": 4,
          "double": 8, "unsigned long long": 8, "long long": 8}


def result_id(node):
    if node is None:
        return None
    if node.kind == "Z":
        node = node.args[0]
    return node.args[0] if node.kind == "C" else None


@dataclass
class Callers:
    # target -> byte offset -> access type -> distinct caller addresses
    fields: dict = field(default_factory=dict)
    # (target, argument index) -> callee producing the value -> callers
    arguments: dict = field(default_factory=dict)
    # The address in a word field was subsequently dereferenced.
    dereferenced: dict = field(default_factory=dict)

    def observe(self, fn):
        def origin(node):
            call = fn.calls.get(result_id(node))
            return call["target"] if call else None

        for events in fn.events.values():
            for event in events:
                if event[0] == "load":
                    typ, base, offset = event[1].args
                elif event[0] == "store":
                    typ, base, offset = event[1:4]
                else:
                    continue
                if base.kind == "A":
                    base, displacement = base.args
                    offset += displacement
                if base.kind == "Z":
                    base = base.args[0]
                if base.kind == "L" and base.args[0] == "unsigned int":
                    source = origin(base.args[1])
                    if source is not None:
                        self.dereferenced.setdefault((source, base.args[2]), set()).add(fn.address)
                target = origin(base)
                if target is not None and offset >= 0:
                    types = self.fields.setdefault(target, {}).setdefault(offset, {})
                    types.setdefault(typ, set()).add(fn.address)
        for call in fn.calls.values():
            if call["target"] is None:
                continue
            # Restrict this evidence to registers actually passed, not
            # unrelated values still live in the rest of the snapshot.
            for i in range(min(8, call["arity"][0])):
                node = call["snap"].get(i)
                source = origin(node)
                if source is not None:
                    key = (call["target"], i)
                    self.arguments.setdefault(key, {}).setdefault(source, set()).add(fn.address)

    def layout(self, callee):
        """Corroborated fields. Suppress conflicting types, misalignment
        and either side of an overlap, including single-site observations."""
        fields = self.fields.get(callee, {})
        out = {}
        for at, types in sorted(fields.items()):
            if len(types) != 1:
                continue
            typ, callers = next(iter(types.items()))
            width = WIDTHS.get(typ)
            if not width or at % width or len(callers) < 2:
                continue
            if any(other != at and other < at + width and
                   at < other + max(WIDTHS.get(t, 16) for t in views)
                   for other, views in fields.items()):
                continue
            used = self.dereferenced.get((callee, at), set())
            if typ == "unsigned int" and len(used & callers) >= 2:
                typ = "void *"
            out[at] = {"type": typ, "callers": sorted(callers), "dereferenced": sorted(used)}
        return out

    def view(self, callee):
        """A proposed C prefix, with unknown ranges left as bytes."""
        fields = self.layout(callee)
        if not fields:
            return ""
        lines = [f"struct result_{callee:X} {{"]
        cursor = 0
        for at, evidence in fields.items():
            if at > cursor:
                lines.append(f"    char pad_{cursor:x}[{at - cursor}];")
            typ = evidence["type"]
            space = "" if typ.endswith("*") else " "
            lines.append(f"    {typ}{space}field_{at:x};")
            cursor = at + WIDTHS[typ]
        return "\n".join(lines + ["};", ""])

    def pointer_parameters(self, returns):
        """Infer only the slots whose independent callers all forward
        results of known pointer-returning prototypes."""
        return {(callee, index): sorted(set().union(*sources.values()))
                for (callee, index), sources in self.arguments.items()
                if set(sources) <= returns and len(set().union(*sources.values())) >= 2}
