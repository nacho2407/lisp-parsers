/*!
 * \file y.tab.h
 *
 * \brief 직접 작성한 재귀 하강 구문 분석기와 산술 연산 스택 선언
 *        declarations of the hand-written recursive descent parser and the arithmetic stacks
 */

#ifndef Y_TAB_H
    #define Y_TAB_H
    
    #include "comp2024.h"
    #include "lex.yy.h"

    // 정수 스택과 연산자 스택의 크기
    // size of the integer stack and the operator stack
    #define MAX_STK 128

    extern int yylex(void);

    /*!
     * \brief 표준 입력을 끝까지 읽으며 맨 바깥 토큰을 하나씩 출력한다
     *        reads standard input to the end and prints each top-level token
     *
     * \return 항상 0
     *         always 0
     */
    int yyparse(void);

    /*!
     * \brief 토큰 종류에 맞는 값을 만들고, 연산자이면 피연산자 두 개를 읽어 계산한다
     *        builds the value of a token, and reads and computes two operands for an operator
     *
     * \param lex 읽은 토큰 종류
     *            kind of the token read
     * \param data 만든 값을 담을 곳
     *             where the built value is stored
     */
    void token(int lex, Data* data);

    /*!
     * \brief )를 만날 때까지 토큰을 읽어 리스트로 잇는다
     *        reads tokens up to ) and links them into a list
     *
     * \return 읽은 리스트. 원소가 없으면 nil
     *         list read. nil if there are no elements
     */
    Data list(void);

    /*!
     * \brief 피연산자 하나를 읽어 계산한 값을 정수 스택에 넣는다
     *        reads one operand and pushes its computed value onto the integer stack
     */
    void calc(void);

    extern char* yytext;

    #ifdef Y_TAB_DEF
        #define Y_TAB_EXT
        
        // 정수 스택과 연산자 스택에 다음 값을 넣을 위치
        // positions of the next values in the integer stack and the operator stack
        int ip = 0;
        int op = 0;
    #else
        #define Y_TAB_EXT extern

        extern int ip;
        extern int op;
    #endif

    // 계산 중인 피연산자와 연산자를 담는 스택
    // stacks of the operands and operators being computed
    Y_TAB_EXT int int_stk[MAX_STK];
    Y_TAB_EXT char opt_stk[MAX_STK];
#endif
