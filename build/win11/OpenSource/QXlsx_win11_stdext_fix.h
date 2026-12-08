#pragma once
// Win11/VS2022 only (written by vs2026_solution_sync.py).
// QXlsx xlsxglobal.h: #ifndef stdext / #define stdext ::std / #include <iterator>
// breaks MSVC STL _STDEXT_BEGIN. Define stdext to itself so that block is
// skipped; the C preprocessor does not recursively expand this.
#ifndef stdext
#  define stdext stdext
#endif
