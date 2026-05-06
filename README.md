# Hybrid Inventory Manager

A console-based inventory manager with a **C data layer** (binary file I/O) and a **C++ menu/UI layer** (classes + STL).

---

## File structure

```
capstone/
├── include/
│   └── inventory.h          # Item struct + C function declarations
├── src/
│   ├── inventory.c          # C backend (fread/fwrite/fseek)
│   ├── InventoryManager.hpp # C++ class wrapping the C API
│   └── main.cpp             # C++ menu, input validation, main()
├── Makefile
└── README.md
```

---

## Build

```bash
make
```

This compiles `src/inventory.c` with **gcc** (C11) and `src/main.cpp` with **g++** (C++17), then links them into a single executable called `inventory_manager`.

### Requirements
- `gcc` and `g++` (GCC 7+ or Clang 7+)
- GNU Make

---

## Run

```bash
./inventory_manager
```

The program stores all data in `inventory.dat` (binary file) in the current directory.  
Data persists across restarts automatically.

---

## Menu

```
1) Add item
2) View item
3) Update item
4) Delete item
5) List all
6) Exit
```

---

## Short test cases

### Test 1 – Add 3 items, exit, restart, List all shows them
```
> 1  →  id=1, name=Apple,  qty=100, price=0.50
> 1  →  id=2, name=Banana, qty=50,  price=0.25
> 1  →  id=3, name=Cherry, qty=200, price=1.00
> 6  (exit)
./inventory_manager
> 5  →  all 3 items appear
```

### Test 2 – Update persists after restart
```
> 3  →  id=1, new qty=999
> 6  (exit)
./inventory_manager
> 2  →  id=1  →  quantity shows 999
```

### Test 3 – Deleted items don't appear in list or view
```
> 4  →  id=2
> 5  →  Apple and Cherry appear; Banana does NOT
> 2  →  id=2  →  "[ERR] Item #2 not found"
```

### Test 4 – Duplicate IDs are rejected
```
> 1  →  id=1, name=Duplicate  →  "[ERR] Failed – duplicate ID"
```

### Test 5 – Invalid input is re-asked (no crash)
```
> 1  →  id=-5   →  "[!] Must be a positive integer"
         id=0    →  "[!] Must be a positive integer"
         id=abc  →  "[!] Must be a positive integer"
         id=99, name=(empty) → "[!] Name must not be empty"
         price=-1 → "[!] Must be 0 or more"
```

---

## Clean

```bash
make clean
```

Removes object files, the executable, and `inventory.dat`.
