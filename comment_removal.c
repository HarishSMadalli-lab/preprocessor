#include "comment_removal.h"
#include <stdlib.h>
#include <string.h>
char *remove_comments(const char *s) {
 size_t n=strlen(s),i=0,j=0; char *o=malloc(n+1); if(!o)return NULL;
 enum {NORMAL,STR,CHR,LINE,BLOCK} st=NORMAL; int esc=0;
 while(i<n){char c=s[i],d=i+1<n?s[i+1]:0;
  if(st==NORMAL){
   if(c=='"'&&!esc){st=STR;o[j++]=c;}
   else if(c=='\''&&!esc){st=CHR;o[j++]=c;}
   else if(c=='/'&&d=='/'){st=LINE;o[j++]=' ';i++;}
   else if(c=='/'&&d=='*'){st=BLOCK;o[j++]=' ';i++;}
   else o[j++]=c;
   if(c=='\\'&&!esc)esc=1;else esc=0;
  } else if(st==STR||st==CHR){o[j++]=c;if(esc)esc=0;else if(c=='\\')esc=1;else if((st==STR&&c=='"')||(st==CHR&&c=='\''))st=NORMAL;}
  else if(st==LINE){if(c=='\n'){o[j++]='\n';st=NORMAL;}}
  else if(st==BLOCK){if(c=='*'&&d=='/'){i++;st=NORMAL;}else if(c=='\n')o[j++]='\n';}
  i++;
 }
 o[j]=0;return o;
}
