%{
#include <stdlib.h>
#include "y.tab.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#ifndef M_E
#define M_E  2.71828182845904523536
#endif

extern double ans_value;
%}

%option caseless

%%

([0-9]+\.?[0-9]*|\.[0-9]+)([eE][+-]?[0-9]+)?   { yylval.p = atof(yytext); return num; }

0x[0-9a-f]+      { yylval.p = strtol(yytext + 2, NULL, 16); return num; }   // Adding binary, octal, hex input
0b[01]+          { yylval.p = strtol(yytext + 2, NULL, 2);  return num; }
0o[0-7]+         { yylval.p = strtol(yytext + 2, NULL, 8);  return num; }

"sin"            { return SIN; }
"cos"            { return COS; }
"tan"            { return TAN; }
"asin"           { return ASIN; }
"acos"           { return ACOS; }
"atan"           { return ATAN; }
"ln"             { return LN; }
"log"            { return LOG; }
"log"[0-9]+      { yylval.p = atof(yytext + 3); return LOGN; }   // Adding log with any base, like log2(8)
"abs"            { return ABS; }
"sqrt"           { return SQRT; }
"max"            { return MAX; }
"min"            { return MIN; }
"quit"|"exit"    { return QUIT; }

"frac"           { yylval.p = 1; return CMD; }   // Adding fraction, scientific, decimal conversion
"sci"            { yylval.p = 2; return CMD; }
"dec"            { yylval.p = 3; return CMD; }
"bin"            { yylval.p = 4; return CMD; }   // Adding base conversion
"oct"            { yylval.p = 5; return CMD; }
"hex"            { yylval.p = 6; return CMD; }

"pi"             { yylval.p = M_PI;      return num; }
"e"              { yylval.p = M_E;       return num; }
"ans"            { yylval.p = ans_value; return num; }

[ \t\r]+         ;
\n               { return '\n'; }
.                { return yytext[0]; }

%%

int yywrap(void) { return 1; }