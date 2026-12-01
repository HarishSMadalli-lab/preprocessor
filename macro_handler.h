#ifndef MACRO_HANDLER_H
#define MACRO_HANDLER_H
#include "preprocessor.h"
int define_macro(MacroTable *table,const char *line);
char *expand_macros(const char *line,const MacroTable *table);
void free_macros(MacroTable *table);
#endif
