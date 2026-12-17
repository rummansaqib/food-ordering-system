# Food Ordering System

**Live demo:** https://rummansaqib.github.io/food-ordering-system/  
**Tech:** C++ · OOP · File handling

A restaurant ordering console app: browse the menu, build a cart, and check out with a full bill including 16% GST and a 10% discount on orders of Rs 3,000 or more.

## Features

- Menu of burgers, desi dishes, pizza, sides and drinks
- Add, update and remove cart items
- Bill with subtotal, discount and GST
- Order history appended to `orders.txt`

## Run it

```bash
g++ -std=c++17 -O2 -o food src/main.cpp
./food
```

## Files

- `src/main.cpp` — the C++ program (classes `MenuItem`, `CartLine`, `Restaurant`)
- `index.html` — browser version

---

Built by **Rumman Saqib** — AI / ML & automation engineer · [rummansaqib.com](https://rummansaqib.com) · [LinkedIn](https://www.linkedin.com/in/rumman-saqib)
