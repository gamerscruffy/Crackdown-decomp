"""Build all decompiled sources with the XDK the way retail was built (LTCG), then compare with retail.

  python -I tools/build.py            # compile changed .cpp (/GL), link build/cd.pe, run pediff
  python -I tools/build.py --diff     # ... and show word diffs of non-matching functions
  python -I tools/build.py --fn Name  # compare only functions whose name contains Name
  python -I tools/build.py --update   # mark MATCHes as `matched` in functions.csv
  python -I tools/build.py --all      # list every function (default: totals + closest misses only)

Retail is LTCG: code generation happens in the linker, so a function only gets its final shape when every
TU it inlines from is linked in. All our .cpp files go into one image, linked with /OPT:NOREF so every
function survives without a fake caller (a caller would change LTCG's inlining decisions). /GL objects are
IL, not COFF code, so tools/objdiff.py cannot read them; compare the linked image with tools/pediff.py. Unresolved externals (modules not decompiled yet) are allowed
with /FORCE:UNRESOLVED; the image is never run.
"""
import glob
import os
import subprocess
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import xdkenv  # noqa: E402

OBJ = os.path.join(ROOT, "build", "obj")
OUT = os.path.join(ROOT, "build", "cd")


def sources():
    return sorted(glob.glob(os.path.join(ROOT, "src", "**", "*.cpp"), recursive=True))


def headers_mtime():
    return max(os.path.getmtime(h) for h in glob.glob(os.path.join(ROOT, "src", "**", "*.h"), recursive=True))


def compile_all():
    os.makedirs(OBJ, exist_ok=True)
    hm = headers_mtime()
    objs, errors = [], 0
    for s in sources():
        rel = os.path.relpath(s, os.path.join(ROOT, "src")).replace(os.sep, "_")
        o = os.path.join(OBJ, rel[:-4] + ".obj")
        objs.append(o)
        if os.path.exists(o) and os.path.getmtime(o) > max(os.path.getmtime(s), hm):
            continue
        r = xdkenv.compile(s, o, xdkenv.BASE_FLAGS + xdkenv.LTCG_FLAGS)
        # Errors only, first 8 per file: warnings (mostly C4291) cost tokens every build and never matter here.
        msgs = [l for l in (r.stdout + r.stderr).splitlines() if ": error" in l or "fatal error" in l]
        if r.returncode:
            errors += 1
            print("FAILED " + os.path.relpath(s, ROOT))
            for m in msgs[:8]:
                print("  " + m.replace(ROOT + os.sep, ""))
    return objs, errors


def anchors():
    """tools/anchors.txt: mangled names retail calls from code we have not decompiled yet. /INCLUDE makes
    each one externally referenced, so LTCG cannot specialise it for the few call sites we do have
    (fold constant arguments, drop checks). Only list a function when retail's body shows it was not
    specialised (e.g. it still tests an argument that all our callers pass as a constant)."""
    p = os.path.join(ROOT, "tools", "anchors.txt")
    if not os.path.exists(p):
        return []
    names = [l.split("#")[0].strip() for l in open(p)]
    return ["-INCLUDE:" + n for n in names if n]


def link(objs):
    rsp = OUT + ".rsp"
    with open(rsp, "w") as f:
        for o in objs:
            f.write('"%s"\n' % o)
    args = [os.path.join(xdkenv.XDK, "bin", "win32", "link.exe"), "-nologo", "-LTCG", "-FORCE:UNRESOLVED",
            "-OPT:NOREF", "-NOENTRY", "-map:" + OUT + ".map", "-out:" + OUT + ".exe", "@" + rsp,
            "xapilib.lib", "xboxkrnl.lib", "libcmt.lib", "libcpmt.lib"] + anchors()
    r = subprocess.run(args, env=xdkenv.env(), capture_output=True, text=True, cwd=ROOT)
    out = r.stdout + r.stderr
    unres = sum(1 for l in out.splitlines() if "LNK2001" in l or "LNK2019" in l)
    fatal = [l for l in out.splitlines() if "fatal error" in l]
    for l in fatal:
        print(l)
    print("linked %s.pe (%d unresolved externals allowed)" % (os.path.relpath(OUT, ROOT), unres))
    return not fatal


def main():
    objs, errors = compile_all()
    if errors:
        sys.exit(1)
    if not link(objs):
        sys.exit(1)
    passthru = [a for a in sys.argv[1:]]
    subprocess.run([sys.executable, "-I", os.path.join(ROOT, "tools", "pediff.py"), OUT + ".pe"] + passthru)


if __name__ == "__main__":
    main()
