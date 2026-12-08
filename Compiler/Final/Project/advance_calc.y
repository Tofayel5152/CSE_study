%{
#include <stdio.h>
#include <string.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void yyerror(const char *s);
int yylex(void);

double ans_value = 0.0;

#define DEG2RAD(x) ((x) * M_PI / 180.0)
#define RAD2DEG(x) ((x) * 180.0 / M_PI)

static double clean(double v)
{
    return fabs(v) < 1e-12 ? 0.0 : v;
}

static double factorial(double n, int *ok)
{
    double r = 1.0;
    int i;

    if (n < 0 || n != floor(n) || n > 170) {
        *ok = 0;
        return 0.0;
    }
    *ok = 1;
    for (i = 2; i <= (int)n; i++)
        r *= i;
    return r;
}

// Adding fraction, scientific, decimal conversion
static int show_fraction(double v)
{
    double n = 0;
    long d;

    for (d = 1; d <= 10000; d++) {
        n = floor(v * d + 0.5);
        if (fabs(v - n / d) < 1e-9)
            break;
    }
    if (d > 10000) {
        yyerror("no simple fraction found");
        return 0;
    }
    if (d == 1)
        printf("Answer = %.0f\n", n);
    else
        printf("Answer = %.0f/%ld\n", n, d);
    return 1;
}

static void show_sci(double v)
{
    int e = (v == 0) ? 0 : (int)floor(log10(fabs(v)));
    printf("Answer = %ge%d\n", v / pow(10, e), e);
}

static void show_decimal(double v)
{
    char buf[400];
    char *p;

    snprintf(buf, sizeof buf, "%.10f", v);
    p = buf + strlen(buf) - 1;
    while (*p == '0')
        p--;
    if (*p == '.')
        p--;
    p[1] = '\0';
    printf("Answer = %s\n", buf);
}

// Adding base conversion (binary, octal, hex)
static int show_base(double v, int base, const char *prefix)
{
    char digits[70];
    char *p = digits + 69;
    unsigned long long x;

    if (v != floor(v) || fabs(v) >= 9e18) {
        yyerror("base conversion needs a whole number below 9e18");
        return 0;
    }
    x = (unsigned long long)fabs(v);
    *p = '\0';
    do {
        *--p = "0123456789ABCDEF"[x % base];
        x /= base;
    } while (x);
    printf("Answer = %s%s%s\n", v < 0 ? "-" : "", prefix, p);
    return 1;
}

// mode: 0 normal, 1 frac, 2 sci, 3 dec, 4 bin, 5 oct, 6 hex
static void show(int mode, double v)
{
    int ok = 1;

    if (isnan(v)) {
        yyerror("result is not a real number");
        return;
    }
    if (isinf(v)) {
        yyerror("result is infinity (too large, or divide by zero)");
        return;
    }

    if (mode == 0)      printf("Answer = %g\n", v);
    else if (mode == 1) ok = show_fraction(v);
    else if (mode == 2) show_sci(v);
    else if (mode == 3) show_decimal(v);
    else if (mode == 4) ok = show_base(v, 2, "0b");
    else if (mode == 5) ok = show_base(v, 8, "0o");
    else                ok = show_base(v, 16, "0x");

    if (ok)
        ans_value = v;
}
%}

%union { double p; }
%token <p> num LOGN CMD
%token SIN COS TAN ASIN ACOS ATAN LN LOG ABS SQRT MAX MIN QUIT

%left  '+' '-'
%left  '*' '/' '%'
%right UMINUS
%right '^'
%left  '!'

%type <p> exp

%%

input:
      /* empty */
    | input line
    ;

line:
      '\n'
    | QUIT '\n'         { YYACCEPT; }
    | exp '\n'          { show(0, $1); }
    | CMD exp '\n'      { show((int)$1, $2); }
    | error '\n'        { yyerrok; }
    ;

exp:
      exp '+' exp       { $$ = $1 + $3; }
    | exp '-' exp       { $$ = $1 - $3; }
    | exp '*' exp       { $$ = $1 * $3; }
    | exp '/' exp       {
                            if ($3 == 0) {
                                yyerror("division by zero");
                                YYERROR;
                            }
                            $$ = $1 / $3;
                        }
    | exp '%' exp       {
                            if ($3 == 0) {
                                yyerror("modulo by zero");
                                YYERROR;
                            }
                            $$ = fmod($1, $3);
                        }
    | exp '^' exp       { $$ = pow($1, $3); }
    | exp '!'           {
                            int ok;
                            $$ = factorial($1, &ok);
                            if (!ok) {
                                yyerror("factorial needs a whole number from 0 to 170");
                                YYERROR;
                            }
                        }
    | '-' exp %prec UMINUS  { $$ = -$2; }
    | SIN  '(' exp ')'  { $$ = clean(sin(DEG2RAD($3))); }
    | COS  '(' exp ')'  { $$ = clean(cos(DEG2RAD($3))); }
    | TAN  '(' exp ')'  {
                            double r = fmod($3, 180.0);
                            if (r == 90.0 || r == -90.0) {
                                yyerror("tan is undefined at this angle");
                                YYERROR;
                            }
                            $$ = clean(tan(DEG2RAD($3)));
                        }
    | ASIN '(' exp ')'  {
                            if ($3 < -1 || $3 > 1) {
                                yyerror("asin needs a value from -1 to 1");
                                YYERROR;
                            }
                            $$ = RAD2DEG(asin($3));
                        }
    | ACOS '(' exp ')'  {
                            if ($3 < -1 || $3 > 1) {
                                yyerror("acos needs a value from -1 to 1");
                                YYERROR;
                            }
                            $$ = RAD2DEG(acos($3));
                        }
    | ATAN '(' exp ')'  { $$ = RAD2DEG(atan($3)); }
    | LN   '(' exp ')'  {
                            if ($3 <= 0) {
                                yyerror("ln of a non-positive number");
                                YYERROR;
                            }
                            $$ = log($3);
                        }
    | LOG  '(' exp ')'  {
                            if ($3 <= 0) {
                                yyerror("log of a non-positive number");
                                YYERROR;
                            }
                            $$ = log10($3);
                        }
    | LOGN '(' exp ')'  {   // Adding log with any base, like log2(8)
                            if ($1 < 2) {
                                yyerror("log base must be 2 or more");
                                YYERROR;
                            }
                            if ($3 <= 0) {
                                yyerror("log of a non-positive number");
                                YYERROR;
                            }
                            $$ = log($3) / log($1);
                        }
    | ABS  '(' exp ')'  { $$ = fabs($3); }
    | SQRT '(' exp ')'  {
                            if ($3 < 0) {
                                yyerror("sqrt of a negative number");
                                YYERROR;
                            }
                            $$ = sqrt($3);
                        }
    | MAX  '(' exp ',' exp ')'  { $$ = ($3 > $5) ? $3 : $5; }
    | MIN  '(' exp ',' exp ')'  { $$ = ($3 < $5) ? $3 : $5; }
    | num
    | '(' exp ')'       { $$ = $2; }
    ;

%%

int main(void)
{
    return yyparse();
}

void yyerror(const char *s)
{
    fprintf(stderr, "Error: %s\n", s);
}