# C++ Mini-Compiler: Phase 1 (Lexical Analysis) 

This repository section encapsulates the engineering design and source documentation for **Phase 1: Lexical Analysis**, which functions as the initial scanning pipeline of the compiler frontend.

---

## 🎯 Phase Overview & Architecture

The primary objective of the Lexical Analyzer (Lexer) is to strip out whitespaces, comments, and invalid characters from the raw source code string, streaming the clean text sequentially to assemble atomic structural elements known as **Tokens**.



### Core Technical Workflow:
1. **Character Streaming**: Ingests raw input character by character from left to right.
2. **State Evaluation**: Evaluates character sequences using a micro state-machine format via pointer lookaheads (`peek()` and `advance()`).
3. **Token Classification**: Categorizes grouped strings into precise system syntax tokens, loading them with their unique type tags.

---

## 📄 Component File Breakdown

### 1. `src/Token.h`
This header file defines the grammatical dictionary for our compiler subset. It encapsulates:
* **`TokenType` (Enumeration)**: Explicitly tags structural categories:
  * `TOKEN_KEYWORD`: Identifies reserved syntax words like `int` and `while`.
  * `TOKEN_IDENTIFIER`: Tags dynamically assigned variables (e.g., `x`, `a`, `cond`).
  * `TOKEN_OPERATOR`: Captures expressions symbols (`=`, `+`, `-`, `*`, `/`).
  * `TOKEN_NUMBER`: Captures concrete numeric constants (e.g., `5`, `10`).
  * `TOKEN_SEMI`: Maps statement terminating semicolons `;`.
* **`Token` (Structure)**: Bundles the designated `TokenType` alongside its actual string text representation (`value`).

### 2. `src/Lexer.h`
This file drives the physical engine of Phase 1. It utilizes memory index references to cycle through the custom source buffer:
* **`nextToken()` Method**: Executes character grouping algorithms. Loops dynamically through digits to group long numbers, or through alphabets to differentiate variable names from system keywords.
* **Lookahead Helpers**: Implements safe standard functions `peek()` and `advance()` to evaluate characters without prematurely incrementing structural source indices.

---

## 📊 Lexical Extraction Matrix

When the Lexer processes standard code elements, it constructs the following mapping layout to pass onto the Stage 2 Parser:

| Input Snippet | Token Classification | Value Mapping |
| :--- | :--- | :--- |
| `int` | `TOKEN_KEYWORD` | `"int"` |
| `x` | `TOKEN_IDENTIFIER` | `"x"` |
| `=` | `TOKEN_OPERATOR` | `"="` |
| `125` | `TOKEN_NUMBER` | `"125"` |
| `;` | `TOKEN_SEMI` | `";"` |

---

## 🛠️ Verification in the Pipeline Dashboard

When executed through the Streamlit graphical portal, Phase 1 renders the underlying stream instantly under the **Phase 1: Lexical Analysis (Tokens)** card block:

```text
// Input Code Trace: int x = 5 + 2;

Token: [KEYWORD] -> int
Token: [IDENTIFIER] -> x
Token: [OPERATOR] -> =
Token: [NUMBER] -> 5
Token: [OPERATOR] -> +
Token: [NUMBER] -> 2
Token: [SEMICOLON] -> ;
