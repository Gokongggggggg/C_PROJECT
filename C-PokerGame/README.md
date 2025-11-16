# C-Terminal-Poker

This is a terminal-based Texas Hold'em Poker game written in C.

The project was built to practice C fundamentals, focusing on data structures, state management, and file I/O.

---

## 🎮 How to Play

### Main Menu
* **[1] New Game:** Starts a new game with 1000 chips for both you and the enemy.
* **[2] Continue:** Loads your chip count from `savedata.txt` (if it exists) and starts a new round.
* **[3] Exit:** Quits the game.

### Game Flow
1.  **The Deal:** You and the enemy each receive two private cards. Five community cards are placed face down.
2.  **Betting Rounds:** The game proceeds for 5 rounds.
3.  **Your Turn:** In each round, you have several choices:
    * **[1] Raise:** Bet an amount. You can also type `ALL IN` to bet all your chips.
    * **[2] Skip Turn:** You do not bet.
    * **[3] Peek Enemy Cards:** A "cheat" function to see the enemy's hand.
    * **[4] End Game:** Forfeits the round.
    * **[5] Exit to Main Menu:** Exits the current game.
4.  **Enemy's Turn:** After your move, the enemy will always bet a fixed 200 chips.
5.  **The Showdown:** After 5 rounds, all community cards are revealed. The game evaluates your best 7-card hand (your 2 cards + 5 community) and compares it to the enemy's.
6.  **Winner:** The player with the higher-ranking hand wins the entire `bettingPool`.
7.  **Save:** The game automatically saves your new chip total to `savedata.txt` before returning to the main menu.

---

## 🛠️ How to Compile & Run

This is a single-file C project.

### Compile
Use `gcc` (or `clang`) to compile:

```bash
gcc your_filename.c -o poker