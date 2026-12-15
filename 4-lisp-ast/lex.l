%{
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "y.tab.h"

static int sval_active = 0;

static void push_func(char* name)
{
    if(sp >= MAX_STK) {
        fprintf(stderr, "expression too deep\n");

        exit(1);
    }

    func_stk[sp++] = strdup(name);
}
%}

iliteral        [+-]?[0-9]+
list_begin      \(
list_end        \)
whitespace      [ \t]+
newline         \n
comment         ;.*\n
operator        [\+\-\*\/]
func_abs        abs
func_setq       setq
func_print      print
synonym         [_A-Za-z][_A-Za-z0-9]*
end             \0
else            .

%%

{iliteral} {
    if(sval_active) {
        free(yylval.sval);
        sval_active = 0;
    }

    yylval.ival = atoi(yytext);

    return ILITERAL;
}

{list_begin} {
    return '(';
}

{list_end} {
    return ')';
}

{whitespace} {
    /* do nothing */
}

{newline} {
    return NEWLINE;
}

{comment} {
    /* do nothing */
}

{operator} {
    push_func(yytext);

    return OPERATOR;
}

{func_abs} {
    push_func(yytext);

    return FUNC_ABS;
}

{func_setq} {
    push_func(yytext);
    
    return FUNC_SETQ;
}

{func_print} {
    push_func(yytext);
    
    return FUNC_PRINT;
}

{synonym} {
    if(sval_active) {
        free(yylval.sval);
        sval_active = 0;
    }

    yylval.sval = strdup(yytext);

    return SYNONYM;
}

{end} {
    return 0;
}

{else} {
    /* do nothing */
}

%%

int yywrap()
{
    return 1;
}
