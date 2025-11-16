# C-MaVenture (Multi-Map Dungeon)

This is a terminal-based game, written entirely in C. It was a significant project designed to implement complex data structures to create dynamic game mechanics.

The game features a multi-level world, randomized enemies and items, a priority-based objective system, and a simple shooter mechanic.

---

## 🎮 How to Play

### Main Menu
* **[1] Play Game:** Starts a new game.
* **[2] About:** Shows the controls and map legend.
* **[3] Exit:** Quits the program.

### Game Objective
The goal is to clear all the "chests" (tables) (`n`) across all three maps.

### Game Mechanics
* **Movement:** Use **W, A, S, D** to move. Your character will change to `^`, `<`, `v`, or `>` to show which way you are facing.
* **Map Traversal:**
    * Move to the **far right edge** of a map to travel to the *next* map (if one exists).
    * Move to the **far left edge** to travel to the *previous* map.
* **Combat:**
    * Press **SPACE** to shoot a normal bullet (`*`) in the direction you are facing.
    * Bullets destroy enemies (`X`).
* **Power-ups (`!`)**:
    * Collecting a `!` grants a one-time use power-up, either:
        * **Piercing Shot:** Shoots a bullet that travels through walls.
        * **Omni Shoot:** Shoots normal bullets in all 4 directions at once.
    * Press **SPACE** to use your collected power-up.
* **Chests (Priority Queue):**
    * You must collect the chests in a specific order.
    * The game tracks which chest (`n`) has the highest priority. You can only collect that one.
    * If you try to collect a lower-priority chest, the game will stop you.
* **Win/Lose Conditions:**
    * **You Win:** Collect all chests from the priority queue.
    * **You Lose:** Move to a tile directly adjacent to an enemy (`X`).

---

## 🛠️ Setup & Running

This project requires three map files (`.txt`) to be in the same directory as the executable:
* **`map_1.txt`**
* **`map_2.txt`**
* **`map_3.txt`**

*(These files are included in the project folder. They define the layout with `#` for walls and ` ` for paths.)*

### Compile & Run
Use `gcc` (or `clang`) to compile:
```bash
gcc your_filename.c -o maVenture