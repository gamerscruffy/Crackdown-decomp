"""Run one trail search over both trail indexes: Decomp (src + tools) and the CD2 decomp copy.

    python -I tools/tsearch.py grep [trail grep options] <pattern>
    python -I tools/tsearch.py ask  [trail ask options] "<query>"

Options pass straight to trail (e.g. --fixed, -i, --in src/shared/, -n 5). Output is trail's own, one section per
index. The CD2 copy is static, so it is searched with --no-refresh. Ghidra output is not indexed on purpose
(docs/REFERENCE.md): use tools/fn.py for it.
"""
import os
import subprocess
import sys

DECOMP = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
INDEXES = [
    ("Decomp", DECOMP, []),
    ("CD2 decomp", os.path.join(os.path.dirname(DECOMP), "cd2_decomp"), ["--no-refresh"]),
]
COMMANDS = ("grep", "ask")


def main():
    if len(sys.argv) < 3 or sys.argv[1] not in COMMANDS:
        sys.exit(__doc__)
    command, args = sys.argv[1], sys.argv[2:]
    status = 0
    for label, root, extra in INDEXES:
        print(f"===== {label} ({root})", flush=True)
        if not os.path.isdir(root):
            print("index root missing, skipped")
            continue
        # trail is an npm shim (trail.cmd on Windows), so let the shell resolve it.
        result = subprocess.run(["trail", command, *extra, *args, root], cwd=DECOMP, shell=(os.name == "nt"))
        status = status or result.returncode
    sys.exit(status)


if __name__ == "__main__":
    main()
