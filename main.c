#include "preprocessor.h"
#include <stdio.h>
#include <stdlib.h>
int main(int argc,char**argv){if(argc!=2){fprintf(stderr,"Usage: %s inputfile.c\n",argv[0]);return 1;}char*out=make_output_name(argv[1]);if(!out)return 1;MacroTable m={0};IncludeStack s={0};int ok=preprocess_file(argv[1],out,&m,&s);free_macros(&m);free_include_stack(&s);if(ok)printf("Preprocessing completed successfully: %s\n",out);free(out);return ok?0:1;}
