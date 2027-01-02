"""Build and run the active solution in Ubuntu. Run from the repository root."""

import argparse
import os
from pathlib import Path
import secrets
import shutil
import signal
import subprocess
import sys
import tempfile
import time

OUTPUT_PREVIEW_LIMIT = 5
CXX = shutil.which("g++-14") or "g++"


def build(source, target, check=False):
    flags = ["-std=c++23", "-Wall", "-Wextra", "-Wshadow"]
    if check:
        flags += [
            "-Og", "-g", "-DLOCAL", "-D_GLIBCXX_DEBUG", "-fno-omit-frame-pointer",
            "-fsanitize=address,undefined", "-fno-sanitize-recover=all",
        ]
    else:
        flags += ["-O2", "-D_GLIBCXX_ASSERTIONS"]
    print(f"Compiling {source} with {CXX} (C++23)", flush=True)
    subprocess.run([CXX, *flags, source, "-o", target], check=True)
    return target.resolve()


def execute(program, data, timeout, *args):
    try:
        result = subprocess.run(
            [program, *args], input=data, stdout=subprocess.PIPE, timeout=timeout
        )
    except subprocess.TimeoutExpired as error:
        return error.stdout or b"", f"timeout after {timeout:g}s"
    if result.returncode < 0:
        signum = -result.returncode
        return result.stdout, f"signal {signum} ({signal.strsignal(signum)})"
    status = f"exit code {result.returncode}" if result.returncode else ""
    return result.stdout, status


def difference(expected, actual):
    left, right = expected.split(), actual.split()
    if left == right:
        return ""
    index = next((i for i, (a, b) in enumerate(zip(left, right)) if a != b),
                 min(len(left), len(right)))
    want = left[index][:100] if index < len(left) else b"<end>"
    got = right[index][:100] if index < len(right) else b"<end>"
    return f"token {index + 1}: expected {want!r}, got {got!r}"


def samples(program, inputs, timeout):
    passed = previewed = 0
    for path in inputs:
        answer = path.with_suffix(".out")
        has_answer = answer.is_file()
        if not has_answer and len(inputs) > OUTPUT_PREVIEW_LIMIT:
            print(f"FAIL {path} (missing {answer})")
            continue
        start = time.monotonic()
        output, error = execute(program, path.read_bytes(), timeout)
        elapsed = (time.monotonic() - start) * 1000
        if has_answer and not error:
            error = difference(answer.read_bytes(), output)
        if error:
            print(f"FAIL {path} ({error})")
        elif not has_answer:
            print(f"OUTPUT {path} ({elapsed:.0f} ms)")
            print(output.decode(errors="replace"), end="" if output.endswith(b"\n") else "\n")
            previewed += 1
        else:
            print(f"PASS {path} ({elapsed:.0f} ms)")
            passed += 1
    checked = len(inputs) - previewed
    if checked:
        print(f"{passed}/{checked} passed")
    return passed == checked


def stress(source, args):
    folder = source.parent
    generator, brute = folder / "gen.cpp", folder / "brute.cpp"
    if source in (generator, brute):
        source = folder / "main.cpp"
    for file in (source, generator, brute):
        if not file.is_file():
            sys.exit(f"Missing {file}. Supply gen.cpp (read the seed from cin) and brute.cpp beside the solution.")

    # Keep the three executables on the Linux filesystem for repeated launches.
    with tempfile.TemporaryDirectory() as temp:
        solution = build(source, Path(temp) / "solution")
        reference = build(brute, Path(temp) / "brute")
        generate = build(generator, Path(temp) / "gen")
        os.chdir(folder)
        for i in range(args.count):
            seed = args.seed + i
            data, error = execute(generate, f"{seed}\n".encode(), args.timeout, str(seed))
            expected = actual = b""
            stage = "generator"
            if not error:
                stage = "brute"
                expected, error = execute(reference, data, args.timeout)
            if not error:
                stage = "solution"
                actual, error = execute(solution, data, args.timeout)
                error = error or difference(expected, actual)
            if error:
                failure = Path(".oi-failure") / str(seed)
                failure.mkdir(parents=True, exist_ok=True)
                (failure / "failed.in").write_bytes(data)
                (failure / "expected.out").write_bytes(expected)
                (failure / "actual.out").write_bytes(actual)
                print(f"FAIL seed {seed} ({stage}: {error})\nSaved in {folder / failure}")
                return False
            if (i + 1) % 100 == 0:
                print(f"Passed {i + 1}/{args.count}", flush=True)
        print(f"PASS {args.count} cases starting at seed {args.seed}")
        return True


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("action", choices=["build", "run", "test", "check", "stress"])
    parser.add_argument("source")
    parser.add_argument("--timeout", type=float, default=3, help="seconds per test program")
    parser.add_argument("--count", type=int, default=1000)
    parser.add_argument("--seed", type=int, default=secrets.randbelow(10**9))
    args = parser.parse_args()
    if args.timeout <= 0 or args.count <= 0:
        parser.error("--timeout and --count must be positive")

    # VS Code passes a Windows path relative to the workspace.
    source = Path(args.source.replace("\\", "/"))
    is_cpp = source.suffix == ".C" or source.suffix.lower() in (".cpp", ".cc", ".cxx", ".c++", ".cp")
    if not source.is_file() or not is_cpp:
        parser.error("Open a saved C++ source file first.")
    if args.action == "stress":
        return stress(source, args)

    folder = source.parent
    inputs = []
    if args.action in ("test", "check"):
        inputs = sorted(folder.glob("*.in")) + sorted((folder / "tests").glob("*.in"))
        if not inputs and args.action == "test":
            sys.exit(f"Add an .in file beside {source.name} or in its tests/ folder.")

    output = folder / ".build"
    output.mkdir(exist_ok=True)
    check = args.action == "check"
    target = output / (source.stem + (".checked" if check else ""))
    program = build(source, target, check)
    if args.action == "build":
        print(f"Built {target}")
        return True
    os.chdir(folder)
    if inputs:
        return samples(program, [p.relative_to(folder) for p in inputs], args.timeout)
    print(f"Running {source.name} — enter input below", flush=True)
    os.execv(program, [str(program)])


if __name__ == "__main__":
    try:
        sys.exit(0 if main() else 1)
    except subprocess.CalledProcessError as error:
        sys.exit(error.returncode)
    except OSError as error:
        sys.exit(str(error))
