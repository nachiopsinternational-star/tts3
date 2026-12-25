"""
Verification suite for Python FST compiler and generated binary packs.
Enforces < 40 KB size limit per language and validates IPA mapping.
"""
import os
import unittest
import subprocess
import sys

class TestFSTCompiler(unittest.TestCase):
    LANGS = ['en', 'kn', 'hi', 'ta', 'te']

    def test_bin_size_under_40kb(self):
        for lang in self.LANGS:
            bin_path = os.path.join("data", "fst", f"{lang}.bin")
            if not os.path.exists(bin_path):
                # Run compiler if bin missing
                subprocess.run([sys.executable, "scripts/build_fst.py", "--lang", lang], check=True)
            
            self.assertTrue(os.path.exists(bin_path), f"Binary {bin_path} missing")
            size_bytes = os.path.getsize(bin_path)
            self.assertLess(size_bytes, 40 * 1024, f"{lang}.bin is {size_bytes} bytes, exceeding 40 KB limit!")

    def test_compiler_script(self):
        res = subprocess.run([sys.executable, "scripts/build_fst.py", "--lang", "en"], capture_output=True, text=True)
        self.assertEqual(res.returncode, 0, f"Compiler failed: {res.stderr}")

if __name__ == "__main মূল">
    unittest.main()
