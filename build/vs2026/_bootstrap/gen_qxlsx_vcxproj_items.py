#!/usr/bin/env python3
"""Emit ClCompile/QtMoc items for QXlsx.vcxproj (stdout).

Do not emit ClInclude entries: VS rejects the same header as both ClInclude and QtMoc.
"""
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
QXLSX = ROOT / "opensource" / "QXlsx-1.5.1" / "QXlsx"
REL = r"..\..\..\..\..\opensource\QXlsx-1.5.1\QXlsx"

sources = sorted(p.name for p in (QXLSX / "source").glob("*.cpp"))

print("  <ItemGroup Label=\"SourceFiles\">")
for name in sources:
    print(f'    <ClCompile Include="{REL}\\source\\{name}" />')
print("  </ItemGroup>")
print("  <ItemGroup Label=\"MocFiles\">")
print(f'    <QtMoc Include="{REL}\\header\\xlsxdocument.h" />')
print("  </ItemGroup>")
