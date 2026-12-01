"""XDK 2.0.4802 compiler environment shared by the build/compare scripts.

`compile(src, obj, flags)` runs xdk/bin/win32/cl.exe (Xenon, 14.00.4404) with INCLUDE/LIB/PATH set to the
XDK only, so no host headers leak in. BASE_FLAGS + OPT_FLAGS are the retail settings found so far.
"""
import os
import subprocess

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
XDK = os.path.join(ROOT, "xdk")
CL = os.path.join(XDK, "bin", "win32", "cl.exe")

# _SECURE_SCL=0: retail std::list iterators are one pointer (checked iterators carry a container pointer).
# No -EHsc: retail game code has no EH tables (the 86 functions with EH data are all CRT/XDK, 82AB+).
BASE_FLAGS = ["-nologo", "-c", "-Gy", "-D_XBOX", "-DNDEBUG", "-D_SECURE_SCL=0",
              "-I", os.path.join(ROOT, "src", "shared")]
OPT_FLAGS = ["-Ox"]
# Retail is LTCG: compile to IL (/GL), code generation happens in link /LTCG. /GF (string pooling): retail
# addresses each string literal with its own lis/addi, never one base shared by adjacent literals (cLog ctor/dtor).
LTCG_FLAGS = ["-Ox", "-GL", "-GF"]


def env():
    e = dict(os.environ)
    e["PATH"] = os.path.join(XDK, "bin", "win32") + os.pathsep + e.get("PATH", "")
    e["INCLUDE"] = os.path.join(XDK, "include", "xbox")
    e["LIB"] = os.path.join(XDK, "lib", "xbox")
    return e


def compile(src, obj, flags=None, opt=False):
    if flags is None:
        flags = BASE_FLAGS
    args = [CL] + flags + (OPT_FLAGS if opt else []) + [src, "-Fo" + obj]
    return subprocess.run(args, env=env(), capture_output=True, text=True, cwd=ROOT)
