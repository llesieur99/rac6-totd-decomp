"""Tests for tools/unit_bodies.py: the groups, the composed file, the
controls of the flags, and the header the gate reads."""
import json
import os
import sys
import unittest
from types import SimpleNamespace

sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "tools"))

import ppu_lift  # noqa: E402
import unit_bodies as ub  # noqa: E402
import verify_bodies as vb  # noqa: E402

CALLER = ("extern void {callee:10D10}(char *);\n"
          "extern void {callee:2000}(int, int)" + ppu_lift.HIDDEN + ";\n\n"
          "void {fn}(void)\n{\n    {callee:2000}(1, 0xFFFF);\n}\n")


class Groups(unittest.TestCase):
    def test_single_branch_wrappers_forward_the_destination_prototype(self):
        a = ub.Member(0x1000, "sub_1000", "void sub_1000(void)\n{\n}\n", 4, "-O2",
                      None, [], [], [])
        b = ub.Member(0x1004, "sub_1004", "void sub_1004(void)\n{\n}\n", 4, "-O2",
                      None, [], [], [])
        c = ub.Member(0x1008, "sub_1008", "float sub_1008(char *p0, float f0)\n{\n"
                      "    return f0;\n}\n", 12, "-O2", None, [], [], [])
        elf = SimpleNamespace(read_vaddr=lambda a, n: (0x48000004).to_bytes(4, "big"))
        ub.forward_tail_calls([a, b, c], elf)
        self.assertIn("float sub_1000(char *p0, float f0)", a.code)
        self.assertIn("return sub_1004(p0, f0);", a.code)
        self.assertIn("return sub_1008(p0, f0);", b.code)

    def test_calls_and_cycles_have_no_forwarded_prototype(self):
        members = [ub.Member(a, "f%d" % a, "untouched", 4, "-O2", None, [], [], [])
                   for a in (0x1000, 0x1004, 0x1008)]
        words = {0x1000: 0x48000004, 0x1004: 0x4bfffffc, 0x1008: 0x4bfffff9}
        elf = SimpleNamespace(read_vaddr=lambda a, n: words[a].to_bytes(4, "big"))
        ub.forward_tail_calls(members, elf)
        self.assertTrue(all(m.code == "untouched" for m in members))

    def test_local_callees(self):
        self.assertEqual(ub.local_callees(CALLER), [0x2000])

    def test_groups_join_callers_through_their_routines(self):
        self.assertEqual(ub.groups({1: [2], 3: [2], 5: [6]}), [[1, 2, 3], [5, 6]])


class Compiler(unittest.TestCase):
    """A file with a function only the second compiler writes is its own."""

    def members(self, *compilers):
        out = []
        for k, compiler in enumerate(compilers):
            a = 0x1000 + 4 * k
            out.append(ub.Member(a, "sub_%X" % a, "void sub_%X(void)\n{\n}\n" % a, 4, "-O2",
                                 None, [], [], []))
            out[-1].compiler = compiler
        return out

    def test_the_second_compiler_is_the_files_when_a_function_needs_it(self):
        self.assertEqual(ub.file_compiler(self.members("4.1.1", "4.1.1")), "4.1.1")
        self.assertEqual(ub.file_compiler(self.members("4.1.1", "4.0.2")), "4.0.2")

    def test_the_draft_names_it(self):
        self.assertNotIn("Compiler", ub.draft_text(self.members("4.1.1", "4.1.1"), "-O2"))
        text = ub.draft_text(self.members("4.1.1", "4.0.2"), "-O2")
        self.assertIn(" * Compiler : SCEI PPC GCC 4.0.2 (", text)
        self.assertEqual({c.compiler for c in ub.vb.parse_claims("a.c", text)}, {"4.0.2"})

    def test_a_member_keeps_it_between_the_steps(self):
        member = self.members("4.0.2")[0]
        self.assertEqual(ub.Member.from_json(member.to_json()).compiler, "4.0.2")
        old = {k: v for k, v in member.to_json().items() if k != "compiler"}
        self.assertEqual(ub.Member.from_json(old).compiler, "4.1.1")


class Compose(unittest.TestCase):
    ROUTINE = ("struct sub_2000_s0;\nstruct sub_2000_s0 {\n    char pad_0[0x10];\n};\n\n"
               "extern void sub_10D10(char *);\n\n"
               "void sub_2000(struct sub_2000_s0 *p0, int p1)\n{\n    sub_10D10(0);\n}\n")
    CALLER = ("extern void sub_10D10(char *);\n"
              "extern void sub_2000(int, int)" + ppu_lift.HIDDEN + ";\n\n"
              "void sub_2040(void)\n{\n    sub_2000(1, 2);\n}\n")

    def test_one_file(self):
        text = ub.compose([("sub_2000", self.ROUTINE), ("sub_2040", self.CALLER)])
        self.assertNotIn("visibility", text)
        self.assertEqual(text.count("extern void sub_10D10(char *);"), 1)
        head = text.split("\n\n")[0].splitlines()
        self.assertEqual(head[0], "struct sub_2000_s0;")
        self.assertIn("void sub_2000(struct sub_2000_s0 *p0, int p1);", head)
        self.assertIn("void sub_2040(void);", head)
        self.assertLess(text.index("void sub_2000(struct"), text.index("void sub_2040(void)\n{"))

    def test_a_parameter_handed_on_takes_the_routines_type(self):
        caller = ("extern int sub_2000(int, int)" + ppu_lift.HIDDEN + ";\n\n"
                  "int sub_2040(int p0, int p1)\n{\n    int r0 = sub_2000(p0, p1);\n"
                  "    return r0;\n}\n")
        out = dict(ub.handed_on([("sub_2000", self.ROUTINE), ("sub_2040", caller)]))
        # the pointer takes the routine's type; the integer keeps its own
        self.assertIn("int sub_2040(struct sub_2000_s0 *p0, int p1)\n{", out["sub_2040"])
        self.assertEqual(out["sub_2000"], self.ROUTINE)
        self.assertEqual(ub.params("int f(char *p0, unsigned int p1)"),
                         [("char *", "p0"), ("unsigned int", "p1")])
        self.assertEqual(ub.params("void f(void)"), [])

    def test_a_forwarded_pointer_keeps_its_byte_arithmetic(self):
        callee = "int sub_1000(struct object *p0)\n{\n    return p0->field;\n}\n"
        caller = ("int sub_2000(char *p0)\n{\n    if (*(unsigned char *)(p0 + 168))\n"
                  "        return sub_1000(p0);\n    return 0;\n}\n")
        code = dict(ub.handed_on([("sub_1000", callee), ("sub_2000", caller)]))["sub_2000"]
        self.assertIn("sub_2000(char *p0)", code)
        self.assertIn("(p0 + 168)", code)
        self.assertIn("sub_1000((struct object *)p0)", code)

    def test_a_pointer_handed_to_two_views_takes_the_first(self):
        # an integer would be extended at each call; a pointer of one type
        # seen as another costs nothing
        members = [("sub_1", "void sub_1(struct first *p0)\n{\n}\n"),
                   ("sub_2", "void sub_2(struct second *p0)\n{\n}\n"),
                   ("sub_3", "void sub_3(int p0)\n{\n    sub_1(p0);\n    sub_2(p0);\n}\n")]
        code = dict(ub.handed_on(members))["sub_3"]
        self.assertIn("void sub_3(struct first *p0)", code)
        self.assertIn("sub_1(p0)", code)
        self.assertIn("sub_2((struct second *)p0)", code)

    def test_a_parameter_with_other_uses_keeps_its_type(self):
        members = [("sub_1", "void sub_1(struct first *p0)\n{\n}\n"),
                   ("sub_3", "int sub_3(int p0)\n{\n    sub_1(p0);\n    return p0 + 1;\n}\n")]
        code = dict(ub.handed_on(members))["sub_3"]
        self.assertIn("int sub_3(int p0)", code)
        self.assertIn("sub_1((struct first *)p0)", code)

    def test_a_routine_takes_the_arguments_it_ignores(self):
        empty = "void sub_3000(void)\n{\n}\n"
        caller = ("extern void sub_3000(int, unsigned short)" + ppu_lift.HIDDEN + ";\n\n"
                  "void sub_3008(void)\n{\n    sub_3000(1, (unsigned short)-1);\n}\n")
        out = dict(ub.ignored([("sub_3000", empty), ("sub_3008", caller)]))
        self.assertEqual(out["sub_3000"], "void sub_3000(int p0, unsigned short p1)\n{\n}\n")
        self.assertEqual(out["sub_3008"], caller)
        text = ub.compose([("sub_3000", empty), ("sub_3008", caller)])
        self.assertIn("void sub_3000(int p0, unsigned short p1);", text)
        # a parameter it reads keeps its name, and must have the caller's type
        one = "int sub_3000(char *p0)\n{\n    return *(int *)p0;\n}\n"
        two = caller.replace("int, unsigned short", "char *, int").replace(
            "1, (unsigned short)-1", "0, 2")
        self.assertIn("int sub_3000(char *p0, int p1)\n",
                      dict(ub.ignored([("sub_3000", one), ("sub_3008", two)]))["sub_3000"])
        self.assertEqual(dict(ub.ignored([("sub_3000", one), ("sub_3008", caller)]))["sub_3000"],
                         one)

    def test_an_ignored_argument_takes_its_register(self):
        # a pointer before the float the routine reads: f1 stays its float
        routine = "float sub_3000(float f0)\n{\n    return f0 * 2.0f;\n}\n"
        caller = ("extern float sub_3000(char *, float)" + ppu_lift.HIDDEN + ";\n\n"
                  "void sub_3008(char *p0)\n{\n    sub_3000(p0, 1.0f);\n}\n")
        self.assertIn("float sub_3000(char *p0, float f0)\n",
                      dict(ub.ignored([("sub_3000", routine), ("sub_3008", caller)]))["sub_3000"])
        # a pointer stands for a pointer of another view, and keeps its type
        routine = "int sub_3000(const char *object)\n{\n    return *(int *)object;\n}\n"
        caller = caller.replace("float sub_3000(char *, float)", "char *sub_3000(char *, int)")
        self.assertIn("int sub_3000(const char *object, int p0)\n",
                      dict(ub.ignored([("sub_3000", routine), ("sub_3008", caller)]))["sub_3000"])
        self.assertEqual(ub.registers(["char *", "float", "int", "double"]),
                         ["r3", "f1", "r5", "f2"])

    def test_a_routine_takes_the_pointer_its_callers_hand(self):
        routine = ("char *sub_3000(char *p0)\n{\n"
                   "    return *(char **)(*(const unsigned int *)p0 + 4);\n}\n")
        caller = ("extern char *sub_3000(unsigned int *)" + ppu_lift.HIDDEN + ";\n\n"
                  "void sub_3008(unsigned int p0)\n{\n    sub_3000(&p0);\n}\n")
        out = dict(ub.viewed([("sub_3000", routine), ("sub_3008", caller)]))
        self.assertIn("char *sub_3000(unsigned int *p0)\n{", out["sub_3000"])
        self.assertEqual(out["sub_3008"], caller)
        # read as bytes, the parameter takes the callers' view, and the
        # routine converts it: the address of a local converted at the
        # call is extended again
        bare = routine.replace("*(const unsigned int *)p0 + 4", "p0 + 4")
        self.assertEqual(dict(ub.viewed([("sub_3000", bare), ("sub_3008", caller)]))["sub_3000"],
                         bare.replace("(char *p0)", "(unsigned int *p0)")
                         .replace("(p0 + 4)", "((char *)p0 + 4)"))
        # a parameter the routine steps keeps its type
        stepped = bare.replace("    return", "    p0++;\n    return")
        self.assertEqual(dict(ub.viewed([("sub_3000", stepped), ("sub_3008", caller)]))[
            "sub_3000"], stepped)
        # two callers that view it differently leave it too
        other = caller.replace("unsigned int *", "short *").replace("sub_3008", "sub_3010")
        self.assertEqual(dict(ub.viewed([("sub_3000", routine), ("sub_3008", caller),
                                         ("sub_3010", other)]))["sub_3000"], routine)

    def test_a_result_the_callers_take_as_a_pointer(self):
        routine = ("unsigned int sub_3000(unsigned int *p0)\n{\n"
                   "    if (*p0 != 0) {\n        return *p0 + 0x10;\n    } else {\n"
                   "        return 0;\n    }\n}\n")
        caller = ("extern char *sub_3000(unsigned int *)" + ppu_lift.HIDDEN + ";\n\n"
                  "void sub_3008(unsigned int p0)\n{\n    char *r0 = sub_3000(&p0);\n}\n")
        out = dict(ub.pointed([("sub_3000", routine), ("sub_3008", caller)]))
        self.assertEqual(out["sub_3000"], routine.replace("unsigned int sub_3000", "void *sub_3000")
                         .replace("return *p0 + 0x10;", "return (void *)(*p0 + 0x10);"))
        # a caller that takes the integer leaves it
        other = caller.replace("extern char *", "extern int ").replace("char *r0", "int r0") \
            .replace("sub_3008", "sub_3010")
        self.assertEqual(dict(ub.pointed([("sub_3000", routine), ("sub_3008", caller),
                                          ("sub_3010", other)]))["sub_3000"], routine)

    def test_a_global_two_functions_view_is_declared_once(self):
        one = ("struct sub_1_s0;\nstruct sub_1_s0 {\n    char pad_0[0x10];\n    float f_10;\n};\n\n"
               "extern struct sub_1_s0 g_10000000[];\n\n"
               "float sub_1(void)\n{\n    return g_10000000->f_10;\n}\n")
        two = one.replace("sub_1", "sub_2").replace("0x10];\n    float f_10", "0x8];\n"
                                                    "    unsigned int f_8").replace(
            "float sub_2(void)\n{\n    return g_10000000->f_10", "unsigned int sub_2(void)\n"
            "{\n    return g_10000000->f_8")
        out = dict(ub.shared_objects([("sub_1", one), ("sub_2", two)]))
        self.assertIn("struct sub_1_s0 {\n    char pad_0[0x8];\n    unsigned int f_8;\n"
                      "    char pad_c[0x4];\n    float f_10;\n};\n", out["sub_1"])
        self.assertNotIn("sub_2_s0", out["sub_2"])
        self.assertIn("extern struct sub_1_s0 g_10000000[];", out["sub_2"])
        self.assertIn("return g_10000000->f_8;", out["sub_2"])
        # members that overlap leave both codes as they are
        wide = two.replace("unsigned int f_8", "double f_8")
        wide = wide.replace("0x8];\n    double f_8", "0xc];\n    double f_c").replace(
            "->f_8", "->f_c")
        self.assertEqual(ub.shared_objects([("sub_1", one), ("sub_2", wide)]),
                         [("sub_1", one), ("sub_2", wide)])

    def test_a_prototype_over_several_lines_is_read_on_one(self):
        code = ("struct s;\nvoid sub_1(struct s *p0,\n           float f0)\n"
                "{\n    *(float *)p0 = f0;\n}\n")
        one = ub.one_line("sub_1", code)
        self.assertIn("void sub_1(struct s *p0, float f0)\n{", one)
        self.assertEqual(ub.definition("sub_1", one), "void sub_1(struct s *p0, float f0)")
        self.assertEqual(ub.one_line("sub_2", code), code)

    def test_a_register_the_caller_does_not_set_holds_its_parameter(self):
        routine = ("void sub_1000(char *p0, int p1, int p2)\n{\n"
                   "    *(int *)(p0 + 4) = p2;\n}\n")
        caller = ("extern void sub_1000(char *)" + ppu_lift.HIDDEN + ";\n\n"
                  "void sub_1040(char *p0)\n{\n    sub_1000(p0);\n}\n")
        code = dict(ub.filled([("sub_1000", routine), ("sub_1040", caller)]))["sub_1040"]
        self.assertIn("void sub_1040(char *p0, int p1, int p2)\n{", code)
        self.assertIn("    sub_1000(p0, p1, p2);", code)
        # a call that hands no argument names the parameter in r3
        bare = caller.replace("sub_1000(p0);", "sub_1000();")
        code = dict(ub.filled([("sub_1000", routine), ("sub_1040", bare)]))["sub_1040"]
        self.assertIn("    sub_1000(p0, p1, p2);", code)

    def test_a_float_handed_in_place_of_a_register_gives_way(self):
        routine = "void sub_1000(char *p0)\n{\n    *(int *)p0 = 0;\n}\n"
        caller = ("extern void sub_1000(float)" + ppu_lift.HIDDEN + ";\n\n"
                  "void sub_1040(char *p0, char *p1, float f0)\n{\n"
                  "    *(int *)p1 = 0;\n    sub_1000(f0);\n}\n")
        code = dict(ub.filled([("sub_1000", routine), ("sub_1040", caller)]))["sub_1040"]
        self.assertIn("void sub_1040(char *p0, char *p1)\n{", code)
        self.assertIn("    sub_1000(p0);", code)
        # a float the routine takes is the caller's float register
        routine = "void sub_1000(char *p0, float f0)\n{\n}\n"
        caller = "void sub_1040(int p0)\n{\n    sub_1000((char *)(p0 - 48));\n}\n"
        code = dict(ub.filled([("sub_1000", routine), ("sub_1040", caller)]))["sub_1040"]
        self.assertIn("void sub_1040(int p0, float f0)\n{", code)
        self.assertIn("sub_1000((char *)(p0 - 48), f0);", code)

    def test_a_declaration_over_several_lines_stays_whole(self):
        one = ("extern unsigned long long sub_9000(unsigned int,\n"
               "                                   int);\n\n"
               "void sub_1000(char *p0)\n{\n    sub_9000(1, 2);\n}\n")
        two = "extern char g_10000000[];\n\nvoid sub_1040(char *p0)\n{\n    sub_1000(p0);\n}\n"
        text = ub.compose([("sub_1000", one), ("sub_1040", two)])
        head = text.split("\n\n")[0]
        self.assertIn("extern unsigned long long sub_9000(unsigned int,\n"
                      "                                   int);", head)
        self.assertIn("extern char g_10000000[];", head)

    def test_a_routine_two_functions_declare_is_declared_once(self):
        def code(name, last, handed, result="void"):
            return ("extern %s sub_9000(int, %s);\n\nint %s(int p0)\n{\n    char l0[8];\n"
                    "    sub_9000(p0, %s);\n    return 0;\n}\n" % (result, last, name, handed))
        one, two = code("sub_1000", "char *", "l0"), code("sub_1040", "int", "0")
        text = ub.compose([("sub_1000", one), ("sub_1040", two)])
        self.assertEqual(text.count("extern void sub_9000(int, char *);"), 1)
        self.assertNotIn("sub_9000(int, int)", text)
        # in the other order too, and with a result one of them drops
        used = code("sub_1040", "int", "0", "int")
        text = ub.compose([("sub_1000", used.replace("sub_1040", "sub_1000")),
                           ("sub_1040", one.replace("sub_1000", "sub_1040"))])
        self.assertEqual(text.count("extern int sub_9000(int, char *);"), 1)
        # an integer one of them hands where the others hand a pointer
        members = [("sub_1000", one), ("sub_1040", code("sub_1040", "int", "p0"))]
        for _name, text in ub.one_prototype(members):
            self.assertIn("extern void sub_9000(int, char *);", text)
        # but a float is neither
        members[1] = ("sub_1040", code("sub_1040", "float", "p0"))
        self.assertEqual(ub.one_prototype(members), members)
        self.assertEqual(ub.arguments("f(a, g(b, c), 0)", 2, 15), ["a", "g(b, c)", "0"])

    def test_a_structure_two_functions_hand_over_is_declared_once(self):
        def code(name, member="f_0"):
            return ("struct %s_l0 {\n    unsigned int %s;\n};\n\n"
                    "extern void sub_9000(struct %s_l0 *, int);\n\nvoid %s(void)\n{\n"
                    "    struct %s_l0 l0;\n    sub_9000(&l0, 4);\n}\n"
                    % (name, member, name, name, name))
        text = ub.compose([("sub_1000", code("sub_1000")), ("sub_1040", code("sub_1040"))])
        self.assertNotIn("sub_1040_l0", text)
        self.assertEqual(text.count("struct sub_1000_l0 {"), 1)
        self.assertEqual(text.count("extern void sub_9000("), 1)
        self.assertEqual(text.count("    struct sub_1000_l0 l0;"), 2)
        # of other members, each keeps its own, and the routine takes bytes
        text = ub.compose([("sub_1000", code("sub_1000")), ("sub_1040", code("sub_1040", "f_4"))])
        self.assertIn("struct sub_1040_l0 {", text)
        self.assertIn("extern void sub_9000(void *, int);", text)
        self.assertNotIn("extern void sub_9000(struct", text)

    def test_the_address_of_a_local_goes_to_an_untyped_parameter(self):
        routine = ("struct sub_1000_p0 {\n    unsigned int f_0;\n    unsigned int f_4;\n};\n\n"
                   "int sub_1000(struct sub_1000_p0 *p0)\n{\n    return p0->f_4;\n}\n")
        caller = ("int sub_1040(void)\n{\n    unsigned long long l0;\n"
                  "    return sub_1000((struct sub_1000_p0 *)&l0);\n}\n")
        kept = [("sub_1000", routine), ("sub_1040", caller)]
        self.assertEqual(ub.untyped(kept), kept)        # a cast is the code's own
        out = dict(ub.untyped([kept[0], ("sub_1040", caller.replace("(struct sub_1000_p0 *)", ""))]))
        self.assertIn("int sub_1000(void *v_p0)\n{\n    struct sub_1000_p0 *p0 = v_p0;\n"
                      "    return p0->f_4;\n}\n", out["sub_1000"])

    def test_a_register_handed_on_is_what_the_routine_takes(self):
        one = "void sub_1000(char *p0)\n{\n    *(int *)p0 = 1;\n}\n"
        two = ("extern void sub_1000(int);\nextern void sub_9000(int);\n\n"
               "void sub_1040(int p0)\n{\n    sub_1000(p0);\n    sub_9000(p0);\n}\n")
        out = dict(ub.kin([("sub_1000", one), ("sub_1040", two)]))
        self.assertIn("void sub_1040(char *p0)\n", out["sub_1040"])
        self.assertIn("extern void sub_9000(void *);", out["sub_1040"])
        # through a function between them, and not when the function counts with it
        three = "extern void sub_1040(int);\n\nvoid sub_1080(int p0)\n{\n    sub_1040(p0);\n}\n"
        out = dict(ub.kin([("sub_1000", one), ("sub_1040", two), ("sub_1080", three)]))
        self.assertIn("void sub_1080(char *p0)\n", out["sub_1080"])
        used = two.replace("sub_9000(p0);", "sub_9000(p0 + 1);")
        self.assertIn("void sub_1040(int p0)\n",
                      dict(ub.kin([("sub_1000", one), ("sub_1040", used)]))["sub_1040"])

    def test_a_parameter_the_routine_never_reads(self):
        one = "int sub_1000(int p0, int p1)\n{\n    return p1;\n}\n"
        two = "void sub_1040(char *p0)\n{\n    sub_1000(p0, 1);\n}\n"
        self.assertIn("int sub_1000(void *p0, int p1)\n",
                      dict(ub.kin([("sub_1000", one), ("sub_1040", two)]))["sub_1000"])
        number = two.replace("char *p0", "int p0").replace("sub_1000(p0,", "sub_1000(p0 + 1,")
        self.assertEqual(dict(ub.kin([("sub_1000", one), ("sub_1040", number)]))["sub_1000"], one)

    def test_a_result_returned_as_it_came(self):
        one = "unsigned int sub_1000(char *p0)\n{\n    return *(unsigned int *)p0;\n}\n"
        two = ("extern unsigned long long sub_1000(char *);\n\n"
               "unsigned long long sub_1040(char *p0)\n{\n    if (p0 != 0) {\n"
               "        unsigned long long r0 = sub_1000(p0);\n        return r0;\n    }\n"
               "    return 0;\n}\n")
        out = dict(ub.results_passed([("sub_1000", one), ("sub_1040", two)]))
        self.assertIn("unsigned int sub_1040(char *p0)\n", out["sub_1040"])
        self.assertIn("        unsigned int r0 = sub_1000(p0);\n", out["sub_1040"])
        # a pointer for every caller
        three = ("extern char *sub_1040(char *);\n\nint sub_1080(char *p0)\n{\n"
                 "    char *r0 = sub_1040(p0);\n    return r0[4];\n}\n")
        out = dict(ub.results_passed([("sub_1000", one), ("sub_1040", two), ("sub_1080", three)]))
        self.assertIn("void *sub_1000(char *p0)\n{\n    return (void *)(*(unsigned int *)p0);",
                      out["sub_1000"])
        self.assertIn("        void *r0 = sub_1000(p0);\n", out["sub_1040"])

    def test_a_structure_returned_has_one_name(self):
        fields = " {\n    float x;\n    float y;\n} __attribute__((aligned(16)));\n\n"
        one = ("struct sub_1000_v" + fields + "struct sub_1000_v sub_1000(void)\n{\n"
               "    struct sub_1000_v out;\n    return out;\n}\n")
        two = ("struct sub_1040_v" + fields + "extern struct sub_1040_v sub_1000(void);\n\n"
               "void sub_1040(void)\n{\n    struct sub_1040_v r0 = sub_1000();\n}\n")
        out = dict(ub.one_result([("sub_1000", one), ("sub_1040", two)]))
        self.assertEqual(out["sub_1000"], one)
        self.assertNotIn("sub_1040_v", out["sub_1040"])
        self.assertIn("    struct sub_1000_v r0 = sub_1000();", out["sub_1040"])
        other = two.replace("float y", "int y")
        self.assertEqual(ub.one_result([("sub_1000", one), ("sub_1040", other)])[1][1], other)

    def test_a_global_of_two_types_is_declared_by_the_first(self):
        one = "extern int g_10000000;\n\nint sub_1000(void)\n{\n    return g_10000000;\n}\n"
        two = ("extern unsigned char g_10000000[];\n\nint sub_1040(void)\n{\n"
               "    return g_10000000[2];\n}\n")
        out = dict(ub.one_object([("sub_1000", one), ("sub_1040", two)]))
        self.assertEqual(out["sub_1000"], one)
        self.assertNotIn("extern", out["sub_1040"])
        self.assertIn("    return ((unsigned char *)&g_10000000)[2];", out["sub_1040"])
        same = [("sub_1000", one), ("sub_1040", one.replace("sub_1000", "sub_1040"))]
        self.assertEqual(ub.one_object(same), same)

    def test_a_declaration_most_functions_do_not_share(self):
        def code(name, ty):
            return ("extern void sub_9000(%s);\n\nvoid %s(%s p0)\n{\n    sub_9000(p0);\n}\n"
                    % (ty, name, ty))
        members = [("sub_1000", code("sub_1000", "int")), ("sub_1040", code("sub_1040", "float")),
                   ("sub_1080", code("sub_1080", "int"))]
        self.assertEqual(ub.clashing(members), {"sub_1040"})
        self.assertEqual(ub.clashing(members[::2]), set())

    def test_no_definition(self):
        with self.assertRaises(ValueError):
            ub.definition("sub_9", "extern void sub_9(void);\n")


class PassedOn(unittest.TestCase):
    """Values the functions of a file hand to each other."""

    def joined(self, *members):
        return {n: ub.definition(n, c) + c.partition(ub.definition(n, c))[2]
                for n, c in ub.joined(list(members))}

    def test_a_result_only_handed_on_has_the_routines_type(self):
        routine = "unsigned int sub_1000(unsigned int p0)\n{\n    return p0 >> 3;\n}\n"
        caller = ("extern int sub_1000(unsigned int)" + ppu_lift.HIDDEN + ";\nextern void sub_9000(int, int);\n\n"
                  "void sub_2000(unsigned int p0, int p1)\n{\n    int r0 = sub_1000(p0);\n"
                  "    sub_9000(r0, p1);\n}\n")
        out = dict(ub.joined([("sub_1000", routine), ("sub_2000", caller)]))["sub_2000"]
        self.assertIn("    unsigned int r0 = sub_1000(p0);\n", out)
        self.assertIn("extern void sub_9000(unsigned int, int);", out)

    def test_a_result_the_caller_computes_with_is_left(self):
        routine = "unsigned int sub_1000(unsigned int p0)\n{\n    return p0 >> 3;\n}\n"
        caller = ("extern int sub_1000(unsigned int)" + ppu_lift.HIDDEN + ";\nextern void sub_9000(int);\n\n"
                  "void sub_2000(unsigned int p0)\n{\n    int r0 = sub_1000(p0);\n"
                  "    sub_9000(r0 + 1);\n}\n")
        self.assertIn("    int r0 = sub_1000(p0);\n",
                      dict(ub.joined([("sub_1000", routine), ("sub_2000", caller)]))["sub_2000"])

    def test_the_object_a_function_fills_and_returns(self):
        routine = ("struct sub_1000_s0 {\n    int f_0;\n};\n\n"
                   "void sub_1000(struct sub_1000_s0 *p0, int p1)\n{\n    p0->f_0 = p1;\n}\n")
        caller = ("extern void sub_1000(int, int)" + ppu_lift.HIDDEN + ";\n\n"
                  "int sub_2000(int p0, int p1)\n{\n    sub_1000(p0, p1);\n    return p0;\n}\n")
        self.assertEqual(self.joined(("sub_1000", routine), ("sub_2000", caller))["sub_2000"],
                         "struct sub_1000_s0 *sub_2000(struct sub_1000_s0 *p0, int p1)\n{\n"
                         "    sub_1000(p0, p1);\n    return p0;\n}\n")

    def test_a_parameter_only_handed_on_has_the_sign_the_routine_gives_it(self):
        routine = "unsigned int sub_1000(unsigned int p0)\n{\n    return p0 >> 3;\n}\n"
        caller = ("extern unsigned int sub_1000(int)" + ppu_lift.HIDDEN + ";\n\n"
                  "unsigned int sub_2000(int p0)\n{\n    return sub_1000(p0);\n}\n")
        self.assertTrue(self.joined(("sub_1000", routine), ("sub_2000", caller))["sub_2000"].startswith(
            "unsigned int sub_2000(unsigned int p0)"))

    def test_a_value_a_caller_computes_shows_the_parameters_sign(self):
        routine = ("int sub_1000(int p0)\n{\n    int x1 = p0;\n    int x2 = 0;\n"
                   "    return x1 * x2;\n}\n")
        caller = ("extern int sub_1000(unsigned int)" + ppu_lift.HIDDEN + ";\n\n"
                  "int sub_2000(unsigned int *p0)\n{\n    return sub_1000(p0[4]);\n}\n")
        self.assertEqual(self.joined(("sub_1000", routine), ("sub_2000", caller))["sub_1000"],
                         "int sub_1000(unsigned int p0)\n{\n    unsigned int x1 = p0;\n"
                         "    unsigned int x2 = 0;\n    return x1 * x2;\n}\n")


class Inline(unittest.TestCase):
    """The inline functions the callers of a pure routine reach it through."""
    ROUTINE = ("struct sub_2000_s0;\nstruct sub_2000_s0 {\n    unsigned int f_0;\n};\n\n"
               "struct sub_2000_s0 *sub_2000(unsigned int *p0)\n{\n"
               "    return (struct sub_2000_s0 *)p0[1];\n}\n")
    HEAD = "extern struct sub_2000_s0 *sub_2000(unsigned int *)%s __attribute__((pure));\n\n" % ppu_lift.HIDDEN
    VALID = "static inline _Bool sub_2000_valid(unsigned int *h)\n{\n    return sub_2000(h) != 0;\n}\n"
    GET = ("static inline struct sub_2000_s0 *sub_2000_get(unsigned int *h)\n{\n"
           "    return sub_2000(h);\n}\n")

    def caller(self, name, helper, use):
        return self.HEAD + helper + "\nint %s(unsigned int p0)\n{\n%s}\n" % (name, use)

    def test_they_come_once_after_the_prototypes(self):
        use = "    if (!sub_2000_valid(&p0)) {\n        return 0;\n    }\n    return 1;\n"
        text = ub.compose([("sub_2000", self.ROUTINE),
                           ("sub_2040", self.caller("sub_2040", self.VALID, use)),
                           ("sub_2080", self.caller("sub_2080", self.VALID, use)),
                           ("sub_20C0", self.caller("sub_20C0", self.GET,
                                                    "    return sub_2000_get(&p0)->f_0;\n"))])
        self.assertEqual((text.count(self.VALID), text.count(self.GET)), (1, 1))
        self.assertNotIn("__attribute__", text)     # the compiler reads the routine itself
        self.assertLess(text.index("int sub_20C0(unsigned int p0);"), text.index(self.VALID))
        self.assertLess(text.index(self.GET), text.index("*sub_2000(unsigned int *p0)\n{"))

    def test_a_file_already_written_comes_apart_with_them(self):
        use = "    if (!sub_2000_valid(&p0)) {\n        return 0;\n    }\n    return 1;\n"
        members = [("sub_2000", self.ROUTINE),
                   ("sub_2040", self.caller("sub_2040", self.VALID, use))]
        text = ub.compose(members)
        apart = ub.parted(text)
        self.assertEqual(list(apart), ["sub_2000", "sub_2040"])
        self.assertIn(self.VALID, apart["sub_2040"])
        self.assertNotIn("valid", apart["sub_2000"])
        self.assertIn("extern struct sub_2000_s0 *sub_2000(unsigned int *)" + ppu_lift.HIDDEN,
                      apart["sub_2040"])
        # and is written again as it was
        self.assertEqual(ub.compose(list(apart.items())), text)

    def test_a_routine_of_two_arguments(self):
        routine = self.ROUTINE.replace("*p0)", "*p0, int p1)", 1)
        use = "    return sub_2000_valid(&p0);\n"
        with self.assertRaises(ValueError):
            ub.compose([("sub_2000", routine),
                        ("sub_2040", self.caller("sub_2040", self.VALID, use))])

    def test_the_inline_function_of_a_routine_is_read_back(self):
        find = ("static inline char *sub_1000_find(unsigned int h)\n{\n    if (h > 4) {\n"
                "        return 0;\n    }\n    return (char *)h;\n}\n")
        text = (find + "\nchar *sub_1000(int p0)\n{\n    return sub_1000_find(p0);\n}\n"
                "\nint sub_2000(int p0)\n{\n    return p0;\n}\n")
        self.assertEqual([("test", "sub_1000_find"), ("function", "sub_1000"),
                          ("function", "sub_2000")], [(k, n) for k, n, _t in ub.pieces(text)])
        apart = ub.parted(text)
        self.assertIn(find, apart["sub_1000"])
        self.assertNotIn("_find", apart["sub_2000"])

    def test_a_declaration_with_more_arguments_holds_for_the_others(self):
        none = (False,) * 3
        more = ("int", ("unsigned int", "char *", "..."), none, False)
        self.assertEqual(ub.settled([more, ("void", ("unsigned int", "char *", "char *"), none, False),
                                     ("void", ("unsigned int", "char *", "..."), none, False)]),
                         ("int", ("unsigned int", "char *", "...")))
        self.assertIsNone(ub.settled([more, ("void", ("unsigned int", "char *", "float"), none, False)]))

    def test_an_object_each_function_declares_is_read_back_once(self):
        body = "int sub_%X(void)\n{\n    return g_10001000->f_0;\n}\n"
        item = "extern struct sub_1000_s0 g_10001000[];\n"
        text = "struct sub_1000_s0 {\n    int f_0;\n};\n" + "\n".join(
            item + body % a for a in (0x1000, 0x2000, 0x3000))
        for code in ub.parted(text).values():
            self.assertEqual(code.count(item), 1)

    def test_a_declaration_the_tool_does_not_read(self):
        with self.assertRaises(ValueError):
            ub.pieces("typedef int word;\n")
        self.assertEqual([(k, n) for k, n, _t in ub.pieces(self.ROUTINE)],
                         [("tag", "sub_2000_s0"), ("struct", "sub_2000_s0"),
                          ("function", "sub_2000")])


class Many(unittest.TestCase):
    def test_the_routines_most_functions_call(self):
        def member(k, code):
            return SimpleNamespace(address=k, name="sub_%X" % k, code=code)
        body = "int sub_%X(void)\n{\n    return %s;\n}\n"
        members = [member(0x1000, body % (0x1000, "1")), member(0x2000, body % (0x2000, "2")),
                   member(0x3000, body % (0x3000, "sub_1000() + sub_2000()")),
                   member(0x4000, body % (0x4000, "sub_1000_valid(&x)"))]
        self.assertEqual(ub.routines_of(members[2], {m.name for m in members}),
                         ["sub_1000", "sub_2000"])
        self.assertEqual(ub.called_most(members), "`sub_1000`, which two of them call; "
                         "`sub_2000`, which one of them calls")


class Left(unittest.TestCase):
    def test_a_function_set_aside_leaves_with_those_that_need_it(self):
        needs = {0x20: [0x10], 0x30: [0x20], 0x40: [0x10], 0x60: [0x50]}
        out = {0x20: "why"}
        self.assertEqual(ub.reduced([0x10, 0x20, 0x30, 0x40, 0x50, 0x60], needs, out),
                         [[0x10, 0x40], [0x50, 0x60]])
        self.assertEqual(set(out), {0x20, 0x30})

    def test_nothing_is_left(self):
        out = {0x10: "why"}
        self.assertEqual(ub.reduced([0x10, 0x20], {0x20: [0x10]}, out), [])


class Text(unittest.TestCase):
    def member(self, a, name, code, slots=()):
        return ub.Member(a, name, code, 16, ppu_lift.FLAG_SETS[1], 0x88FF38 if slots else None,
                         list(slots), [("sub_10D10", 0x10D10)], [])

    def test_the_gate_reads_each_claim(self):
        ms = [self.member(0x2000, "sub_2000", Compose.ROUTINE, [0x891000]),
              self.member(0x2040, "sub_2040", Compose.CALLER, [0x891004])]
        claims = vb.parse_claims("unit_2000.c", ub.draft_text(ms, ppu_lift.FLAG_SETS[1]))
        self.assertEqual([(c.symbol, c.disc, c.size) for c in claims],
                         [("sub_2000", 0x2000, 16), ("sub_2040", 0x2040, 16)])
        self.assertIn(vb.FUNCTION_SECTIONS, claims[0].flags)
        self.assertEqual(claims[0].slot["disc"], 0x891000)
        self.assertEqual(list(claims[1].callees), ["sub_10D10"])

    def test_entries_apart_are_claimed_each_at_its_slot(self):
        # the routine reads the second entry before the first: the gate
        # places each at its slot
        ms = [self.member(0x2000, "sub_2000", Compose.ROUTINE, [0x891004, 0x891000]),
              self.member(0x2040, "sub_2040", Compose.CALLER, [0x891008])]
        self.assertTrue(ub.entries_apart(ms))
        self.assertFalse(ub.entries_gapped(ms))
        claims = vb.parse_claims("unit_2000.c", ub.draft_text(ms, ppu_lift.FLAG_SETS[1]))
        self.assertEqual(claims[1].slots["disc"], [0x891000, 0x891004, 0x891008])
        # entries the code reads one after another from the first keep one slot
        ms[0].slots = [0x891000, 0x891004]
        self.assertFalse(ub.entries_apart(ms))
        # and entries with a gap between them are apart
        ms[1].slots = [0x891010]
        self.assertTrue(ub.entries_apart(ms))
        self.assertTrue(ub.entries_gapped(ms))

    def test_the_slots_a_claimed_function_reads_come_from_its_words(self):
        # lwz r11,-32460(r2); lfs f1,8(r2); lwz r0,8(r3); lwz r9,-32460(r2);
        # stw r11,0(r3); blr: the entries from r2 in the order of first use
        words = [0x81628134, 0xC0220008, 0x80030008, 0x81228134, 0x91630000, 0x4E800020]
        code = b"".join(w.to_bytes(4, "big") for w in words)
        inputs = SimpleNamespace(elf=SimpleNamespace(read_vaddr=lambda a, n: code[:n]))
        self.assertEqual(ub.Inputs.read_slots(inputs, 0x2000, len(code), 0x898000),
                         [0x898000 - 32460, 0x898008])

    def test_without_flag(self):
        text = "/*\n * Flags    : -O2 -frename-registers -ffunction-sections\n */\nint x;\n"
        self.assertEqual(ub.without_flag(text, "-frename-registers"),
                         "/*\n * Flags    : -O2 -ffunction-sections\n */\nint x;\n")
        self.assertIsNone(ub.without_flag(text, ppu_lift.ALIASING))

    def test_the_functions_apart_are_tried_last_and_controlled(self):
        import contextlib
        import io
        import shutil
        import tempfile
        work = tempfile.mkdtemp()
        self.addCleanup(shutil.rmtree, work)
        quiet = contextlib.redirect_stdout(io.StringIO())
        draft = "/*\n * Flags    : %s\n */\nint sub_1(void)\n{\n    return 1;\n}\n"
        flags = ppu_lift.ALL_FLAG_SETS[1]
        for d, text in (("f1", draft % flags), ("u1", draft % (flags + " " + ub.NO_UNIT))):
            os.makedirs(os.path.join(work, d))
            with open(os.path.join(work, d, "unit_1.c"), "w") as handle:
                handle.write(text)

        def gate(d, result):
            with open(os.path.join(work, d + ".tsv"), "w") as handle:
                handle.write("file\tdisc\tdisc_result\nunit_1.c\t0x1\t%s\n" % result)
        with open(os.path.join(work, "index.json"), "w") as handle:
            json.dump({"unit_1": {"members": [{}], "sets": [1], "replaces": []}}, handle)
        gate("f1", "difference at 0x1")
        gate("u1", "match: 8 bytes at 0x1")
        with quiet:
            self.assertEqual(ub.cmd_pick(SimpleNamespace(work=work)), 0)
        with open(os.path.join(work, "picks.json")) as handle:
            self.assertTrue(json.load(handle)["unit_1"]["apart"])
        with open(os.path.join(work, "controls", "unit", "unit_1.c")) as handle:
            self.assertEqual(handle.read(), draft % flags)
        # matched as it is, the file is kept so, and has no such control
        gate("f1", "match: 8 bytes at 0x1")
        with contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(ub.cmd_pick(SimpleNamespace(work=work)), 0)
        with open(os.path.join(work, "picks.json")) as handle:
            self.assertFalse(json.load(handle)["unit_1"]["apart"])
        self.assertFalse(os.path.exists(os.path.join(work, "controls", "unit", "unit_1.c")))

    def test_a_unit_with_a_string_has_its_strings_control(self):
        import contextlib
        import io
        import shutil
        import tempfile
        work = tempfile.mkdtemp()
        self.addCleanup(shutil.rmtree, work)
        draft = ("/*\n * Flags    : %s\n * Strings  : 1\n */\n"
                 "char const *sub_1(void)\n{\n    return \"ab\";\n}\n" % ppu_lift.ALL_FLAG_SETS[1])
        os.makedirs(os.path.join(work, "f1"))
        with open(os.path.join(work, "f1", "unit_1.c"), "w") as handle:
            handle.write(draft)
        with open(os.path.join(work, "f1.tsv"), "w") as handle:
            handle.write("file\tdisc\tdisc_result\nunit_1.c\t0x1\tmatch: 8 bytes at 0x1\n")
        with open(os.path.join(work, "index.json"), "w") as handle:
            json.dump({"unit_1": {"members": [{}], "sets": [1], "replaces": []}}, handle)
        with contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(ub.cmd_pick(SimpleNamespace(work=work)), 0)
        # the same file with one byte of the string changed
        with open(os.path.join(work, "controls", "strings", "unit_1.c")) as handle:
            self.assertIn('return "ac";', handle.read())

    def test_sections(self):
        text = ("/*\n * Game\n *\n * A wrapper: it calls `f`.\n *\n * Target   : the disc\n"
                " *\n * What the code does\n * ------------------\n * It calls `f`\n"
                " * and passes it 0.\n *\n * The extent\n * ----------\n * A frame.\n */\n")
        sec = ub.sections(text)
        self.assertEqual(sec[""], "A wrapper: it calls `f`.")
        self.assertEqual(sec["What the code does"], "It calls `f` and passes it 0.")

    def test_the_static_objects_of_a_file(self):
        routine = self.member(0x2000, "sub_2000", "void sub_2000(int p0, int p1)\n{\n"
                              "    if (p0 == 1 && p1 == 0xFFFF) {\n        sub_10D10(0);\n"
                              "    }\n}\n")
        caller = self.member(0x2058, "sub_2058", "void sub_2058(void)\n{\n"
                             "    sub_2000(1, (unsigned short)-1);\n}\n")
        self.assertTrue(ub.static_pair([routine, caller]))
        self.assertEqual(ub.kind_of([routine, caller]),
                         "the construction of a file's static objects")
        self.assertFalse(ub.static_pair([caller, routine]))
        self.assertEqual(ub.kind_of([caller, routine]), "two functions of one source file")

    def test_a_member_kept_in_the_index(self):
        m = self.member(0x2000, "sub_2000", Compose.ROUTINE, [0x891000])
        m.file, m.does = "sub_2000.c", "It calls `sub_10D10`."
        back = ub.Member.from_json(json.loads(json.dumps(m.to_json())))
        self.assertEqual(back.to_json(), m.to_json())
        self.assertEqual(back.callees, [("sub_10D10", 0x10D10)])

    def test_differ(self):
        self.assertEqual(ub.differ(1, 2), "one of its two functions differs")
        self.assertEqual(ub.differ(2, 2), "both its functions differ")
        self.assertEqual(ub.differ(3, 3), "each of its functions differs")


class Language(unittest.TestCase):
    TEXT = ("/*\n * Flags    : -O2 -ffunction-sections\n */\n\nvoid sub_%X(int p0)\n{\n"
            "    _Bool c0 = p0 == 1 || p0 == 3;\n    if (c0)\n        goto e0;\n"
            "    p0 = 2;\ne0:\n    return;\n}\n")

    def draft(self, address, **lists):
        member = SimpleNamespace(address=address)
        return ub.in_language([member], self.TEXT % address, **lists)

    def test_a_file_of_the_game_is_in_cplusplus(self):
        suffix, text = self.draft(0x20000)
        self.assertEqual(suffix, ".cpp")
        self.assertIn("-fno-exceptions -ffunction-sections", text)
        self.assertIn('extern "C" void sub_20000(int p0)', text)
        self.assertIn("    if (p0 == 1 || p0 == 3)\n", text)
        _suffix, text = self.draft(0x20000, held={0x20000})
        self.assertIn("    bool c0 = p0 == 1 || p0 == 3;\n", text)

    def test_a_check_that_reports_is_an_assertion(self):
        text = ("/*\n * Flags    : -O2 -ffunction-sections\n */\n\nvoid sub_20000(int p0)\n{\n"
                "    if (p0 == 0) {\n        sub_20100(\"no\");\n    }\n}\n")
        member = SimpleNamespace(address=0x20000)
        _suffix, out = ub.in_language([member], text, reports="sub_20100")
        self.assertIn('    (p0 != 0) ? (void)0 : (void)sub_20100("no");\n', out)
        _suffix, out = ub.in_language([member], text)
        self.assertIn("    if (p0 == 0) {\n", out)

    def test_a_library_or_a_named_file_is_in_c(self):
        self.assertEqual(self.draft(0x700000), (".c", self.TEXT % 0x700000))
        self.assertEqual(self.draft(0x20000, in_c={0x20000}), (".c", self.TEXT % 0x20000))

    def test_the_header_says_which_language(self):
        def member(address, code):
            return ub.Member(address, "sub_%X" % address, code, 4, "-O2", None, [], [], [],
                             does="It returns.")
        members = [member(0x20000, "int sub_20000(void)\n{\n    return 1;\n}\n"),
                   member(0x20100, "int sub_20100(void)\n{\n    return sub_20000();\n}\n")]

        def header(language, tests=""):
            text = ub.unit_header("unit_20000", members, "-O2", self.inputs(), {}, language, tests)
            return " ".join(line.lstrip(" *") for line in text.splitlines())

        out = header("file", "&&?")
        self.assertIn("unit_20000.cpp", out)
        self.assertIn("-fno-exceptions -ffunction-sections", out)
        self.assertIn("The tests in one condition.", out)
        self.assertIn("The checks that report.", out)
        out = header("c")
        self.assertIn("unit_20000.c ", out + " ")
        self.assertNotIn("-fno-exceptions", out)
        self.assertIn("The file is in C, though the game's own files are C++", out)

    @staticmethod
    def inputs():
        return SimpleNamespace(listing={}, target=None, elf=None, matches={}, claimed={})

    def test_the_flags_of_a_cplusplus_file_are_its_c_ones(self):
        self.assertEqual(ub.flag_text(["-O2", "-fno-exceptions", "-ffunction-sections"]), "-O2")


if __name__ == "__main__":
    unittest.main()
