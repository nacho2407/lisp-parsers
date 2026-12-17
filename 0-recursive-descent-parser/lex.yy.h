/*!
 * \file lex.yy.h
 *
 * \brief 한 글자씩 읽는 어휘 분석기와 글자 확인 함수 선언
 *        declarations of the character-by-character lexer and the character matching functions
 */

#ifndef LEX_YY_H
    #define LEX_YY_H

    #include "comp2024.h"

    /*!
     * \brief 표준 입력에서 다음 글자를 읽는다
     *        reads the next character from standard input
     *
     * \return 읽은 글자. 입력이 끝나면 EOF
     *         character read. EOF at the end of input
     */
    int yylex(void);

    /*!
     * \brief LA가 c이면 다음 글자를 읽고, 아니면 구문 오류로 종료한다
     *        reads the next character if LA is c, or exits with a syntax error
     *
     * \param c 기대하는 글자
     *          expected character
     */
    void match(int c);

    /*!
     * \brief LA가 begin ~ end 범위 안이면 다음 글자를 읽고, 아니면 구문 오류로 종료한다
     *        reads the next character if begin <= LA <= end, or exits with a syntax error
     *
     * \param begin 범위의 첫 글자
     *              first character of the range
     * \param end 범위의 마지막 글자
     *            last character of the range
     */
    void match_condition(int begin, int end);

    #ifdef LEX_YY_DEF
        #define LEX_YY_EXT
    #else
        #define LEX_YY_EXT extern
    #endif

    LEX_YY_EXT int LA; /* Lookahead global variable */
#endif
