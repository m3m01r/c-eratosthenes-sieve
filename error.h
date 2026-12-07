//      error.h
//      Řešení IJC-DU1, příklad a), 21.3.2024
//      Autor: Tasmassys Danil, xtasmad00, FIT
//      Přeloženo: gcc 10.2
//

#ifndef errorh
#define errorh

#include <stdio.h>
#include <stdarg.h>

void warning(const char *fmt, ...);

void error_exit(const char *fmt, ...);

#endif
