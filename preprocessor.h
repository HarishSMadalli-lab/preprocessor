#ifndef PREPROCESSOR_H
#define PREPROCESSOR_H
#include <stddef.h>
typedef struct { char *name, *value; char **params; size_t param_count; int function_like; } Macro;
typedef struct { Macro *items; size_t count, capacity; } MacroTable;
typedef struct { char **paths; size_t count, capacity; } IncludeStack;
char *make_output_name(const char *input);
int preprocess_file(const char *input, const char *output, MacroTable *macros, IncludeStack *stack);
void free_macros(MacroTable *macros);
void free_include_stack(IncludeStack *stack);
#endif
