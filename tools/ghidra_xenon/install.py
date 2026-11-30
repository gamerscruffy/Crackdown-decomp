"""Install the Xenon (VMX128) language into the project's Ghidra copy and compile it.

Usage (from Decomp/): python -I tools/ghidra_xenon/install.py
Regenerate vmx128.sinc first if gen_vmx128.py changed (see its docstring).
"""
import os
import shutil
import subprocess

HERE = os.path.dirname(os.path.abspath(__file__))
GHIDRA = os.path.join(HERE, "..", "ghidra_12.2_PUBLIC")
LANG = os.path.join(GHIDRA, "Ghidra", "Processors", "PowerPC", "data", "languages")
for f in ("vmx128.sinc", "ppc_64_xenon_be.slaspec", "xenon.ldefs"):
    shutil.copy(os.path.join(HERE, f), os.path.join(LANG, f))
# Xenon reuses the Book-E stvepx/stvepxl encodings (op31 xo807/775) for lvrxl/lvlxl: derive an ISA include without them
isa = open(os.path.join(LANG, "ppc_isa.sinc"), encoding="utf-8").read()
for m in (":stvepx ", ":stvepxl "):
    i = isa.index(m)
    j = isa.index("}", i) + 1
    isa = isa[:i] + "\n".join("# " + l for l in isa[i:j].split("\n")) + isa[j:]
open(os.path.join(LANG, "ppc_isa_xenon.sinc"), "w", encoding="utf-8").write(isa)
sleigh = os.path.join(GHIDRA, "support", "sleigh.bat" if os.name == "nt" else "sleigh")
subprocess.check_call([sleigh, os.path.join(LANG, "ppc_64_xenon_be.slaspec")], stdin=subprocess.DEVNULL)  # launch.bat pauses on stdin
print("installed PowerPC:BE:64:Xenon")
