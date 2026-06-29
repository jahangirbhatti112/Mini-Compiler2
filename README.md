# 🚀 Interactive C++ Mini-Compiler & Phase Visualizer Dashboard

An architectural prototype of a modular, multi-phase compiler engineered in C++ (C++11 standard) that translates a subset of C++ code (supporting assignments, constant expressions, and `while` loops) into optimized Intermediate Representation (TAC) and executable Intel x86 Assembly. The system features an interactive, web-based graphical visualizer built via Python (Streamlit) for real-time compilation phase telemetry.

---

## 🏗️ System Architecture Pipeline

The compiler is cleanly split into an analytical **Frontend** and a synthesis-focused **Backend**, operating linearly across four distinct phases:



1. **Lexical Analysis (Scanner)**: Tokenizes the raw input text.
2. **Syntactic & Semantic Analysis (Parser)**: Validates context-free grammar, executes compile-time optimization, and structures an Abstract Syntax Tree (AST).
3. **Intermediate Code Generation (IR Engine)**: Converts structural logic into unified Three-Address Code (TAC).
4. **Target Code Generation (Code Gen)**: Maps operations onto physical hardware labels and Intel x86 hardware instructions.

---

## 📂 Phase-by-Phase File Mapping & Directory Structure

```text
mini-compiler/
├── app.py                  # Python Streamlit Web Interface Wrapper
├── compiler.exe            # Compiled C++ Single-Shot Engine Executable
└── src/
    ├── Token.h             # Phase 1: Structural Token dictionary declarations
    ├── Lexer.h             # Phase 1: Character streaming scanning state-machine
    ├── AST.h               # Phase 2: Hierarchical Abstract Syntax Tree node shapes
    ├── SymbolTable.h       # Phase 2: Variable memory scoping tracking notebook
    ├── Parser.h            # Phase 2: Recursive-descent grammar compiler & optimizer
    ├── IRGenerator.h       # Phase 3: Three-Address Code (TAC) generation emitter
    ├── CodeGenerator.h     # Phase 4: Intel x86 Assembly generator translator
    └── main.cpp            # System orchestrator engine featuring data stream markers

🛠️ Compilation Phase Breakdowns
🎯 Phase 1: Lexical Analysis
Files: src/Token.h, src/Lexer.h

Mechanism: Ingests raw characters, ignores formatting space, and implements lookahead pointers (peek(), advance()) to bind grouped character values to explicit terminal tags (TOKEN_KEYWORD, TOKEN_IDENTIFIER, TOKEN_NUMBER, TOKEN_OPERATOR, TOKEN_SEMI).

🌿 Phase 2: Syntactic & Semantic Analysis (With Constant Folding)
Files: src/AST.h, src/SymbolTable.h, src/Parser.h

Mechanism: Executes a recursive-descent strategy mapping statements and scoped conditional structures inside curly brackets {}.

⚡ Inline Optimization: Features a native Constant Folding parser optimization. If a math operation consists entirely of literal integers (e.g., 5 + 2), the parser computes the arithmetic expression at compile-time, compressing a deep hierarchical operational tree into a singular optimized node.

// Constant Folding Optimization Profile:
Input Expression: int x = 5 + 2;

Before Optimization (Deep Tree):          After Constant Folding (Flattened):
     AssignmentNode (=)                        AssignmentNode (=)
       ├── Variable: x                           ├── Variable: x
       └── BinaryOpNode (+)                      └── NumberNode: 7
             ├── NumberNode: 5
             └── NumberNode: 2

🧠 Phase 3: Intermediate Code Generation
Files: src/IRGenerator.h

Mechanism: Traverses the finalized AST and emits an independent, un-optimized flat intermediate script using Three-Address Code rules (maximum 3 memory references per evaluation frame), ensuring seamless hardware abstraction.

🛠️ Phase 4: Target Code Generation
Files: src/CodeGenerator.h

Mechanism: Iterates over the AST layout to produce structural, register-compatible Intel x86 Assembly instructions. Assignments load values directly through standard hardware registers (MOV eax, value), while WhileNode instances evaluate states using comparisons and hard jumps (CMP, JE, JMP).

💻 Web IDE Dashboard Visualizer
The frontend web layer (app.py) serves as a production telemetry visualization dashboard. It routes runtime strings securely into the background binary through specialized terminal capturing components, splits execution pipes via standardized tags ([LEXER_START], [PARSER_START]), and renders the compiler components in clean independent grids.

Plaintext
========================================================================
                     COMPILER PORTAL TELEMETRY RUN
========================================================================
[INPUT CODE]: int x = 10 * 5;

[PHASE 1: TOKENS]      -> [KEYWORD]->int, [IDENTIFIER]->x, [OPERATOR]->= ...
[PHASE 2: AST GRAPH]   -> |-- AssignmentNode (=) 
                          |-- Variable: x 
                          |-- NumberNode: 50 (Optimized)
[PHASE 3: TAC RUN]     -> TAC: x = 50 (Optimized/Direct)
[PHASE 4: INTEL ASM]   -> MOV eax, 50 
                          MOV [x], eax
========================================================================
👥 Collaborative Git Branching Strategy
To manage parallel multi-developer modules cleanly without introducing merge conflicts across sub-systems, developers check out feature-isolated branch parameters:

Bash
# 1. Clone the master origin source layout
git clone [https://github.com/jahangirbhatti112/Mini-Compiler2.git](https://github.com/jahangirbhatti112/Mini-Compiler2.git)
cd Mini-Compiler2

# 2. Spin individual feature tracking branches safely
git checkout -b feature-phase1-lexer       # Assigned to Phase 1 Engineer
git checkout -b feature-phase2-parser      # Assigned to Phase 2 Engineer
git checkout -b feature-phase3-ir          # Assigned to Phase 3 Engineer
git checkout -b feature-phase4-backend     # Assigned to Phase 4 Engineer

# 3. Stage designated header updates explicitly
git add src/YourSpecificPhaseFile.h
git commit -m "Phase X: Features integrated and validated successfully"

# 4. Stream branch structures upstream for Pull Request reviews
git push origin feature-phaseX-yourbranch
