# 🧩 lisp-parsers

**한국어** | [English](./README_en.md)

***부산대학교 정보컴퓨터공학부 컴파일러(2024-2): LISP 스타일 어휘 / 구문 분석기 모음***

2024.09. ~ 2024.12.

직접 작성한 재귀 하강 구문 분석기부터 flex와 GNU Bison으로 구현한 계산기와 AST 출력기까지, 같은 LISP 스타일 입력을 서로 다른 방식으로 처리하는 어휘 분석기와 구문 분석기 프로젝트 다섯 개를 구현했습니다.


## 🎮 프로젝트 소개

- **학부 컴파일러 강의의 과제**로 진행한 프로젝트들을 모은 저장소입니다. 다섯 폴더는 각각 따로 빌드하고 실행하는 프로그램입니다. 표준 입력에서 LISP 스타일의 식을 읽고, 프로젝트에 따라 읽은 구조, 적용한 생성 규칙, 계산 결과, AST를 출력합니다

- 프로젝트 0은 어휘 분석기와 구문 분석기를 모두 직접 작성했고, 프로젝트 1부터는 flex로 생성한 어휘 분석기를 사용합니다. 프로젝트 2부터는 구문 분석기도 GNU Bison으로 생성한 LR 구문 분석기입니다


## ✨ 구현 결과

| 프로젝트 | 내용 | 어휘 분석 | 구문 분석 |
| --- | --- | --- | --- |
| **[🔡 0. Recursive Descent Parser](./0-recursive-descent-parser/README.md)** | 정수, 식별자, 리스트를 읽어 리스트 구조로 출력 | 직접 작성 | 재귀 하강(직접 작성) |
| **[🔤 1. Recursive Descent Parser with flex](./1-recursive-descent-parser-with-flex/README.md)** | 문자열, 주석, 접두 표기 산술 연산을 추가하고 연산은 계산해 출력 | flex | 재귀 하강(직접 작성) |
| **[🔁 2. LR Parser](./2-lr-parser/README.md)** | 분석하며 적용한 생성 규칙을 Right Parse 순서로 출력 | flex | LR(GNU Bison) |
| **[🧮 3. LISP Calculator](./3-lisp-calculator/README.md)** | `+`, `-`, `*`, `/`, `%`, `abs` 식을 계산해 출력 | flex | LR(GNU Bison) |
| **[🌳 4. LISP AST](./4-lisp-ast/README.md)** | 산술 연산과 `abs`, `setq`, `print` 식의 AST를 출력 | flex | LR(GNU Bison) |


## 🛠️ 기술 스택

- **Language**: C11

- **Build**: GCC, make

- **Lexer / Parser Generator**: flex, GNU Bison


## 📁 디렉토리 구조

```
lisp-parsers/
├── 0-recursive-descent-parser/             // 직접 작성한 어휘 분석기와 재귀 하강 구문 분석기
├── 1-recursive-descent-parser-with-flex/   // flex 어휘 분석기와 재귀 하강 구문 분석기
├── 2-lr-parser/                            // flex 어휘 분석기와 GNU Bison LR 구문 분석기
├── 3-lisp-calculator/                      // LISP 스타일 계산기
└── 4-lisp-ast/                             // LISP 스타일 연산식의 AST 출력
```


## ⚖️ 라이선스

이 프로젝트의 코드는 MIT 라이선스로 공개합니다. 자세한 내용은 [LICENSE](./LICENSE)를 확인해 주세요.
