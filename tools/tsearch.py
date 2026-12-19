"""Run one trail search over both trail indexes: Decomp (src + tools) and the CD2 decomp copy.

    python -I tools/tsearch.py grep [trail grep options] <pattern>
    python -I tools/tsearch.py ask  [trail ask options] "<query>"
    python -I tools/tsearch.py skeleton <file> [trail skeleton options]
        (one file's API with spans; a relative path is tried in Decomp, then in cd2_decomp)

Options pass straight to trail (e.g. --fixed, -i, --in src/shared/, -n 5). Output is trail's own, one section per
index, minus trail's "[trail] ..." status lines and blank lines; an index without a graph prints one short line.
--verbose prints trail's output unchanged. The CD2 copy is static, so it is searched with --no-refresh.
trail runs through node directly (not the Windows shell), so patterns may contain | ( ) without quoting trouble.
Ghidra output is not indexed on purpose (docs/REFERENCE.md): use tools/fn.py for it.
"""
import os
import shutil
import subprocess
import sys

DECOMP = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
INDEXES = [
    ("Decomp", DECOMP, []),
    ("CD2 decomp", os.path.join(os.path.dirname(DECOMP), "cd2_decomp"), ["--no-refresh"]),
]
COMMANDS = ("grep", "ask", "skeleton")


def trail_command():
    """node + trail.js when the npm shim is found, so cmd.exe never parses the arguments; else the shim via the shell."""
    shim = shutil.which("trail")
    if shim and os.name == "nt":
        js = os.path.join(os.path.dirname(shim), "node_modules", "@trailhq", "trail-code", "dist", "bin", "trail.js")
        if os.path.exists(js):
            return ["node", js], False
    return ["trail"], os.name == "nt"


def main():
    if len(sys.argv) < 3 or sys.argv[1] not in COMMANDS:
        sys.exit(__doc__)
    command, args = sys.argv[1], sys.argv[2:]
    verbose = "--verbose" in args
    args = [a for a in args if a != "--verbose"]
    trail, use_shell = trail_command()
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")
    status = 0
    if command == "skeleton":
        target = args[0]
        root = DECOMP
        if not os.path.isabs(target) and not os.path.exists(os.path.join(DECOMP, target)):
            alt = os.path.join(os.path.dirname(DECOMP), "cd2_decomp")
            if os.path.exists(os.path.join(alt, target)):
                root = alt
        result = subprocess.run(trail + ["skeleton", *args], cwd=root, shell=use_shell,
                                capture_output=True, text=True, encoding="utf-8", errors="replace")
        text = result.stdout + result.stderr
        if verbose:
            print(text.rstrip())
        else:
            print(chr(10).join(ln for ln in text.splitlines() if ln.strip() and not ln.startswith("[trail]")))
        sys.exit(result.returncode)
    for label, root, extra in INDEXES:
        if not os.path.isdir(root):
            print("== %s: index root missing, skipped" % label)
            continue
        result = subprocess.run(trail + [command, *extra, *args, root], cwd=DECOMP, shell=use_shell,
                                capture_output=True, text=True, encoding="utf-8", errors="replace")
        text = result.stdout + result.stderr
        if "no graph" not in text:
            status = status or result.returncode
        if verbose:
            print("===== %s (%s)" % (label, root))
            print(text.rstrip())
            continue
        lines = [ln for ln in text.splitlines() if ln.strip() and not ln.startswith("[trail]")]
        if any("no graph" in ln for ln in lines):
            print("== %s: no trail graph" % label)
            continue
        print("== %s" % label)
        if lines:
            print(chr(10).join(lines))
    sys.exit(status)


if __name__ == "__main__":
    main()
