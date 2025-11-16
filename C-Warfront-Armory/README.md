# C-Warfront-Armory

This is a comprehensive terminal-based application written in C. It combines a full,**CRUD (Create, Read, Update, Delete)** inventory management system with a 2D map exploration mini-game.

The application uses text files (`armory.txt`, `battlefield.txt`) to store and retrieve data, making all changes persistent between sessions.

---


## ✨ Features & How to Use

The application has three main modules accessible from the main menu:

### 1. Battlefield Mode (`[1] Enter Battlefield`)

This is a 2D map exploration game:
* **Objective:** Collect all 5 treasure chests (`C`) randomly placed on the map.
* **Movement:** Use **W, A, S, D** to move your character (`P`).
* **Inventory:** Press **Q** to view the weapons you have collected from chests.
* **Loot:** Opening a chest (`C`) gives you a random weapon from `armory.txt`.
* **Hazards:** Avoid traps (`O`) which result in a "Mission Incompleted."


### 2. Lore (`[2] Tales on Warfront`)

A simple static screen that displays the lore and setting for the game.


### 3. Armory Management (`[3] Weapons Armory`)

This is a password-protected admin panel for managing the game's weapon database.
* **Password:** `Admin!1234`
* **View & Filter:** You can view all weapons or filter by type (Melee, Range, Explosive).
* **Pagination:** The weapon list is paginated (10 items per page), navigable with **'N'** (Next) and **'P'** (Previous).
* **CRUD Actions:**
    * **[I] Insert:** Add a new weapon to `armory.txt` with full validation.
    * **[U] Update:** Change the quantity of an existing weapon.
    * **[D] Delete:** Remove a weapon from the database.
---

## 🛠️ Setup & Running

This project requires two data files to be in the same directory as the executable:
* **`armory.txt`** (contains the weapon database)
* **`battlefield.txt`** (contains the 2D game map)

Both files are included in this project's folder.

### Compile & Run

Use `gcc` to compile the C file:

```bash
gcc your_filename.c -o armory_game