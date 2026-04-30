#**Coding Skills - 2 project**
# 🚁 Cargo Optimizer — Disaster Relief

A **C-based greedy algorithm** that optimizes the loading of disaster relief supplies into a cargo vehicle, maximizing the total urgency score within a given weight capacity.

---

## 📌 Problem Statement

During disaster relief operations, cargo space is limited. Not all supplies can be loaded at once. This tool helps relief coordinators **prioritize what to load** by ranking supplies based on their urgency-to-weight ratio — ensuring the most critical items reach affected areas first.

---

## 🧠 Algorithm

This project implements the **Fractional Knapsack (Greedy)** algorithm:

1. Each supply item is assigned a ratio: `urgency score / weight`
2. Items are sorted in **descending order** of this ratio
3. Items are loaded greedily — fully if capacity allows, fractionally if not
4. The process continues until the cargo is full or all items are loaded

> **Time Complexity:** O(n²) for sorting + O(n) for loading = **O(n²)**  
> **Space Complexity:** O(n)

---

## 🛠️ Tech Stack

- **Language:** C (C99)
- **Standard Libraries:** `stdio.h`, `stdlib.h`
- **Build Tool:** GCC / any standard C compiler

---

## 🚀 Getting Started

### Prerequisites

- GCC compiler installed
- Terminal / Command Prompt

### Compilation

```bash
gcc cargo_optimizer.c -o cargo_optimizer
```

### Run

```bash
./cargo_optimizer
```

---

## 💻 Usage

The program runs interactively in the terminal. Example session:

```
========== CARGO OPTIMIZER - DISASTER RELIEF ==========

Enter number of relief supplies: 3

--- Supply Item 1 ---
Enter supply name: MedKit
Enter category (Medical/Water/Food/Shelter/Other): Medical
Enter weight (kg) of MedKit: 10
Enter urgency score (1-10) for MedKit: 9

--- Supply Item 2 ---
Enter supply name: WaterCan
Enter category: Water
Enter weight (kg) of WaterCan: 20
Enter urgency score (1-10) for WaterCan: 8

--- Supply Item 3 ---
Enter supply name: Tents
Enter category: Shelter
Enter weight (kg) of Tents: 30
Enter urgency score (1-10) for Tents: 6

Enter total cargo capacity (kg): 25
```

### Sample Output

```
========== SUPPLIES SORTED BY URGENCY/WEIGHT RATIO ==========
Supply               Category        Weight(kg)   Urgency      U/W Ratio
--------------------------------------------------------------------
MedKit               Medical         10.00        9.00         0.9000
WaterCan             Water           20.00        8.00         0.4000
Tents                Shelter         30.00        6.00         0.2000

========== CARGO ALLOCATION PROCESS (GREEDY) ==========
Supply               Weight Loaded   Urgency Gained  Remaining Cap.
--------------------------------------------------------------------
MedKit               10.00           9.00            15.00          (Full)
WaterCan             15.00           6.00            0.00           (Fractional: 75.0%)

========== FINAL LOADING PLAN ==========
Total Cargo Capacity: 25.00 kg
Cargo Used: 25.00 kg
Cargo Remaining: 0.00 kg
Total Urgency Score Achieved: 15.00
Capacity Utilization: 100.00%

========== ITEMS TO LOAD ==========
Supply               Category        Quantity (kg)
--------------------------------------------------------------------
MedKit               Medical         10.00
WaterCan             Water           15.00
```

---

## 📦 Supply Categories

| Category | Description |
|----------|-------------|
| `Medical` | First aid kits, medicines, equipment |
| `Water` | Drinking water, purification supplies |
| `Food` | Non-perishable food items |
| `Shelter` | Tents, tarps, blankets |
| `Other` | Miscellaneous relief items |

---

## 📁 Project Structure

```
cargo-optimizer/
│
├── cargo_optimizer.c   # Main source file
└── README.md           # Project documentation
```

---

## ⚠️ Input Constraints

| Field | Constraint |
|-------|------------|
| Number of supplies | Must be a positive integer |
| Weight | Must be > 0 (in kg) |
| Urgency score | Must be ≥ 0 (scale: 1–10 recommended) |
| Cargo capacity | Must be > 0 (in kg) |

---

## 🔮 Future Improvements

- [ ] File-based input/output (CSV support)
- [ ] GUI or web interface for field coordinators
- [ ] 0/1 Knapsack variant (non-divisible supplies)
- [ ] Multi-vehicle / multi-trip optimization
- [ ] Priority categories (e.g., Medical always loaded first)

---

## 📄 License

This project is open-source and free to use for humanitarian and educational purposes.

---

## 🤝 Contributing

Pull requests are welcome! For major changes, please open an issue first to discuss what you'd like to change.

---

> *"Every kilogram counts when lives are at stake."*
