# 🔤 1. Recursive Descent Parser with flex

**한국어** | [English](./README_en.md)

***flex로 생성한 어휘 분석기와 직접 작성한 재귀 하강 구문 분석기***

flex로 생성한 어휘 분석기가 정수, 식별자, 문자열, 괄호, 연산자를 토큰으로 나누고, 직접 작성한 재귀 하강 구문 분석기가 이를 LISP 스타일의 리스트 구조로 출력합니다. 접두 표기 산술 연산은 계산해 결과를 정수로 출력합니다.


## 🎮 프로젝트 소개

- 어휘 분석기는 `lex.l`의 규칙으로 **flex**가 생성합니다. `yylex()`가 토큰의 종류를 반환하고, 토큰의 글자는 `yytext`에 남깁니다. 공백과 `;`부터 줄 끝까지의 주석은 건너뛰고, 어느 규칙에도 맞지 않는 글자는 무시합니다

- 구문 분석기는 직접 작성한 **재귀 하강 방식**입니다. `token()`이 토큰마다 `Data`를 생성하고, `list()`가 `)`를 만날 때까지 원소를 잇습니다. 연산자를 만나면 `calc()`로 피연산자 두 개를 읽어 계산합니다

- 출력은 이전 프로젝트와 동일합니다. 값을 `Data` 구조로 구성하고, 맨 바깥 토큰을 하나 읽을 때마다 리스트 구조로 한 줄씩 출력합니다


## ✨ 구현 결과

- **문법**

  아래 EBNF를 따릅니다. 공백과 주석은 토큰 사이에서 건너뜁니다

  ```EBNF
  <input> ::= { <token> } ;
  <token> ::= <iliteral> | <synonym> | <string> | '(' <list> | <operation> ;
  <list> ::= ')' | <token> <list> ;

  <operation> ::= <operator> <operand> <operand> ;
  <operator> ::= '+' | '-' | '*' | '/' ;
  <operand> ::= <iliteral> | '(' <list> | <operation> ;  (* 리스트는 첫 원소가 정수여야 함 *)

  <iliteral> ::= [ '+' | '-' ] <digit> { <digit> } ;
  <digit> ::= '0' | '1' | '2' | '3' | '4' | '5' | '6' | '7' | '8' | '9' ;

  <synonym> ::= <non_digit> { <non_digit> | <digit> } ;
  <non_digit> ::= '_' | <alphabet> ;
  <alphabet> ::= 'a' | ... | 'z' | 'A' | ... | 'Z' ;

  <string> ::= '"' { <character> } '"' ;  (* '"'와 줄바꿈을 뺀 글자 *)

  <whitespace> ::= ' ' | '\t' | '\n' ;
  <comment> ::= ';' { <character> } '\n' ;  (* 줄바꿈을 뺀 글자 *)
  ```

- **정수, 식별자, 문자열**

  정수 앞에는 부호를 붙일 수 있습니다. 문자열은 같은 줄에서 첫 번째로 닫는 따옴표까지이고, 따옴표를 포함해 출력합니다

  ```sh
  $ printf '%s\n' '-42 foo "hello world"' | ./main
  (INT, -42)
  (SYM, foo)
  (STR, "hello world")
  ```

- **리스트와 주석**

  괄호 안의 토큰을 리스트로 잇고, `;`부터 줄 끝까지는 주석으로 건너뜁니다

  ```sh
  $ printf '%s\n' '(1 "str" sym) ; comment' | ./main
  ((INT, 1) . ((STR, "str") . ((SYM, sym) . NIL)))
  ```

- **접두 표기 산술 연산**

  연산자 뒤에 피연산자 두 개를 작성하면 계산한 결과를 정수로 출력합니다. 피연산자로는 정수, 다른 연산, 첫 원소가 정수인 리스트를 사용할 수 있고, 리스트는 첫 원소의 값을 사용합니다. 리스트 안의 연산도 계산해 원소로 넣습니다. 나눗셈은 C의 정수 나눗셈입니다

  ```sh
  $ printf '%s\n' '+ 1 2' '* + 1 2 3' '- 10 (+ 1 2)' '(+ 1 2 x)' | ./main
  (INT, 3)
  (INT, 9)
  (INT, 7)
  ((INT, 3) . ((SYM, x) . NIL))
  ```

- **오류 처리**

  문법에 맞지 않으면 `syntax error`를, 0으로 나누면 `division by zero`를 출력하고 종료 코드 1로 끝납니다. 연산이 128단계보다 깊게 중첩되면 `expression too deep`을 출력하고 종료 코드 1로 끝납니다

  ```sh
  $ printf '%s\n' '/ 7 0' | ./main
  division by zero
  ```


## 🧑‍💻 작업 상세

### flex 어휘 분석기

- **목표**

  글자를 토큰으로 분리하는 작업을 flex 규칙으로 처리해, 구문 분석기가 토큰 단위로 입력을 읽도록 합니다

- **구현 내용**

  토큰 번호는 `lex.yy.h`에 정의하고, 규칙마다 해당 번호를 반환합니다. 부호와 숫자를 붙여 표기한 `-42`는 연산자보다 긴 정수 규칙에 맞아 정수가 됩니다. 연산자 뒤에 정수 두 개가 바로 오는 `+ 1 2` 같은 입력은 flex가 가장 길게 맞는 규칙을 고르므로 하나의 토큰(`SIMPLE_ARITH`)이 되고, 어휘 분석기가 즉시 계산해 결과를 `oprtr_val`에 둡니다

- **관련 코드**

  [`src/lex.l`](./src/lex.l), [`include/lex.yy.h`](./include/lex.yy.h)


### 재귀 하강 구문 분석기와 계산

- **목표**

  토큰을 리스트 구조로 읽고, 중첩된 접두 표기 연산을 계산합니다

- **구현 내용**

  연산자를 만나면 연산자를 연산자 스택에 넣고 `calc()`를 두 번 불러 피연산자를 정수 스택에 넣은 뒤, 두 값을 꺼내 계산한 결과를 다시 넣습니다. `calc()`는 피연산자가 다시 연산이면 같은 과정을 되풀이하므로 중첩된 연산을 안쪽부터 계산합니다

- **한계**

  스택의 크기(`MAX_STK`, 128)를 고정해 두어 128단계보다 깊은 연산은 받지 않습니다. `int` 범위를 넘는 계산은 검사하지 않아 `+ 2147483647 1`의 결과는 `-2147483648`이 되고, `/ -2147483648 -1`은 비정상 종료합니다

- **관련 코드**

  [`src/y.tab.c`](./src/y.tab.c), [`include/y.tab.h`](./include/y.tab.h)


## 🛠️ 기술 스택

- **Language**: C11

- **Build**: GCC, make

- **Lexer Generator**: flex


## 🖥️ 구조

```mermaid
flowchart TD
    input[표준 입력] --> lexer[flex 어휘 분석기]
    lexer --> token[토큰 종류 판단]
    token --> literal[정수, 식별자, 문자열]
    token --> list[리스트 읽기]
    token --> calc[산술 연산 계산]
    list -->|원소| token
    calc -->|피연산자| token
    literal --> data[Data 값]
    list --> data
    calc --> data
    data --> result[리스트 구조 출력]
```


## 📁 디렉토리 구조

```
1-recursive-descent-parser-with-flex/
├── include/
│   ├── lex.yy.h    // 토큰 번호와 oprtr_val 선언
│   └── y.tab.h     // 구문 분석 함수와 계산 스택 선언
├── src/
│   ├── lex.l       // flex 어휘 규칙
│   ├── main.c      // yyparse() 호출
│   └── y.tab.c     // 재귀 하강 구문 분석기와 계산
└── Makefile        // 빌드 설정
```


## ❓ 빌드 및 실행

### 소스 빌드

빌드에 필요한 강의 제공 소스코드는 저장소에 포함하지 않아, 이 프로젝트는 저장소만으로 빌드할 수 없습니다.


## ⚖️ 라이선스

이 프로젝트의 코드는 MIT 라이선스로 공개합니다. 자세한 내용은 [LICENSE](../LICENSE)를 확인해 주세요.
