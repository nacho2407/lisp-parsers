# 🔁 2. LR Parser

**한국어** | [English](./README_en.md)

***flex와 GNU Bison으로 생성한 LR 구문 분석기의 Right Parse 출력***

입력을 GNU Bison으로 생성한 LR 구문 분석기로 분석하면서, Reduce에 사용한 생성 규칙을 차례로 출력합니다. Reduce는 Rightmost Derivation의 역순으로 진행되므로 출력은 입력의 Right Parse가 됩니다.


## 🎮 프로젝트 소개

- 어휘 분석기는 이전 프로젝트와 같은 토큰을 flex로 나눕니다. 정수, 식별자, 문자열, 괄호, 연산자를 GNU Bison의 구문 분석기에 넘기고, 공백, 줄바꿈, `;`부터 줄 끝까지의 주석은 건너뛰며, 어느 규칙에도 맞지 않는 글자는 무시합니다

- 구문 분석기는 `yacc.y`의 문법으로 GNU Bison이 생성한 **LR 구문 분석기**입니다. 규칙마다 둔 동작이 Reduce할 때 **그 생성 규칙을 한 줄씩 출력**합니다

- 출력하는 생성 규칙은 아래 기호로 줄여 표기합니다

  | 기호 | 뜻 |
  | --- | --- |
  | **E** | 식 |
  | **I** | 정수 |
  | **S** | 식별자 |
  | **T** | 문자열 |
  | **L** | 리스트 |
  | **M** | 리스트 원소 |
  | **O** | 산술 연산 |


## ✨ 구현 결과

- **문법**

  아래 EBNF를 따릅니다. 공백, 줄바꿈, 주석은 토큰 사이에서 건너뜁니다

  ```EBNF
  <input> ::= <expression> { <expression> } ;
  <expression> ::= <iliteral> | <synonym> | <list> | <string> | <operation> ;

  <list> ::= '(' <element> ')' ;
  <element> ::= <expression> <element> | ε ;

  <operation> ::= <operator> <iliteral> <iliteral> ;
  <operator> ::= '+' | '-' | '*' | '/' ;

  <iliteral> ::= [ '+' | '-' ] <digit> { <digit> } ;
  <digit> ::= '0' | '1' | '2' | '3' | '4' | '5' | '6' | '7' | '8' | '9' ;

  <synonym> ::= <non_digit> { <non_digit> | <digit> } ;
  <non_digit> ::= '_' | <alphabet> ;
  <alphabet> ::= 'a' | ... | 'z' | 'A' | ... | 'Z' ;

  <string> ::= '"' { <character> } '"' ;  (* '"'와 줄바꿈을 뺀 글자 *)

  <whitespace> ::= ' ' | '\t' | '\n' ;
  <comment> ::= ';' { <character> } '\n' ;  (* 줄바꿈을 뺀 글자 *)
  ```

- **Right Parse 출력**

  안쪽의 토큰부터 Reduce하므로 생성 규칙이 아래에서 위로 출력됩니다. 리스트의 원소는 오른쪽 재귀(`M -> E M`)라 마지막 원소 뒤의 `M -> nil`이 먼저 나옵니다

  ```sh
  $ printf '%s\n' '(+ 1 2)' | ./main
  I -> 1
  I -> 2
  O -> + I I
  E -> O
  M -> nil
  M -> E M
  L -> ( M )
  E -> L
  ```

  ```sh
  $ printf '%s\n' 'x "str" 42' | ./main
  S -> x
  E -> S
  T -> "str"
  E -> T
  I -> 42
  E -> I
  ```

- **오류 처리**

  문법에 맞지 않으면 `syntax error`를 출력하고 분석을 멈춥니다. 산술 연산의 피연산자는 정수만 받으므로 `(+ 1 (2))`는 구문 오류입니다

  ```sh
  $ printf '%s\n' '(+ 1 (2))' | ./main
  I -> 1
  syntax error
  ```


## 🧑‍💻 작업 상세

### flex 어휘 분석기

- **목표**

  토큰의 종류와 값을 GNU Bison의 구문 분석기에 넘깁니다

- **구현 내용**

  정수는 `atoi()`로 변환해 `yylval.ival`에, 연산자는 글자를 `yylval.ival`에 넣습니다. 식별자와 문자열은 `strdup()`으로 복사해 `yylval.sval`에 넣고, 괄호가 아닌 다음 토큰을 읽을 때 앞의 복사본을 해제합니다

- **관련 코드**

  [`src/lex.l`](./src/lex.l)


### LR 구문 분석기

- **목표**

  GNU Bison이 생성한 LR 구문 분석기가 Reduce할 때마다 생성 규칙을 출력해, 입력의 Right Parse를 보여 줍니다

- **구현 내용**

  `yacc.y`의 규칙마다 동작을 두어, Reduce할 때 `E -> O`, `O -> + I I`처럼 생성 규칙을 출력합니다. 정수, 식별자, 문자열, 연산자 기호는 토큰의 값으로 출력합니다

- **한계**

  정수는 `atoi()`로 변환하므로 `int` 범위를 넘는 값은 검사하지 않습니다

- **관련 코드**

  [`src/yacc.y`](./src/yacc.y)


## 🛠️ 기술 스택

- **Language**: C99

- **Build**: GCC, make

- **Lexer / Parser Generator**: flex, GNU Bison


## 🖥️ 구조

```mermaid
flowchart TD
    input[표준 입력] --> lexer[flex 어휘 분석기]
    lexer --> parser[LR 구문 분석기]
    parser --> shift[Shift]
    parser --> reduce[Reduce]
    shift --> parser
    reduce --> print[생성 규칙 출력]
    print --> parser
    print --> result[Right Parse]
```


## 📁 디렉토리 구조

```
2-lr-parser/
├── src/
│   ├── lex.l     // flex 어휘 규칙
│   ├── main.c    // yyparse() 호출
│   └── yacc.y    // GNU Bison 문법과 Right Parse 출력
└── Makefile      // 빌드 설정
```


## ❓ 빌드 및 실행

### 소스 빌드

- 요구 사항

    - POSIX 환경

    - C99를 지원하는 GCC, make

    - flex, GNU Bison

1. 이 폴더에서 `make`로 빌드

2. 이 폴더에 생긴 `main` 실행

- 참고

    - `make clean`으로 빌드 결과물을 지웁니다


### 실행

`./main`을 실행하고 표준 입력에 식을 입력합니다. 터미널에서는 한 줄을 입력할 때마다 분석하며 적용한 생성 규칙을 출력합니다.

```sh
$ ./main
42
I -> 42
E -> I
(x)
S -> x
E -> S
M -> nil
M -> E M
L -> ( M )
E -> L
```

- 참고

    - 입력은 EOF까지 읽습니다. 터미널에서 직접 입력할 때는 `Ctrl + D`로 끝냅니다

    - 오류 메시지는 표준 오류로 출력하고, 오류가 발생하면 남은 입력은 처리하지 않습니다

    - 주석은 줄바꿈으로 끝나야 합니다. 줄바꿈 없이 입력이 끝나면 주석의 내용도 입력으로 읽습니다


## ⚖️ 라이선스

이 프로젝트의 코드는 MIT 라이선스로 공개합니다. 자세한 내용은 [LICENSE](../LICENSE)를 확인해 주세요.
