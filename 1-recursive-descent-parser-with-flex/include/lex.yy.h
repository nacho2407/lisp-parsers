/*!
 * \file lex.yy.h
 *
 * \brief flex 어휘 분석기의 토큰 종류와 계산 결과 변수 선언
 *        declarations of the token kinds of the flex lexer and the computed result variable
 */

#ifndef LEX_YY_H
    #define LEX_YY_H

    #include <ctype.h>
    #include <stdio.h>

    // yylex()가 반환하는 토큰 종류
    // token kinds returned by yylex()
    #define ILITERAL 301
    #define SYNONYM 302
    #define LIST_B 303
    #define LIST_E 304
    #define STRING 305
    #define OPRTR 306
    // 연산자와 정수 두 개로 된 식. 어휘 분석기가 바로 계산해 oprtr_val에 담음
    // operator followed by two integers. the lexer computes it and stores the result in oprtr_val
    #define SIMPLE_ARITH 307

    #define MAX_BUF 128

    #ifdef LEX_YY_DEF
        #define LEX_YY_EXT
    #else
        #define LEX_YY_EXT extern
    #endif

    // SIMPLE_ARITH 토큰의 계산 결과
    // computed result of a SIMPLE_ARITH token
    LEX_YY_EXT int oprtr_val;
#endif
