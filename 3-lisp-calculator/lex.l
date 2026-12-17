%{
#include "y.tab.h"
%}

iliteral        [+-]?[0-9]+
list_begin      \(
list_end        \)
whitespace      [ \t]+
newline         \n
comment         ;.*\n
operator        [\+\-\/\*\%]
op_abs          abs
end             \0
else            .

%%

{iliteral} {
    yylval = atoi(yytext);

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
    return yytext[0];
}

{op_abs} {
    return OP_ABS;
}

{end} {
    return 0;
}

{else} {
    /* do nothing */
}

%%

/*!
 * \brief 입력이 끝났을 때 이어 읽을 입력이 없음을 알린다
 *        tells the scanner that no more input follows
 *
 * \return 항상 1
 *         always 1
 */
int yywrap()
{
    return 1;
}
