"""Single-file compile with the Xenon cl (retail flags, no link): fast syntax/layout check before a full build.

Usage: python -I tools/compile_one.py src/shared/gameobjectmanager/cNonGameBase.cpp
Prints only the compiler's errors/warnings. Layout checks: temporarily add
`typedef char chk[((unsigned)&((Cls*)0)->m_member) == 0xNN ? 1 : -1];` to the .cpp (C2118 = offset mismatch)
and remove it again. This cannot byte-match (the real build is LTCG); use tools/build.py for that.
"""
import os
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import xdkenv

if len(sys.argv) != 2:
    sys.exit(__doc__)
obj = os.path.join(xdkenv.ROOT, "build", "compile_one.obj")
r = xdkenv.compile(sys.argv[1], obj, None, False)
out = (r.stdout + r.stderr).strip()
print(out if out else "OK")
sys.exit(r.returncode)
