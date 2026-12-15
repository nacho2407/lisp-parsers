#define Y_TAB_DEF
#include "y.tab.h"

int yyparse(void)
{
    Data data = nil;

    for(int lex = yylex(); lex; lex = yylex()) {
        token(lex, &data);

        writer(data);
        printf("\n");

        if(data.tag == TDUO)
            free_list(data);
    }

    return 0;
}

static void push_int(int value)
{
    if(ip >= MAX_STK) {
        fprintf(stderr, "expression too deep\n");

        exit(1);
    }

    int_stk[ip++] = value;
}

static void push_opt(char oprtr)
{
    if(op >= MAX_STK) {
        fprintf(stderr, "expression too deep\n");

        exit(1);
    }

    opt_stk[op++] = oprtr;
}

void token(int lex, Data* data)
{
    switch(lex) {
        case ILITERAL:
            *data = mkint(atoi(yytext));

            break;
        case SYNONYM:
            *data = mksym(yytext);

            break;
        case LIST_B:
            *data = list();

            break;
        case STRING:
            *data = mkstr(yytext);

            break;
        case OPRTR:
            push_opt(yytext[0]);

            calc();
            calc();

            int second = int_stk[--ip];
            int first = int_stk[--ip];

            switch(opt_stk[--op]) {
                case '+':
                    push_int(first + second);

                    break;
                case '-':
                    push_int(first - second);

                    break;
                case '*':
                    push_int(first * second);

                    break;
                case '/':
                    if(second == 0) {
                        fprintf(stderr, "division by zero\n");

                        exit(1);
                    }

                    push_int(first / second);

                    break;
            }

            *data = mkint(int_stk[--ip]);

            break;
        case SIMPLE_ARITH:
            *data = mkint(oprtr_val);

            break;
        default:
            error();
    }
}

Data list(void)
{
    Data first = nil;

    int lex = yylex();

    if(lex == LIST_E)
        return nil;
    else
        token(lex, &first);
    
    return cons(first, list());
}

static void free_data(Data d)
{
    switch(d.tag) {
        case TSYM:
        case TSTR:
            free(d.sval);

            break;
        case TDUO:
            free_data(d.pval->d[0]);
            free_data(d.pval->d[1]);

            free(d.pval);

            break;
        default:
            break;
    }
}

void calc(void)
{
    int lex = yylex();

    Data element;

    switch(lex) {
        case ILITERAL:
            push_int(atoi(yytext));

            break;
        case LIST_B:
            element = list();

            if(element.tag != TDUO || element.pval->d[0].tag != TINT)
                error();

            push_int(element.pval->d[0].ival);

            free_data(element);

            break;
        case OPRTR:
            push_opt(yytext[0]);

            calc();
            calc();

            int second = int_stk[--ip];
            int first = int_stk[--ip];

            switch(opt_stk[--op]) {
                case '+':
                    push_int(first + second);

                    break;
                case '-':
                    push_int(first - second);

                    break;
                case '*':
                    push_int(first * second);

                    break;
                case '/':
                    if(second == 0) {
                        fprintf(stderr, "division by zero\n");

                        exit(1);
                    }

                    push_int(first / second);

                    break;
            }
            break;
        case SIMPLE_ARITH:
            push_int(oprtr_val);

            break;
        default:
            error();
    }
}
