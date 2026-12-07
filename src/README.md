# Source Code – Composition over Inheritance

- **Author:** Hà Bảo Long
- **Student ID:** `25120092`
- **Class:** `25CTT2`
- **Language:** C++17

## Files

- `part2_payment.cpp`: Part 2 (Example 1) — Composition-based Payment Processing System using the Strategy pattern (`PaymentStrategy`, `CreditCardStrategy`, `DebitCardStrategy`, `QRPaymentStrategy`, `CashStrategy`, and `OrderCheckout` with runtime strategy switching and automatic fallback).
- `part3_refactoring.cpp`: Part 3 — Empirical demonstration of the Fragile Base Class Problem (`Order` / `CardOrder` before and after optimizing `Order::addItems`) and refactoring with Composition (`Order` HAS-A `FeePolicy`, `CardPolicy`, `CashPolicy`) using `std::unique_ptr` and `nullptr` guards.

## Build and Run

Compile and run with `g++` (C++17 or newer):

```bash
g++ -std=c++17 -Wall -Wextra -pedantic part2_payment.cpp -o part2_payment
./part2_payment

g++ -std=c++17 -Wall -Wextra -pedantic part3_refactoring.cpp -o part3_refactoring
./part3_refactoring
```
