/*!
 * \file ast.h
 *
 * \brief AST 노드, 노드를 다루는 함수, 함수 이름 스택 선언
 *        declarations of AST nodes, the node functions and the function name stack
 */

#ifndef AST_H
    #define AST_H

    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>

    // 함수 이름 스택의 크기
    // size of the function name stack
    #define MAX_STK 128
    // 자식 노드를 부모보다 더 들여 쓰는 칸 수
    // number of columns a child node is indented more than its parent
    #define TAB_SIZE 8

    /*!
     * \brief AST 노드의 종류
     *        kind of an AST node
     */
    typedef enum _n_type {
        INT,
        SYM,
        STR,
        FUNC,
        NIL
    } n_type;

    // struct _node를 가리키는 포인터 타입
    // pointer type to struct _node
    typedef struct _node* node;
    /*!
     * \brief AST 노드
     *        AST node
     */
    struct _node {
        n_type type;

        // INT 노드의 정수, 또는 SYM, STR, FUNC 노드의 이름
        // integer of an INT node, or name of a SYM, STR or FUNC node
        union {
            int ival;
            char* sval;
        };

        // sval에 해제할 문자열이 들어 있는지 여부
        // whether sval holds a string to free
        int is_sval;

        node left;
        node right;
    };

    #ifdef AST_DEF
        // 빈 값을 나타내는 노드 하나. 여러 곳에서 함께 가리키며 free_node()가 해제하지 않음
        // single node for empty values. shared by many nodes and never freed by free_node()
        struct _node nil = { .type = NIL, .ival = 0, .is_sval = 0, .left = 0, .right = 0 };

        #define AST_EXT
    #else
        extern struct _node nil;

        #define AST_EXT extern
    #endif

    /*!
     * \brief 정수 노드를 만든다
     *        creates an integer node
     *
     * \param n 노드에 담을 정수
     *          integer stored in the node
     * \return 만든 노드
     *         created node
     */
    node mk_int_node(int n);

    /*!
     * \brief 이름을 복사해 식별자 노드를 만든다
     *        creates an identifier node with a copy of the name
     *
     * \param s 식별자 이름
     *          identifier name
     * \return 만든 노드
     *         created node
     */
    node mk_sym_node(char* s);

    /*!
     * \brief 문자열을 복사해 문자열 노드를 만든다
     *        creates a string node with a copy of the string
     *
     * \param s 문자열
     *          string
     * \return 만든 노드
     *         created node
     */
    node mk_str_node(char* s);

    /*!
     * \brief 이름을 복사해 함수 노드를 만든다
     *        creates a function node with a copy of the name
     *
     * \param op 연산자나 함수 이름
     *           operator or function name
     * \param left 왼쪽 자식
     *             left child
     * \param right 오른쪽 자식
     *              right child
     * \return 만든 노드
     *         created node
     */
    node mk_func_node(char* op, node left, node right);

    /*!
     * \brief 노드와 자식 노드, 노드가 가진 문자열을 모두 해제한다
     *        frees a node, its child nodes and the strings they own
     *
     * \param n 해제할 노드. NULL이나 NIL 노드는 해제하지 않음
     *          node to free. NULL and NIL nodes are not freed
     */
    void free_node(node n);

    /*!
     * \brief 노드와 자식 노드를 한 줄에 하나씩 들여 써서 출력한다
     *        prints a node and its child nodes, one per line with indentation
     *
     * \param n 출력할 노드
     *          node to print
     * \param depth 이 노드를 들여 쓸 칸 수
     *              number of columns to indent this node
     */
    void print_tree(node n, int depth);

    // 어휘 분석기가 읽은 연산자와 함수 이름을 담는 함수 이름 스택
    // function name stack of the operators and function names read by the lexer
    AST_EXT char** func_stk;

    // 함수 이름 스택에 다음 이름을 넣을 위치
    // position of the next name in the function name stack
    AST_EXT int sp;
#endif
