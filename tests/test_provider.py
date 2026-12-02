import sys
import unittest
from pathlib import Path
from tempfile import TemporaryDirectory
from time import monotonic

from metis_codex.provider import _run_cli


class RunCliTests(unittest.TestCase):
    def test_round_trips_large_utf8_prompt_and_stderr(self):
        prompt = "naïve\n" * 32_000
        command = [
            sys.executable,
            "-c",
            "import sys; sys.stderr.buffer.write(b'warning\\n'); "
            "sys.stdout.buffer.write(sys.stdin.buffer.read()); sys.exit(3)",
        ]
        with TemporaryDirectory() as directory:
            result = _run_cli(command, prompt, Path(directory), timeout=5)

        self.assertEqual(result, (3, prompt, "warning\n"))

    def test_timeout_does_not_wait_for_inherited_output_handles(self):
        script = (
            "import subprocess, sys, time; "
            "subprocess.Popen([sys.executable, '-c', 'import time; time.sleep(5)']); "
            "time.sleep(5)"
        )
        with TemporaryDirectory() as directory:
            started = monotonic()
            with self.assertRaisesRegex(TimeoutError, "timed out after 1 seconds"):
                _run_cli([sys.executable, "-c", script], "", Path(directory), timeout=1)

        self.assertLess(monotonic() - started, 3)
