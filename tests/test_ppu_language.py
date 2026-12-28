"""The language of the game's files, by address."""

import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "tools"))

import ppu_language  # noqa: E402


class Language(unittest.TestCase):
    def test_the_game_s_files_are_cplusplus(self):
        for address in (0x14BF0, 0x466258, 0x6670C8, 0x690440):
            self.assertTrue(ppu_language.is_cplusplus(address), hex(address))

    def test_lua_and_the_libraries_are_not(self):
        # Lua's interpreter, the second compiler's range, the code before
        # the first class and after the last
        for address in (0x667290, 0x671F10, 0x6D8F50, 0x782B28, 0x11280, 0x692C60, 0x810300):
            self.assertFalse(ppu_language.is_cplusplus(address), hex(address))


if __name__ == "__main__":
    unittest.main()
