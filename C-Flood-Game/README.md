# C-Flood-Game

A classic "Flood It" puzzle game built in C. This project was created as an exercise in C programming, focusing on core concepts like 2D arrays, recursion, and cross-platform terminal manipulation.

---

## 🎮 How to Play

1.  **Objective:** Turn the entire board into one uniform symbol.
2.  **Current Symbol:** Look at the `Current Symbol` on the right side. This is the symbol you will use to flood.
3.  **Cursors:** You control **two cursors** at the same time:
    * Cursor 1 (`>` and `v`): Move with **W, A, S, D**.
    * Cursor 2 (also `>` and `v`): Move with **I, J, K, L**.
4.  **Action:** Press **SPACE** to perform a flood fill at *both* cursor locations. This will change the area of the same symbol at those locations to the new `Current Symbol`.
5.  **Turns:** Every key press (move or fill) costs one turn. Watch your `Turns Left`.
6.  **Level Up:** You win the level when the board is uniform. You get bonus points and move to the next level, which introduces new symbols/colors.
7.  **Game Over:** You lose if your `Turns Left` reaches zero before the board is uniform.
8.  **Exit:** Press **'2'** at any time to quit the game.

---

## 🛠️ How to Compile & Run

This is a single-file C project and requires no external libraries.

### On Linux / macOS

Use `gcc` (or `clang`) to compile:

```bash
gcc Flood.c -o flood_it