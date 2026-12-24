# OOP-Project
Conducting this repo for the OOP Project - Fall 2026 (DiningOut - Phase 2)

---

## Phase 2 Inheritance & Header-Only Checklist

> **Reminder (Phase 2 Rule):** All class function bodies must be written directly inside the `.h` files (no separate `.cpp` files for classes — only one `main.cpp`). Every class (except optionally `Money` and `Table`) must print a short `[create]` and `[destroy]` message.

### Inheritance Map

```text
        MenuItem                    Rating
       /   |    \                  /   |   \
      /    |     \                /    |    \
  Drink  MainDish  Dessert       /     |   Waiter
           ^          ^         /      |
           +----------+--------+       |
                      +----------------+
```

- `Drink` inherits from `MenuItem` *(not rated)*
- `MainDish` inherits from `MenuItem` and `Rating`
- `Dessert` inherits from `MenuItem` and `Rating`
- `Waiter` inherits from `Rating` *(not a MenuItem)*

---

### Task 1: Base Classes (`MenuItem.h` & `Rating.h`) — *Adi & Smadi*
- [ ] **`MenuItem.h`**
  - [ ] Add `void print() const` to print shared item details (`#code`, `name`, `price`, `portions`, `description`) so derived classes can call `MenuItem::print()` and append their own details.
  - [ ] Add a base pricing method for `n` plates (used by plain items and inherited by `MainDish`).
  - [ ] Print `[create] MenuItem #...` in constructors and `[destroy] MenuItem #...` in `~MenuItem()`.
  - [ ] Define/initialize static members `liveItemCount = 0` and `nextCode = 101` properly for header-only compilation (e.g., `inline static` or defined below the class in `MenuItem.h`).
- [ ] **`Rating.h`**
  - [ ] Add `~Rating()`.
  - [ ] Print `[create] Rating` in `Rating()` and `[destroy] Rating` in `~Rating()`.

### Task 2: `MainDish.h` — *Adi*
- [ ] Add `#include "MenuItem.h"`, `#include "Rating.h"`, and `#include <iostream>`.
- [ ] Inherit publicly from both bases: `class MainDish : public MenuItem, public Rating`.
- [ ] Update the constructor to accept `(const char* name, const char* description, const Money& price, int portions, int spiceLevel = 0, int preparationTimeMinutes = 0)` and forward the first 4 arguments to `: MenuItem(name, description, price, portions), Rating()`.
- [ ] Print `[create] MainDish` in the constructor and add `~MainDish()` printing `[destroy] MainDish`.
- [ ] Add `void print() const` that calls `MenuItem::print()` and then prints `spiceLevel` (`0..3`) and `preparationTimeMinutes`.
- [ ] Do **not** duplicate the normal pricing rule (inherit it directly from `MenuItem`).

### Task 3: `Drink.h` — *Adi*
- [ ] Add `#include "MenuItem.h"` and `#include <iostream>`.
- [ ] Inherit publicly from `MenuItem` only: `class Drink : public MenuItem`.
- [ ] Update the constructor to accept `(const char* name, const char* description, const Money& price, int portions, CupSize cupSize = medium, bool hot = false)` and forward the first 4 arguments to `: MenuItem(name, description, price, portions)`.
- [ ] Print `[create] Drink` in the constructor and add `~Drink()` printing `[destroy] Drink`.
- [ ] Add `void print() const` that calls `MenuItem::print()` and then prints cup size (`small`/`medium`/`large`) and `hot`/`cold`.
- [ ] Implement `priceForQuantity` using inherited `getPrice()`: if `cupSize == large`, add `500` fils (`largeSurchargeFils`) per drink before multiplying by `quantity`.

### Task 4: `Dessert.h` — *Adi*
- [ ] Add `#include "MenuItem.h"`, `#include "Rating.h"`, and `#include <iostream>`.
- [ ] Inherit publicly from both bases: `class Dessert : public MenuItem, public Rating`.
- [ ] Update the constructor to accept `(const char* name, const char* description, const Money& price, int portions, bool containsNuts = false)` and forward the first 4 arguments to `: MenuItem(name, description, price, portions), Rating()`.
- [ ] Print `[create] Dessert` in the constructor and add `~Dessert()` printing `[destroy] Dessert`.
- [ ] Add `void print() const` that calls `MenuItem::print()` and then prints whether it contains nuts.
- [ ] Implement `priceForQuantity` using inherited `getPrice()`: every 3rd portion is free (`paidPortions = quantity - (quantity / freePortionInterval)`).

### Task 5: `Waiter.h` — *Zaid*
- [ ] Add `#include "Rating.h"` and `#include <iostream>`.
- [ ] Inherit publicly from `Rating`: `class Waiter : public Rating`.
- [ ] Forward `: Rating()` in `Waiter(string n = "")` and `: Rating(other)` in `Waiter(const Waiter& other)` (assigning a new unique `staffNumber` from `nextStaffNumber++`).
- [ ] Print `[create] Waiter #...` in constructors and `[destroy] Waiter #...` in `~Waiter()`.
- [ ] Define/initialize static members (`numberWaiters = 0`, `nextStaffNumber = 1`) for header-only compilation.
- [ ] In `print()`, display staff number and name, then call `printRating()`.
