# 🔢🔤 Letters and Numbers (Cifras y Letras)

A C++ implementation of the classic **Countdown (*Cifras y Letras*)** game, developed as a Data Structures project at the University of Granada (UGR). It consists of two independent modules: a recursive solver for the **Numbers** round and a dictionary-based optimizer for the **Letters** round using C++ STL data structures.

---

## 📁 Repository Structure

```text
cifrasyletras/
├── include/
│   ├── Dictionary.h
│   ├── LetterBag.h
│   └── LettersSet.h
├── src/
│   ├── data/
│   │   ├── diccionario.txt
│   │   ├── diccionario_small.txt
│   │   ├── letras.txt
│   │   └── letras_con_puntos.txt
│   ├── Dictionary.cpp
│   ├── LetterBag.cpp
│   ├── LettersSet.cpp
│   ├── cantidad_letras.cpp
│   ├── cifras.cpp
│   ├── letras.cpp
│   └── testdiccionario.cpp
├── Makefile
└── README.md
```

---

## 🧩 Modules Overview

### 1. Numbers Game (`cifras`)
Implemented in `src/cifras.cpp`, this program randomly draws 6 numbers from a predefined pool and generates a target number. Using a recursive search algorithm, it explores all valid combinations of basic arithmetic operations (`+`, `-`, `*`, `/`) to find either the exact target or the closest possible approximation.

- **`Resultado` class:** Stores the current numeric value along with a string recording the sequence of operations performed.
- **Recursive Solver:** Explores remaining available numbers and valid operations recursively, tracking the closest solution found and stopping early as soon as an exact match is reached.
- **Interactive Loop:** Displays the available numbers, the target, and the step-by-step operations to reach the best result, allowing the user to play multiple rounds until choosing to exit (`N`).

### 2. Letters Game (`letras`)
Given a random draw of letters, this module finds the best valid word in a dictionary according to either **word length** (`L`) or **letter score** (`P`).

Built around custom ADTs using the C++ Standard Template Library:
- **`Dictionary` (`std::set<std::string>`):** Stores valid words without duplicates and provides efficient lookups.
- **`LettersSet` (`std::map<char, LetterInfo>`):** Maps each letter to its frequency and point value.
- **`LetterBag`:** Represents a bag of letters populated according to their frequencies, supporting random extraction.
- **`InfoPalabra`:** Helper class that counts character frequencies to verify whether a dictionary word can be formed with the drawn letters.

Includes three executables:
- **`testdiccionario`**: Tests dictionary loading, lists words by length, and checks whether a specific word exists.
- **`cantidad_letras`**: Computes character frequencies across a dictionary, assigns normalized scores, and outputs a `LettersSet` file ready for gameplay.
- **`letras`**: Main game loop that loads the dictionary and letter set, draws random letters, finds the optimal word(s), and prompts to play again.

---

## ⚙️ Prerequisites & Compilation

### Prerequisites
- `g++` (C++11 or later)
- `make`

### Build Instructions
From the project root directory, run:

```bash
make clean
make all
```

This will compile all source files and generate the executables inside the `bin/` directory (`cifras`, `letras`, `cantidad_letras`, and `testdiccionario`).

---

## ▶️ Usage

Run the executables from the project root directory:

### Numbers Game
```bash
./bin/cifras
```

### Letters Game

**1. Generate the letter scores file (optional, a pre-generated file is already included in `src/data/`):**
```bash
./bin/cantidad_letras src/data/diccionario.txt src/data/letras.txt src/data/letras_con_puntos.txt
```

**2. Play in Length Mode (`L`) — maximizes word length:**
```bash
./bin/letras src/data/diccionario.txt src/data/letras_con_puntos.txt 8 L
```

**3. Play in Score Mode (`P`) — maximizes total points:**
```bash
./bin/letras src/data/diccionario.txt src/data/letras_con_puntos.txt 8 P
```
*(In both commands, `8` specifies the number of letters drawn from the bag.)*

### Dictionary Tester
```bash
./bin/testdiccionario src/data/diccionario.txt
```

---

## ✒️ Authors

- **Diego Delgado Pérez** — [@diegodelgado9](https://github.com/diegodelgado9)
- **Diego Román Sánchez** — [@diegooors33](https://github.com/diegooors33)
- **Group:** A3 — University of Granada (UGR)
