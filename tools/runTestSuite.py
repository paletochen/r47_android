#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# SPDX-FileCopyrightText: Copyright The C47 Authors
#
# Run the test suite as one testSuite process per entry of the list file, several processes at a time; make test and meson test run this. The entries are
# queued in list order, and a process that finishes its entry is replaced by one for the next entry in the queue.
#
# testSuite resets the calculator before every entry, so an entry gives the same result in its own process as in the whole list, and a GMP leak is reported
# against the entry that made it. TESTSUITE_PROCESSES=1 runs the whole list in one testSuite process instead.
#
# Each process runs in its own folder under <build>/src/testSuite/parallel, with a copy of res/testPgms/testPgms.bin, because the suite writes
# backupTest.cfg, c47programTest.bin and the plot bitmaps to its working folder. The plot bitmaps of all processes are put together in the parallel folder at
# the end. The output of every entry is printed in list order, followed by the combined count.
#
# With --log the full output goes to that file, and the terminal shows the number of finished files, the entries that failed and the count.
#
# Usage:
#   python3 tools/runTestSuite.py [--log <file>] <testSuite binary> <list file> [<entry> ...]
# runs the suite, or only the named entries, with TESTSUITE_PROCESSES processes (default one per processor, one processor left free from 4 processors up).

import os
import queue
import re
import shutil
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor, as_completed
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
TEST_PGMS = REPO / "res" / "testPgms" / "testPgms.bin"
TIMEOUT = 800  # seconds for one entry, the limit meson.build sets for the whole run

FIRST_FILE = b"Performing tests from file "
SUMMARY = b"\n************************************\n"


def read_entries(path):
    # The trimming of standardizeLine() in testSuite.c: text after ; is a comment, and an empty line is no entry.
    entries = []
    for line in path.read_text().splitlines():
        entry = line.split(";", 1)[0].strip()
        if entry:
            entries.append(entry)
    return entries


def prepare_folders(base, count):
    folders = queue.Queue()
    shutil.rmtree(base, ignore_errors=True)
    for i in range(1, count + 1):
        folder = base / str(i)
        (folder / "res" / "testPgms").mkdir(parents=True)
        shutil.copy(TEST_PGMS, folder / "res" / "testPgms")
        folders.put(folder)
    return folders


def run_entry(binary, test_list, entry, folders):
    # Returns the exit code (None after the timeout) and the output of the process.
    folder = folders.get()
    try:
        proc = subprocess.run([str(binary), str(test_list), entry], cwd=folder, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=TIMEOUT)
        return proc.returncode, proc.stdout
    except subprocess.TimeoutExpired as e:
        return None, e.stdout or b""
    finally:
        folders.put(folder)


def count(output, pattern):
    match = re.search(pattern, output)
    return int(match.group(1)) if match else 0


def problem(returncode):
    if returncode is None:
        return f"no result within {TIMEOUT} s"
    if returncode < 0:
        return f"stopped by signal {-returncode}"
    return f"exit code {returncode}"


class Output:
    # The full output goes to the log, or to stdout without one; with a log, the terminal gets the progress and what both() writes.
    def __init__(self, log_path, total):
        self.log_path = log_path
        self.log = open(log_path, "wb") if log_path else sys.stdout.buffer
        self.term = sys.stdout.buffer if log_path else None
        self.tty = self.term is not None and sys.stdout.isatty()
        self.total = total
        self.start = time.monotonic()

    def both(self, data):
        self.log.write(data)
        if self.term:
            self.term.write(data)

    def progress(self, done):
        if self.tty:
            self.term.write(f"\r{done}/{self.total} files finished".encode())
            if done == self.total:
                self.term.write(b"\n")
        elif self.term and done * 10 // self.total != (done - 1) * 10 // self.total:
            self.term.write(f"{done}/{self.total} files finished\n".encode())
        if self.term:
            self.term.flush()

    def close(self):
        self.both(f"Finished in {time.monotonic() - self.start:.1f} s\n".encode())
        if self.log_path:
            self.log.close()
            self.term.write(f"Full log in {self.log_path}\n".encode())
        sys.stdout.buffer.flush()


def run_parallel(binary, test_list, entries, processes, log_path):
    processes = min(processes, len(entries))
    folders = prepare_folders(binary.parent / "parallel", processes)

    out = Output(log_path, len(entries))
    out.both(f"Running {len(entries)} test files in {processes} processes\n".encode())
    tests = passed = failed = 0
    problems = []
    results = {}
    pool = ThreadPoolExecutor(max_workers=processes)
    try:
        futures = {pool.submit(run_entry, binary, test_list, e, folders): e for e in entries}
        for done, future in enumerate(as_completed(futures), 1):
            results[futures[future]] = future.result()
            out.progress(done)
    except KeyboardInterrupt:
        pool.shutdown(wait=False, cancel_futures=True)
        sys.exit(130)
    pool.shutdown()
    for image in sorted(binary.parent.glob("parallel/*/c47plotTest*.bmp")):
        image.replace(binary.parent / "parallel" / image.name)

    for i, entry in enumerate(entries):
        returncode, output = results[entry]
        start = output.find(FIRST_FILE)
        end = output.find(SUMMARY, max(start, 0))
        body = output[max(start, 0):end if end >= 0 else len(output)]
        if body and not body.endswith(b"\n"):
            body += b"\n"
        if i == 0:
            out.log.write(output[:max(start, 0)])
        out.log.write(body)
        tests += count(output, rb"NUMBER OF TESTS +(\d+)")
        passed += count(output, rb"(\d+) TESTS? +PASSED")
        failed += count(output, rb"(\d+) TESTS? +FAILED")
        if returncode != 0:
            tail = b"".join(line for line in output[end:].splitlines(keepends=True) if not line.startswith(b"*")) if end >= 0 else b""
            problems.append((entry, returncode, body, tail))

    # The entries that failed are repeated before the count, on the terminal with --log and among the last 100 lines meson test prints of a failure.
    for entry, returncode, body, tail in problems:
        out.both(f"\n{entry}: {problem(returncode)}\n".encode() + body + tail)
    out.both(SUMMARY)
    out.both(f"* NUMBER OF TESTS {tests:6d}           *\n".encode())
    out.both(f"* {passed:6d} TEST{' ' if passed == 1 else 'S'} PASSED SUCCESSFULLY *\n".encode())
    out.both(f"* {failed:6d} TEST{' ' if failed == 1 else 'S'} FAILED              *\n".encode())
    out.both(b"************************************\n")

    out.close()
    return 1 if problems else 0


def run_single(binary, test_list, entries, names, log_path):
    # The whole list in one process. With a log, the files are counted as the suite reports them, and the count is shown at the end; after a failure the
    # last 100 lines are shown.
    if not log_path:
        return subprocess.run([str(binary), str(test_list)] + names, cwd=REPO).returncode
    out = Output(log_path, len(entries))
    out.both(f"Running {out.total} test files in 1 process\n".encode())
    proc = subprocess.Popen([str(binary), str(test_list)] + names, cwd=REPO, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    lines, done = [], 0
    for line in proc.stdout:
        out.log.write(line)
        lines.append(line)
        if line.startswith(FIRST_FILE):
            done += 1
            out.progress(done)
    proc.wait()
    if out.tty and done < out.total:
        out.term.write(b"\n")
    count_line = next((i for i in range(len(lines) - 1, -1, -1) if b"NUMBER OF TESTS" in lines[i]), None)
    if proc.returncode != 0:
        out.term.write(b"".join(lines[-100:]))
    elif count_line is not None:
        out.term.write(b"\n" + b"".join(lines[max(count_line - 1, 0):count_line + 4]))
    out.close()
    return proc.returncode


def main():
    args = sys.argv[1:]
    log_path = None
    if args[:1] == ["--log"] and len(args) > 1:
        log_path = Path(args[1])
        args = args[2:]
    if len(args) < 2:
        sys.exit("Usage: runTestSuite.py [--log <file>] <testSuite binary> <list file> [<entry> ...]")
    binary, test_list, names = Path(args[0]).resolve(), Path(args[1]).resolve(), args[2:]
    entries = read_entries(test_list)
    unknown = [name for name in names if name not in entries]
    if unknown:
        sys.exit(f"Not in {test_list.name}: {' '.join(unknown)}")
    if names:
        entries = [entry for entry in entries if entry in names]
    processors = os.cpu_count() or 1
    processes = int(os.environ.get("TESTSUITE_PROCESSES") or (processors - 1 if processors >= 4 else processors))
    if processes == 1:
        return run_single(binary, test_list, entries, names, log_path)
    return run_parallel(binary, test_list, entries, processes, log_path)


if __name__ == "__main__":
    sys.exit(main())
