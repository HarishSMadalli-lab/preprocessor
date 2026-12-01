#include "file_inclusion.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
int parse_include(const char*line,char**filename){const char*p=line;*filename=NULL;while(isspace((unsigned char)*p))p++;if(*p++!='#')return 0;while(isspace((unsigned char)*p))p++;if(strncmp(p,"include",7)||(p[7]&&!isspace((unsigned char)p[7])&&p[7]!='<'&&p[7]!='"'))return 0;p+=7;while(isspace((unsigned char)*p))p++;char end;if(*p=='<')end='>';else if(*p=='"')end='"';else return -1;const char*s=++p;while(*p&&*p!=end)p++;if(*p!=end)return -1;size_t n=p-s;*filename=malloc(n+1);if(!*filename)return -1;memcpy(*filename,s,n);(*filename)[n]=0;return 1;}
