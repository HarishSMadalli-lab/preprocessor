#define _POSIX_C_SOURCE 200809L
#include "preprocessor.h"
#include "comment_removal.h"
#include "macro_handler.h"
#include "file_inclusion.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static char*readfile(const char*p){FILE*f=fopen(p,"rb");if(!f){fprintf(stderr,"Cannot open %s\n",p);return NULL;}fseek(f,0,SEEK_END);long z=ftell(f);if(z<0){fclose(f);return NULL;}rewind(f);char*s=malloc((size_t)z+1);if(!s){fclose(f);return NULL;}size_t n=fread(s,1,(size_t)z,f);if(ferror(f)){free(s);fclose(f);return NULL;}s[n]=0;fclose(f);return s;}
static char*resolve(const char*cur,const char*name){if(name[0]=='/')return strdup(name);const char*slash=strrchr(cur,'/');if(!slash)return strdup(name);size_t d=slash-cur+1,n=strlen(name);char*p=malloc(d+n+1);if(p){memcpy(p,cur,d);memcpy(p+d,name,n+1);}return p;}
static int haspath(IncludeStack*s,const char*p){for(size_t i=0;i<s->count;i++)if(!strcmp(s->paths[i],p))return 1;return 0;}
static int push(IncludeStack*s,const char*p){if(s->count==s->capacity){size_t c=s->capacity?s->capacity*2:8;char**v=realloc(s->paths,c*sizeof(char*));if(!v)return 0;s->paths=v;s->capacity=c;}s->paths[s->count]=strdup(p);if(!s->paths[s->count])return 0;s->count++;return 1;}
static void pop(IncludeStack*s){if(s->count)free(s->paths[--s->count]);}
void free_include_stack(IncludeStack*s){while(s->count)pop(s);free(s->paths);memset(s,0,sizeof(*s));}
static int isdefine(const char*l){const char*p=l;while(isspace((unsigned char)*p))p++;if(*p++!='#')return 0;while(isspace((unsigned char)*p))p++;return !strncmp(p,"define",6)&&(p[6]==0||isspace((unsigned char)p[6]));}
static int process(const char*path,FILE*out,MacroTable*m,IncludeStack*s){if(haspath(s,path)){fprintf(stderr,"Recursive include: %s\n",path);return 0;}if(!push(s,path))return 0;char*raw=readfile(path);if(!raw){pop(s);return 0;}char*clean=remove_comments(raw);free(raw);if(!clean){pop(s);return 0;}char*save=NULL;for(char*l=strtok_r(clean,"\n",&save);l;l=strtok_r(NULL,"\n",&save)){char*inc=NULL;int r=parse_include(l,&inc);if(r<0){fprintf(stderr,"Malformed include in %s\n",path);free(clean);pop(s);return 0;}if(r==1){char*q=resolve(path,inc);free(inc);if(!q||!process(q,out,m,s)){free(q);free(clean);pop(s);return 0;}free(q);}else if(isdefine(l)){if(define_macro(m,l)<0){fprintf(stderr,"Invalid define in %s\n",path);free(clean);pop(s);return 0;}fputc('\n',out);}else{char*x=expand_macros(l,m);if(!x){free(clean);pop(s);return 0;}fputs(x,out);fputc('\n',out);free(x);}}free(clean);pop(s);return 1;}
int preprocess_file(const char*in,const char*outname,MacroTable*m,IncludeStack*s){FILE*out=fopen(outname,"w");if(!out){fprintf(stderr,"Cannot create %s\n",outname);return 0;}int ok=process(in,out,m,s);if(fclose(out))ok=0;if(!ok)remove(outname);return ok;}
char*make_output_name(const char*in){const char*slash=strrchr(in,'/'),*dot=strrchr(in,'.');if(dot&&slash&&dot<slash)dot=NULL;size_t n=dot?(size_t)(dot-in):strlen(in);char*p=malloc(n+3);if(p){memcpy(p,in,n);memcpy(p+n,".i",3);}return p;}
