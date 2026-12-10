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
    """Game .cpp files plus C middleware (.c, compiled as C; its flags come from tuflags.txt, e.g. Lua is not /GL)."""
    return sorted(glob.glob(os.path.join(ROOT, "src", "**", "*.cpp"), recursive=True)
                  + glob.glob(os.path.join(ROOT, "src", "**", "*.c"), recursive=True))


def headers_mtime(c_dir=None):
    """Newest header a source can see: .cpp files ignore the C middleware's headers (src/middleware/**/*.h are
    included only by their own .c files); a .c file sees its own directory's headers plus the game's."""
    mw = os.path.join(ROOT, "src", "middleware") + os.sep
    hs = [h for h in glob.glob(os.path.join(ROOT, "src", "**", "*.h"), recursive=True)
          if not h.startswith(mw) or (c_dir and os.path.dirname(h) == c_dir)]
    return max(os.path.getmtime(h) for h in hs)


TUFLAGS = os.path.join(ROOT, "tools", "tuflags.txt")


def tuflags():
    """Extra cl flags per source file (tools/tuflags.txt: `<path under src/> <flags...>`, # comments).
    Retail's LTCG ran over the whole game, so its whole-program inlining budget left calls out of line that
    LTCG over our small partial program inlines; /Ob1 on a file models that (see the trail learning).
    A path ending in `/` applies to every source under that directory, before that file's own flags."""
    m = {}
    if os.path.exists(TUFLAGS):
        for line in open(TUFLAGS, encoding="utf-8"):
            line = line.split("#", 1)[0].split()
            if line:
                m[line[0].replace("\\", "/")] = line[1:]
    return m


def read_deps(obj):
    """Headers a source included at its last compile (<obj>.deps, written from /showIncludes); None if unknown."""
    fp = obj + ".deps"
    if not os.path.exists(fp):
        return None
    return [l for l in open(fp, encoding="utf-8").read().splitlines() if l]


def deps_mtime(deps):
    mt = 0
    for d in deps:
        try:
            mt = max(mt, os.path.getmtime(d))
        except OSError:
            return float("inf")  # an included header vanished: rebuild
    return mt


def compile_one(job):
    """Compile one source (runs in a worker thread; cl is a separate process). Records <obj>.flags and <obj>.deps."""
    s, o, flags, fp = job
    r = xdkenv.compile(s, o, flags + ["/showIncludes"])
    out = r.stdout + r.stderr
    if not r.returncode:
        open(fp, "w").write(repr(flags))
        marker = "Note: including file:"
        deps = sorted(set(l.split(marker, 1)[1].strip() for l in out.splitlines() if marker in l))
        open(o + ".deps", "w", encoding="utf-8").write(chr(10).join(deps))
    # Errors only, first 8 per file: warnings (mostly C4291) cost tokens every build and never matter here.
    msgs = [l for l in out.splitlines() if ": error" in l or "fatal error" in l]
    return s, r.returncode, msgs[:8]


def compile_all():
    import concurrent.futures
    os.makedirs(OBJ, exist_ok=True)
    base = os.path.getmtime(xdkenv.__file__)  # compiler flag changes rebuild everything
    tum = os.path.getmtime(TUFLAGS) if os.path.exists(TUFLAGS) else 0
    hmc = {None: max(base, headers_mtime())}
    extra = tuflags()
    objs, jobs = [], []
    for s in sources():
        relsrc = os.path.relpath(s, os.path.join(ROOT, "src")).replace(os.sep, "/")
        rel = relsrc.replace("/", "_")
        o = os.path.join(OBJ, os.path.splitext(rel)[0] + ".obj")
        objs.append(o)
        key = os.path.dirname(s) if s.endswith(".c") else None
        if key not in hmc:
            hmc[key] = max(base, headers_mtime(key))
        dirflags = [f for d, fl in extra.items() if d.endswith("/") and relsrc.startswith(d) for f in fl]
        flags = xdkenv.BASE_FLAGS + xdkenv.LTCG_FLAGS + dirflags + extra.get(relsrc, [])
        # A tuflags.txt edit rebuilds only the files whose flags changed (<obj>.flags records the last ones;
        # an object without that record counts as current if it is newer than tuflags.txt).
        fp = o + ".flags"
        if os.path.exists(fp):
            same = open(fp).read() == repr(flags)
        else:
            same = os.path.exists(o) and os.path.getmtime(o) > tum
        # Header staleness: per file from the recorded include list (<obj>.deps); an object compiled before that
        # list existed falls back to the newest header of the whole tree (the old rule) until it is rebuilt.
        deps = read_deps(o) if os.path.exists(o) else None
        hm = max(base, deps_mtime(deps)) if deps is not None else hmc[key]
        if same and os.path.exists(o) and os.path.getmtime(o) > max(os.path.getmtime(s), hm):
            if not os.path.exists(fp):
                open(fp, "w").write(repr(flags))
            continue
        jobs.append((s, o, flags, fp))
    errors = 0
    if jobs:
        workers = max(1, min(len(jobs), os.cpu_count() or 1))
        with concurrent.futures.ThreadPoolExecutor(max_workers=workers) as pool:
            results = list(pool.map(compile_one, jobs))
        for s, rc, msgs in sorted(results):
            if rc:
                errors += 1
                print("FAILED " + os.path.relpath(s, ROOT))
                for m in msgs:
                    print("  " + m.replace(ROOT + os.sep, ""))
    return objs, errors


def anchors():
    """/INCLUDE every non-inline function of ours (from the previous link's map), so LTCG treats each as
    externally called, as in retail, where most callers are code we have not decompiled yet. Without it
    LTCG specialises a function for the few call sites we have (folds constant arguments, drops tests).
    tools/anchors.txt: "-mangled" opts a function out (retail's body shows it was specialised);
    a bare "mangled" line adds one the map does not list yet."""
    names = set()
    mp = OUT + ".map"
    if os.path.exists(mp):
        for line in open(mp, errors="replace"):
            p = line.split()
            if len(p) >= 5 and p[0].startswith("0003:") and p[3] == "f" and p[4].endswith(".obj")                     and ":" not in p[4]:
                names.add(p[1])
    ap = os.path.join(ROOT, "tools", "anchors.txt")
    if os.path.exists(ap):
        for l in open(ap):
            n = l.split("#")[0].strip()
            if n.startswith("-"):
                names.discard(n[1:])
            elif n:
                names.add(n)
    return ["-INCLUDE:" + n for n in sorted(names)]


def link(objs):
    rsp = OUT + ".rsp"
    with open(rsp, "w") as f:
        for o in objs:
            f.write('"%s"\n' % o)
        for a in anchors():  # in the response file: thousands of /INCLUDEs overflow the 32k command line
            f.write('"%s"\n' % a)
    # The link depends only on the response file and the objects, so skip it when neither changed since the
    # last successful one (a rerun for another --fn / --diff then only compares). An empty stamp means "relink".
    stamp = OUT + ".linked"
    want = open(rsp).read()
    if all(os.path.exists(f) for f in (stamp, OUT + ".pe", OUT + ".map")) and open(stamp).read() == want:
        if os.path.getmtime(stamp) > max(os.path.getmtime(f) for f in objs + [__file__, xdkenv.__file__]):
            print("link up to date")
            return True
    open(stamp, "w").close()
    args = [os.path.join(xdkenv.XDK, "bin", "win32", "link.exe"), "-nologo", "-LTCG", "-FORCE:UNRESOLVED",
            "-OPT:NOREF", "-NOENTRY", "-map:" + OUT + ".map", "-out:" + OUT + ".exe", "@" + rsp,
            "xapilib.lib", "xboxkrnl.lib", "libcmt.lib", "libcpmt.lib"]
    r = subprocess.run(args, env=xdkenv.env(), capture_output=True, text=True, cwd=ROOT)
    out = r.stdout + r.stderr
    unres = sum(1 for l in out.splitlines() if "LNK2001" in l or "LNK2019" in l)
    fatal = [l for l in out.splitlines() if "fatal error" in l]
    for l in fatal:
        print(l)
    print("linked %s.pe (%d unresolved externals allowed)" % (os.path.relpath(OUT, ROOT), unres))
    if not fatal:
        open(stamp, "w").write(want)
    return not fatal


def build_lock():
    """Serialise concurrent build.py runs (main session + a subagent share build/): blocks until free."""
    import msvcrt, time
    os.makedirs(os.path.join(ROOT, "build"), exist_ok=True)
    f = open(os.path.join(ROOT, "build", ".lock"), "a+")
    while True:
        try:
            f.seek(0)
            msvcrt.locking(f.fileno(), msvcrt.LK_NBLCK, 1)
            return f
        except OSError:
            time.sleep(2)


def main():
    _lock = build_lock()  # noqa: F841 (released when the process exits)
    objs, errors = compile_all()
    if errors:
        sys.exit(1)
    if not link(objs):
        sys.exit(1)
    passthru = [a for a in sys.argv[1:]]
    subprocess.run([sys.executable, "-I", os.path.join(ROOT, "tools", "pediff.py"), OUT + ".pe"] + passthru)


if __name__ == "__main__":
    main()
