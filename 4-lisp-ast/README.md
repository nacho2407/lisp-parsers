# 🌳 4. LISP AST

**한국어** | [English](./README_en.md)

***LISP 스타일 식의 AST를 생성하는 flex와 GNU Bison 구문 분석기***

LISP 스타일 식을 읽어 AST(Abstract Syntax Tree)를 생성하고, 식마다 트리를 출력합니다. 식의 값은 계산하지 않습니다.


## 🎮 프로젝트 소개

- 어휘 분석기는 정수, 식별자, 괄호, 연산자, 함수 이름, 줄바꿈을 flex로 나눕니다. 연산자는 `+`, `-`, `*`, `/`, 함수 이름은 `abs`, `setq`, `print`이고, 공백과 `;`부터 줄 끝까지의 주석은 건너뛰며, 어느 규칙에도 맞지 않는 글자는 무시합니다

- GNU Bison이 생성한 LR 구문 분석기가 Reduce하면서 **AST 노드**를 생성합니다. 노드는 정수(`Int`), 식별자(`Sym`), 함수(`Func`), 빈 값(`NIL`)이고, 함수 노드는 왼쪽과 오른쪽 자식을 하나씩 가집니다

- 식 하나를 다 읽으면 **트리를 출력**하고 해제합니다


## ✨ 구현 결과

- **문법**

  아래 EBNF를 따릅니다. 공백과 주석은 토큰 사이에서 건너뛰고, 식 사이의 줄바꿈과 빈 줄은 별도로 처리합니다

  ```EBNF
  <input> ::= <term> { <term> } ;
  <term> ::= <expression> | <newline> ;

  <expression> ::= '(' <operator> <operand> { <operand> } ')'
                 | '(' "abs" <operand> ')'
                 | '(' "setq" <synonym> <operand> ')'
                 | '(' "print" <operand> ')'
                 | '(' ')'
                 ;
  <operator> ::= '+' | '-' | '*' | '/' ;
  <operand> ::= <iliteral> | <synonym> | <expression> ;

  <iliteral> ::= [ '+' | '-' ] <digit> { <digit> } ;
  <digit> ::= '0' | '1' | '2' | '3' | '4' | '5' | '6' | '7' | '8' | '9' ;

  <synonym> ::= <non_digit> { <non_digit> | <digit> } ;  (* abs, setq, print 제외 *)
  <non_digit> ::= '_' | <alphabet> ;
  <alphabet> ::= 'a' | ... | 'z' | 'A' | ... | 'Z' ;

  <newline> ::= '\n' ;

  <whitespace> ::= ' ' | '\t' ;
  <comment> ::= ';' { <character> } '\n' ;  (* 줄바꿈을 뺀 글자 *)
  ```

- **산술 연산**

  피연산자를 왼쪽부터 차례로 묶어 함수 노드의 이진 트리를 구성합니다. 피연산자가 하나면 함수 노드 없이 피연산자 노드만 남습니다

  ```sh
  $ printf '%s\n' '(+ 1 2 3)' '(- a (+ 1 2) b)' | ./main
  Func(+)
          Func(+)
                  Int(1)
                  Int(2)
          Int(3)
  Func(-)
          Func(-)
                  Sym(a)
                  Func(+)
                          Int(1)
                          Int(2)
          Sym(b)
  ```

- **`abs`, `setq`, `print`**

  `setq`는 왼쪽에 식별자, 오른쪽에 값을 두고, `abs`와 `print`는 왼쪽에 피연산자, 오른쪽에 `NIL`을 둡니다. 트리만 구성할 뿐 값을 저장하거나 출력하지는 않습니다

  ```sh
  $ printf '%s\n' '(setq x (* 2 y))' '(print x)' '(abs -1)' | ./main
  Func(setq)
          Sym(x)
          Func(*)
                  Int(2)
                  Sym(y)
  Func(print)
          Sym(x)
          NIL
  Func(abs)
          Int(-1)
          NIL
  ```

- **오류 처리**

  문법에 맞지 않으면 `syntax error`를 출력하고 분석을 멈춥니다. 식이 128단계보다 깊게 중첩되면 `expression too deep`을 출력하고 종료 코드 1로 끝납니다

  ```sh
  $ printf '%s\n' '(+ 1' '2)' | ./main
  syntax error
  ```


## 🧑‍💻 작업 상세

### AST 구성

- **목표**

  식의 구조를 계산과 떼어 트리로 나타내고, 함수와 피연산자의 관계를 보여 줍니다

- **구현 내용**

  어휘 분석기는 연산자나 함수 이름을 읽을 때마다 그 이름을 복사해 함수 이름 스택(`func_stk`)에 넣습니다. 구문 분석기는 스택 맨 위의 이름으로 함수 노드를 생성하고, 괄호가 닫혀 식 하나를 Reduce하면 그 이름을 꺼내 해제합니다. 산술 연산은 `Operation_term`의 왼쪽 재귀로 피연산자를 하나 Reduce할 때마다 앞의 트리를 왼쪽 자식으로 하는 새 함수 노드를 생성합니다

- **한계**

  함수 이름 스택의 크기(`MAX_STK`, 128)를 고정해 두어 128단계보다 깊은 식은 받지 않습니다. 정수는 `atoi()`로 변환하므로 `int` 범위를 넘는 값은 검사하지 않습니다

- **관련 코드**

  [`src/yacc.y`](./src/yacc.y), [`src/lex.l`](./src/lex.l), [`src/ast.c`](./src/ast.c), [`include/ast.h`](./include/ast.h)


## 🛠️ 기술 스택

- **Language**: C11

- **Build**: GCC, make

- **Lexer / Parser Generator**: flex, GNU Bison


## 🖥️ 구조

```mermaid
flowchart TD
    input[표준 입력] --> lexer[flex 어휘 분석기]
    lexer --> parser[LR 구문 분석기]
    lexer --> stack[함수 이름 스택]
    parser --> leaf[정수, 식별자, NIL 노드]
    leaf --> func[함수 노드]
    stack --> func
    func -->|안쪽 식| func
    func --> tree[AST]
    tree --> print[트리 출력]
    print --> free[노드 해제]
```


## 📁 디렉토리 구조

```
4-lisp-ast/
├── include/
│   └── ast.h     // AST 노드 구조와 함수 선언
├── src/
│   ├── ast.c     // AST 노드 생성, 출력, 해제
│   ├── lex.l     // flex 어휘 규칙
│   ├── main.c    // 함수 이름 스택 준비와 yyparse() 호출
│   └── yacc.y    // GNU Bison 문법과 AST 구성
└── Makefile      // 빌드 설정
```


## ❓ 빌드 및 실행

### 소스 빌드

- 요구 사항

    - POSIX 환경

    - C11을 지원하는 GCC, make

    - flex, GNU Bison

1. 이 폴더에서 `make`로 빌드

2. 이 폴더에 생긴 `main` 실행

- 참고

    - `make clean`으로 빌드 결과물을 지웁니다


### 실행

`./main`을 실행하고 표준 입력에 식을 한 줄에 하나씩 입력합니다. 터미널에서는 한 줄을 입력할 때마다 식의 AST를 출력합니다.

```sh
$ ./main
(+ 1 (* 2 x))
Func(+)
        Int(1)
        Func(*)
                Int(2)
                Sym(x)
(print x)
Func(print)
        Sym(x)
        NIL
```

- 참고

    - 입력은 EOF까지 읽습니다. 터미널에서 직접 입력할 때는 `Ctrl + D`로 끝냅니다

    - 오류 메시지는 표준 오류로 출력하고, 오류가 발생하면 남은 입력은 처리하지 않습니다

    - 주석은 줄바꿈으로 끝나야 합니다. 줄바꿈 없이 입력이 끝나면 주석의 내용도 입력으로 읽습니다


## ⚖️ 라이선스

이 프로젝트의 코드는 MIT 라이선스로 공개합니다. 자세한 내용은 [LICENSE](../LICENSE)를 확인해 주세요.
