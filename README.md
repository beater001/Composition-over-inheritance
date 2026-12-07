# Composition over Inheritance — OOP Discussion Assignment

- **Student Name:** Hà Bảo Long
- **Student ID:** `25120092`
- **Class:** `25CTT2`
- **Course:** Phương pháp Lập trình Hướng đối tượng (Object-Oriented Programming)
- **Instructor:** Trần Duy Thảo
- **Repository:** https://github.com/beater001/Composition-over-inheritance

## Repository Structure

```text
.
├── 25120092_W06.pdf            # Final PDF report
├── README.md                   # Project & build instructions
├── src/                        # Verified C++17 source code
│   ├── README.md
│   ├── part2_payment.cpp       # Part 2 (Example 1): Strategy + Runtime Fallback
│   └── part3_refactoring.cpp   # Part 3: Fragile Base Class demo & FeePolicy refactoring
└── report_latex/               # LaTeX source files for the report
    ├── build.sh
    ├── logo_hcmus_fit.png
    ├── main.tex
    └── references.bib
```

## Build & Run C++ Examples

Requires `g++` supporting C++17 (or newer):

```bash
cd src

# Part 2 – Payment Processing System (Strategy + Fallback)
g++ -std=c++17 -Wall -Wextra -pedantic part2_payment.cpp -o part2_payment
./part2_payment

# Part 3 – Fragile Base Class Problem & Composition Refactoring
g++ -std=c++17 -Wall -Wextra -pedantic part3_refactoring.cpp -o part3_refactoring
./part3_refactoring
```

## Build Report PDF (Optional)

Requires LuaLaTeX (`dvilualatex`) and `biber`:

```bash
cd report_latex
./build.sh
```
