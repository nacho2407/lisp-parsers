/*!
 * \file y.tab.h
 *
 * \brief 문법 규칙마다 함수를 둔 재귀 하강 구문 분석기 선언
 *        declarations of the recursive descent parser with one function per grammar rule
 */

#ifndef Y_TAB_H
    #define Y_TAB_H

    #include "comp2024.h"
    #include "lex.yy.h"

    // 토큰 버퍼의 크기. 끝의 '\0'까지 포함
    // size of the token buffer, including the trailing '\0'
    #define MAX_BUF 128

    /*!
     * \brief 표준 입력을 끝까지 읽으며 맨 바깥 토큰을 하나씩 출력한다
     *        reads standard input to the end and prints each top-level token
     *
     * \return 항상 0
     *         always 0
     */
    int yyparse(void);

    /*!
     * \brief LA를 보고 정수, 식별자, 리스트 중 하나를 읽는다
     *        reads an integer, an identifier or a list, chosen by LA
     *
     * \return 읽은 값
     *         value read
     */
    Data token(void);

    /*!
     * \brief 공백, 탭, 줄바꿈을 건너뛴다
     *        skips spaces, tabs and newlines
     */
    void whitespace(void);

    /*!
     * \brief 0이거나 0이 아닌 숫자로 시작하는 정수를 읽는다
     *        reads an integer that is 0 or starts with a nonzero digit
     *
     * \return 읽은 정수 값
     *         integer value read
     */
    Data integer(void);

    /*!
     * \brief 1 ~ 9의 숫자 하나를 읽는다
     *        reads one digit from 1 to 9
     */
    void non_zero(void);

    /*!
     * \brief 0 ~ 9의 숫자 하나를 읽는다
     *        reads one digit from 0 to 9
     */
    void digit(void);

    /*!
     * \brief 밑줄이나 영문자로 시작하는 식별자를 읽는다
     *        reads an identifier that starts with an underscore or a letter
     *
     * \return 읽은 식별자 값
     *         identifier value read
     */
    Data synonym(void);

    /*!
     * \brief 밑줄이나 영문자 하나를 읽는다
     *        reads one underscore or letter
     */
    void non_digit(void);

    /*!
     * \brief 영문자 하나를 읽는다
     *        reads one letter
     */
    void alphabet(void);

    /*!
     * \brief )를 만날 때까지 원소를 읽어 리스트로 잇는다
     *        reads elements up to ) and links them into a list
     *
     * \return 읽은 리스트. 원소가 없으면 nil
     *         list read. nil if there are no elements
     */
    Data list(void);

    #ifdef Y_TAB_DEF
        #define Y_TAB_EXT

        // 토큰 버퍼에 다음 글자를 넣을 위치
        // position of the next character in the token buffer
        int bufp = 0;
    #else
        #define Y_TAB_EXT extern 

        extern int bufp;
    #endif

    // 정수와 식별자의 글자를 모으는 토큰 버퍼
    // token buffer that collects the characters of integers and identifiers
    Y_TAB_EXT char* buf;
#endif
