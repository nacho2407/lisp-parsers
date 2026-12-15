%{
#define LEX_YY_DEF
#include "lex.yy.h"
%}

iliteral        [+-]?[0-9]+
synonym         [_A-Za-z][_A-Za-z0-9]*
list_begin      \(
list_end        \)
whitespace      [ \t\n]+
comment         ;.*\n
string          \"[^\"\n]*\"
operator        [\+\-\/\*]
end             \0
else            .

%%

{iliteral} {
    return ILITERAL;
}

{synonym} {
    return SYNONYM;
}

{list_begin} {
    return LIST_B;
}

{list_end} {
    return LIST_E;
}

{whitespace} {
    /* do nothing */
}

{comment} {
    /* do nothing */
}

{string} {
    return STRING;
}

{operator} {
    return OPRTR;
}

{operator}[ \t]+{iliteral}[ \t]+{iliteral} {
    char operator;
    int first;
    int second;

    sscanf(yytext, "%c %d %d", &operator, &first, &second);

    switch(operator) {
        case '+':
            oprtr_val = first + second;

            break;
        case '-':
            oprtr_val = first - second;

            break;
        case '*':
            oprtr_val = first * second;

            break;
        case '/':
            if(second == 0) {
                fprintf(stderr, "division by zero\n");

                exit(1);
            }

            oprtr_val = first / second;

            break;
    }

    return SIMPLE_ARITH;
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
