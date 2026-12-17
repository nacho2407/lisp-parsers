# 🔡 0. Recursive Descent Parser

**한국어** | [English](./README_en.md)

***한 글자씩 읽는 어휘 분석기와 직접 작성한 재귀 하강 구문 분석기***

표준 입력에서 정수, 식별자, 리스트를 읽어 LISP 스타일의 리스트 구조로 출력합니다. 어휘 분석기와 구문 분석기를 도구 없이 직접 작성했습니다.


## 🎮 프로젝트 소개

- 어휘 분석기 `yylex()`는 표준 입력에서 **한 글자를 읽어 그대로 반환**합니다. 구문 분석기는 다음 글자를 전역 변수 `LA`에 두고, `match()`로 기대한 글자인지 확인하며 다음 글자로 이동합니다

- 구문 분석기는 문법 규칙마다 함수를 둔 **재귀 하강 방식**입니다. `token()`, `integer()`, `synonym()`, `list()` 등이 `LA`를 보고 따를 규칙을 정합니다

- 읽은 값은 **LISP 스타일의 리스트 구조**로 출력합니다. 값은 `Data` 구조로 구성하고, 맨 바깥 토큰을 하나 읽을 때마다 한 줄씩 출력합니다. 리스트는 `cons()`로 이은 쌍으로 구성해 `(첫 원소 . 나머지)` 형태로 출력합니다


## ✨ 구현 결과

- **문법**

  아래 EBNF를 따릅니다. 공백은 맨 바깥 토큰 사이와 리스트 원소 사이에서 건너뜁니다

  ```EBNF
  <input> ::= { <whitespace> | <token> } ;
  <token> ::= <integer> | <synonym> | '(' <list> ;
  <list> ::= { <whitespace> } ( ')' | <token> <list> ) ;

  <integer> ::= '0' | <non_zero> { <digit> } ;
  <non_zero> ::= '1' | '2' | '3' | '4' | '5' | '6' | '7' | '8' | '9' ;
  <digit> ::= '0' | <non_zero> ;

  <synonym> ::= <non_digit> { <non_digit> | <digit> } ;
  <non_digit> ::= <alphabet> | '_' ;
  <alphabet> ::= 'a' | ... | 'z' | 'A' | ... | 'Z' ;

  <whitespace> ::= ' ' | '\t' | '\n' ;
  ```

- **정수와 식별자**

  정수는 `0`이거나 `0`이 아닌 숫자로 시작하는 숫자열이고, 식별자는 영문자나 `_`로 시작해 영문자, 숫자, `_`가 이어집니다. `0`으로 시작하는 숫자열은 `0`을 별도의 정수로 인식하므로 `007`은 정수 세 개(`0`, `0`, `7`)가 됩니다

  ```sh
  $ printf '%s\n' '42 foo_1' '007' | ./main
  (INT, 42)
  (SYM, foo_1)
  (INT, 0)
  (INT, 0)
  (INT, 7)
  ```

- **리스트**

  괄호 안의 토큰을 차례로 이어 리스트를 구성하고, 빈 리스트 `()`는 `NIL`입니다. 리스트 안에 리스트를 넣을 수 있습니다

  ```sh
  $ printf '%s\n' '(1 (a b) ())' | ./main
  ((INT, 1) . (((SYM, a) . ((SYM, b) . NIL)) . (NIL . NIL)))
  ```

- **오류 처리**

  문법에 맞지 않는 글자를 만나거나 리스트가 닫히기 전에 입력이 끝나면 `syntax error`를 출력하고 종료 코드 1로 끝납니다. 127자보다 긴 정수나 식별자는 `token too long`을 출력하고 종료 코드 1로 끝납니다

  ```sh
  $ printf '%s\n' '(1 2' | ./main
  syntax error
  ```


## 🧑‍💻 작업 상세

### 어휘 분석기

- **목표**

  입력을 한 글자씩 전달해, 토큰 분리까지 구문 분석기가 문법 규칙으로 처리하도록 합니다

- **구현 내용**

  `yylex()`는 `getchar()`의 결과를 그대로 반환합니다. `match(c)`는 `LA`가 `c`이면 다음 글자를 읽고, `match_condition(begin, end)`는 `LA`가 범위 안에 있으면 다음 글자를 읽으며, 둘 다 기대와 다르면 `error()`를 부릅니다

- **관련 코드**

  [`src/lex.yy.c`](./src/lex.yy.c), [`include/lex.yy.h`](./include/lex.yy.h)


### 재귀 하강 구문 분석기

- **목표**

  EBNF의 규칙마다 함수를 두어 입력을 읽고, 읽은 값을 `Data`로 구성해 출력합니다

- **구현 내용**

  `token()`이 `LA`를 보고 `integer()`, `synonym()`, `list()` 중 하나를 고릅니다. `integer()`와 `synonym()`은 읽은 글자를 토큰 버퍼에 모아 `mkint()`, `mksym()`으로 값을 생성하고, 토큰 버퍼에 글자를 넣을 때마다 크기를 확인합니다. `list()`는 `)`를 만날 때까지 자신을 재귀 호출해 원소를 `cons()`로 잇습니다. `yyparse()`는 맨 바깥 토큰을 읽을 때마다 출력하고, 리스트였으면 `free_list()`로 메모리를 해제합니다

- **한계**

  부호를 지원하지 않아 `-1`은 구문 오류가 됩니다. 정수는 `atoi()`로 변환하므로 `int` 범위를 넘는 값은 검사하지 않습니다. 토큰 버퍼의 크기(`MAX_BUF`, 128)를 고정해 두어 127자보다 긴 토큰은 받지 않습니다

- **관련 코드**

  [`src/y.tab.c`](./src/y.tab.c), [`include/y.tab.h`](./include/y.tab.h)


## 🛠️ 기술 스택

- **Language**: C11

- **Build**: GCC, make


## 🖥️ 구조

```mermaid
flowchart TD
    input[표준 입력] --> lexer[한 글자씩 읽기]
    lexer --> token[토큰 종류 판단]
    token --> integer[정수 읽기]
    token --> synonym[식별자 읽기]
    token --> list[리스트 읽기]
    list -->|원소| token
    integer --> data[Data 값]
    synonym --> data
    list --> data
    data --> result[리스트 구조 출력]
```


## 📁 디렉토리 구조

```
0-recursive-descent-parser/
├── include/
│   ├── lex.yy.h    // 어휘 분석 함수와 LA 선언
│   └── y.tab.h     // 구문 분석 함수와 토큰 버퍼 선언
├── src/
│   ├── lex.yy.c    // 한 글자씩 읽는 어휘 분석기
│   ├── main.c      // yyparse() 호출
│   └── y.tab.c     // 재귀 하강 구문 분석기
└── Makefile        // 빌드 설정
```


## ❓ 빌드 및 실행

### 소스 빌드

빌드에 필요한 강의 제공 소스코드는 저장소에 포함하지 않아, 이 프로젝트는 저장소만으로 빌드할 수 없습니다.


## ⚖️ 라이선스

이 프로젝트의 코드는 MIT 라이선스로 공개합니다. 자세한 내용은 [LICENSE](../LICENSE)를 확인해 주세요.
