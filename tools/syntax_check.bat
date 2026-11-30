@echo off
rem Syntax-only check of src\ with the host MSVC (VS 18 BuildTools, x86). It cannot byte-match:
rem matching needs the XDK 2.0.4802 Xenon compiler. tools\syntax_stub\xtl.h stands in for the XDK header.
rem Expected noise: C4291 (placement new without a matching delete) and a vswhere message.
call "C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Auxiliary\Build\vcvars32.bat" >nul
cd /d "%~dp0.."
cl /nologo /Zs /EHsc /W3 /wd4996 /I tools\syntax_stub /I src\shared src\shared\fundamental\*.cpp src\shared\explosionmanager\*.cpp
