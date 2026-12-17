%{
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "y.tab.h"

// yylval.sval에 해제할 문자열이 들어 있는지 여부
// whether yylval.sval holds a string to free
static int sval_active = 0;

/*!
 * \brief 이름을 복사해 함수 이름 스택에 넣고, 스택이 차면 오류를 출력하고 종료한다
 *        pushes a copy of a name, and exits with an error if the function name stack is full
 *
 * \param name 연산자나 함수 이름
 *             operator or function name
 */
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
