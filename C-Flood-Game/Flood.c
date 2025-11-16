#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
  #include <conio.h>   // _getch() di Windows
  #include <windows.h> // Sleep()
#else
  #include <unistd.h>  // usleep() di Linux/Mac
  char _getch() {
      char c;
      scanf(" %c", &c);
      return c;
  }
#endif

#define WIDTH 48
#define HEIGHT 24

// Warna ANSI
#define RESET        "\033[0m"
#define PINK         "\033[38;5;200m"
#define RED          "\033[38;5;196m"
#define CYAN         "\033[1;36m"
#define GREEN        "\033[38;5;82m"
#define WHITE_BG     "\033[47m"
#define BORDER_COLOR "\033[30m"
#define YELLOW       "\033[33m"
#define WHITE        "\033[37m"
#define BLUE         "\033[34m"

#define ROWS 7  
#define COLS 75 

int score = 0;       
int totalScore = 0;  
int level = 1;      


int turnCount = 0;  

// Board
char board[HEIGHT][WIDTH];
char currentSymbol;
char availableSymbols[10] = {'.', '+', '-'}; 
int symbolCount = 3; 

// Posisi dua  panah
int arrowV_x = 0;           
int arrowG_y = 0;          
int arrowV2_x = WIDTH - 1;  
int arrowG2_y = HEIGHT - 1; 

void clearScreen() {
    printf("\033[H\033[J");
}

// ASCII art buatt opening
void showOpening() {
    char asciiArt[ROWS][COLS] = {
        "                  O~~      O~~O~~~~~                      ",
        "                  O~~    O~~ O~~   O~~                O~ ",
        "   O~~       O~~~  O~~ O~~   O~~    O~~     O~ O~~~   O~~ O~~",
        " O~~  O~~  O~~       O~~     O~~    O~~      O~~    O~~  O~~ O~~ O~~  O~~",
        "O~~   O~~ O~~        O~~     O~~    O~~      O~~   O~~   O~~ O~~ O~~  O~~",
        "O~~   O~~  O~~       O~~     O~~   O~~       O~~   O~~   O~~ O~~ O~~  O~~",
        "  O~~ O~~~   O~~~    O~~     O~~~~~         O~~~     O~~ O~~~O~~O~~~  O~~"
    };

    for (int i = 0; i < ROWS; i++) {
        printf("%s\n", asciiArt[i]);
    }
    printf("==========================================================================\n");
    printf("\n");
    printf("\n");
    printf("Highscore: 0\n");
    printf("1. Play\n");
    printf("2. Exit\n");
}


void initializeBoard() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = ' ';
        }
    }
}

int randomBetween(int min, int max) {
    return min + rand() % (max - min + 1);
}


int getTurnAmount(int lvl) {
    if (lvl >= 1 && lvl <= 3) {
        // Level 1 - 3: 11 - 15
        return randomBetween(11, 15);
    } else if (lvl >= 4 && lvl <= 6) {
        // Level 4 - 6: 12 - 15
        return randomBetween(12, 15);
    } else if (lvl >= 7 && lvl <= 9) {
        // Level 7 - 9: 14 - 15
        return randomBetween(14, 15);
    } else {
        // Level > 10: 15 - 16
        return randomBetween(15, 16);
    }
}
int floodFill(int x, int y, char target, char replacement) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT || board[y][x] != target) {
        return 0; 
    }
    board[y][x] =replacement;
    
    int changedCells = 1;
    
    changedCells +=floodFill(x + 1, y, target, replacement);
    changedCells += floodFill(x - 1, y, target, replacement);
    changedCells += floodFill(x, y + 1, target, replacement);
    changedCells += floodFill(x, y - 1, target, replacement);

    return changedCells;
}

void getBoardSymbols(char *symbols, int *count) {
    int found[256] = {0};
    *count = 0;

    for (int i = 0; i <HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            char c = board[i][j];
            if (!found[(unsigned char)c]) {
                found[(unsigned char)c] = 1;
                symbols[(*count)++] = c;
                if (*count >= 10) return;
            }
        }
    }
}

void updateCurrentSymbol() {
    char symbols[10];
    int count = 0;
    getBoardSymbols(symbols, &count);
    if (count > 0) {
        currentSymbol = symbols[rand() % count];
    }
}


int isBoardUniform() {
    char firstSymbol = board[0][0];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] != firstSymbol) {
                return 0;
            }
        }
    }
    return 1;
}

// Cetak board
void printBoard() {
    clearScreen();

  
    int arrowV_toPrint = -1;
    if (arrowV_x >= 0 && arrowV_x < WIDTH) {
        arrowV_toPrint = arrowV_x;
    } else if (arrowV2_x >= 0 && arrowV2_x < WIDTH) {
        arrowV_toPrint = arrowV2_x;
    }
    printf("  ");
    for (int col = 0; col < WIDTH; col++) {
        if (col == arrowV_toPrint)
            printf("v");
        else
            printf(" ");
    }
    printf("\n");

    // Frame atas
    printf("  ");
    printf(WHITE_BG BORDER_COLOR " " RESET);
    for (int col = 0; col < WIDTH; col++) {
        printf(WHITE_BG " " RESET);
    }
    printf(WHITE_BG BORDER_COLOR " " RESET "\n");

   
    for (int i = 0; i < HEIGHT; i++) {

        int arrowG_toPrint = -1;
        if (arrowG_y >= 0 && arrowG_y < HEIGHT) {
            arrowG_toPrint = arrowG_y;
        } else if (arrowG2_y >= 0 && arrowG2_y < HEIGHT) {
            arrowG_toPrint = arrowG2_y;
        }
        if (i == arrowG_toPrint)
            printf(">");
        else
            printf(" ");

        printf(" ");
        printf(WHITE_BG BORDER_COLOR " " RESET);

        // Isi board
        for (int j = 0; j < WIDTH; j++) {
            char c = board[i][j];
            if      (c == '+')  printf(PINK   "%c" RESET, c);
            else if (c == '-')  printf(RED    "%c" RESET, c);
            else if (c == '.')  printf(CYAN   "%c" RESET, c);
            else if (c == '*')  printf(GREEN  "%c" RESET, c);
            else if (c == ',')  printf(YELLOW "%c" RESET, c);
            else if (c == '\'') printf(WHITE  "%c" RESET, c);
            else if (c == '&')  printf(BLUE   "%c" RESET, c);
            else                printf(" ");
        }
        printf(WHITE_BG BORDER_COLOR " " RESET);

       
        if (i == 2)  printf("   Current Symbol: %c", currentSymbol);
        if (i == 4)  printf("   Level: %d", level);
        if (i == 6)  printf("   Score: %d", score);
        if (i == 7)  printf("   Total Score: %d", totalScore);
  
        if (i == 8)  printf("   Turns Left: %d", turnCount);

        if (i == 9)  printf("   W & S: gerakkan '>' (atas/bawah)");
        if (i == 10) printf("   A & D: gerakkan 'v' (kiri/kanan)");
        if (i == 11) printf("   SPACE: fill at cursor");

   
        if (i == 14 && isBoardUniform()) {
            printf("   ?? Level Up! ??");
        }
        printf("\n");
    }

    // Frame bawah
    printf("  ");
    printf(WHITE_BG BORDER_COLOR " " RESET);
    for (int col = 0; col < WIDTH; col++) {
        printf(WHITE_BG " " RESET);
    }
    printf(WHITE_BG BORDER_COLOR " " RESET "\n");

    printf("\033[J");
}

// Animasi Exit
#define MAX 6
const char *leftHeart[MAX] = {
  "  **  ",
  " *  * ",
  "*    NA ",
  "*     ",
  " *  * ",
  "  **  "
};

const char *rightHeart[MAX] = {
  "  **  ",
  " *  * ",
  "RR  *",
  "     *",
  " *  * ",
  "  **  "
};

void animateExit() {
int totalFrames = 20;
    int termWidth = 80;
    int combinedWidth = 12;
    int targetLeft = (termWidth - combinedWidth) / 2;
    int targetRight = targetLeft + 6;
     int leftInitial = -6;
    int rightInitial = termWidth;
     int verticalOffset = 9;

    for (int frame = 0; frame <= totalFrames; frame++){
        int leftPos = leftInitial + ((targetLeft - leftInitial) * frame / totalFrames);
        int rightPos = rightInitial + ((targetRight - rightInitial) * frame / totalFrames);

        clearScreen();
        for (int i = 0; i < verticalOffset; i++){
            printf("\n");
        }
        for (int line = 0; line < MAX; line++){
            if (leftPos > 0) {
                for (int sp = 0; sp < leftPos; sp++) printf(" ");
            }
            if (leftPos < 0){
                int trim = -leftPos;
                if (trim < 6 ){
                    printf("%s", leftHeart[line] + trim);
                }
            } else {
                printf("%s", leftHeart[line]);
            }
            
            int currentColumn = (leftPos > 0 ? leftPos : 0) + 6;
            if (rightPos > currentColumn){
                for (int sp = 0; sp < rightPos - currentColumn; sp++) printf(" ");
            }
            if (rightPos < termWidth){
                int available = termWidth - rightPos;
                if(available < 6){
                    for (int k = 0; k < available; k++){
                        printf("%c", rightHeart[line][k]);
                    }
                } else{
                    printf("%s", rightHeart[line]);
                }
            }
            printf("\n");
        }
        #ifdef _WIN32
            Sleep(100);
        #else
            usleep(100000);
        #endif
    }
    clearScreen();
  for (int i= 0; i <verticalOffset; i++) printf("\n");
    for (int line = 0;line < MAX; line++) {
        for (int sp =0; sp < targetLeft; sp++) printf(" ");
        printf("%s", leftHeart[line]);
        printf("%s",rightHeart[line]);
        printf("\n");
    }
    #ifdef _WIN32
        Sleep(1000);
    #else
        usleep(1000000);
    #endif
}

void updateAvailableSymbols(){
    if(level == 4){
        availableSymbols[symbolCount++] = '*';
    }else if (level == 7){
        availableSymbols[symbolCount++] = ',';
    } else if (level == 10){
        availableSymbols[symbolCount++] = '\'';
    } else if (level == 13){
        availableSymbols[symbolCount++] = '&';
    }
}

void fillBoardWithIslands(){
    srand(time(NULL));
    int x = 0, y = 0;
    
    while (y < HEIGHT){
        int islandWidth = (rand() % 6) + 1;
        int islandHeight = (rand() % 4) + 1;

        if (x + islandWidth > WIDTH){
            islandWidth = WIDTH - x;
        }
        if (y + islandHeight > HEIGHT){
            islandHeight = HEIGHT - y;
        }

        char islandType = availableSymbols[rand() % symbolCount];

        for (int i = 0; i < islandHeight; i++){
            for (int j = 0; j < islandWidth; j++){
                board[y + i][x + j] = islandType;
            }
        }

        x += islandWidth;
        if (x >= WIDTH){
            x = 0;
            y += islandHeight;
        }
    }

    for (int i = 0; i < HEIGHT; i++){
        for (int j = 0; j < WIDTH; j++){
            if (board[i][j] == ' '){
                board[i][j] = availableSymbols[rand() % symbolCount];
            }
        }
    }
    updateCurrentSymbol();
}

void moveArrows(char in){
	
    if(in == 'a' &&arrowV_x > 0) arrowV_x--;
    if(in == 'd' &&arrowV_x < WIDTH - 1) arrowV_x++;
    if(in == 'w' &&arrowG_y > 0) arrowG_y--;
    if(in == 's' &&arrowG_y<  HEIGHT - 1) arrowG_y++;

    if(in == 'j' && arrowV2_x> 0) arrowV2_x--;
    if(in == 'l' && arrowV2_x <WIDTH - 1) arrowV2_x++;
    if(in == 'i' && arrowG2_y >0) arrowG2_y--;
    if(in == 'k' && arrowG2_y < HEIGHT - 1) arrowG2_y++;

    if(in == ' ') {
        char target1 = board[arrowG_y][arrowV_x];
        char target2 = board[arrowG2_y][arrowV2_x];

        int scoreGain = 0;
        if(target1 != currentSymbol){
            scoreGain += floodFill(arrowV_x, arrowG_y, target1, currentSymbol);
        }
        if(target2 !=currentSymbol){
            scoreGain += floodFill(arrowV2_x, arrowG2_y, target2, currentSymbol);
        }

        score += scoreGain;
        totalScore +=scoreGain;

        updateCurrentSymbol();

        if(isBoardUniform()){
            level++;
            totalScore += 100;
            score = 0;
            updateAvailableSymbols();

            turnCount = getTurnAmount(level);

            initializeBoard();
            fillBoardWithIslands();
        }
    }
}

void asciiGenerator(){
   
    const char asciiArt[6][100] = {
"        ____    _    __  __ _____    _____     _______ ____  ____  ____  ____",  
" / ___|  / \\  |  \\/  | ____|  / _ \\ \\   / / ____|  _ \\|  _ \\|  _ \\|  _ \\", 
"| |  _  / _ \\ | |\\/| |  _|   | | | \\ \\ / /|  _| | |_) | |_) | |_) | |_) |",
"| |_| |/ ___ \\| |  | | |___  | |_| |\\ V / | |___|  _ <|  _ <|  _ <|  _ < ",
" \\____/_/   \\_\\_|  |_|_____|  \\___/  \\_/  |_____|_| \\_\\_| \\_\\_| \\_\\_| \\ \\ \\_\\"
    };
    int lines = sizeof(asciiArt) / sizeof(asciiArt[0]);
    for (int i = 0; i < lines; i++) {
        printf("%s\n", asciiArt[i]);
    }
}



int main() {
    srand(time(NULL));
    char menuOption;

    // opening screen
    do {
        showOpening();
        menuOption = _getch();
    } while (menuOption != '1' && menuOption != '2');

    // Jika user milih '2', animasinya jalannn
    if (menuOption == '2') {
        animateExit();
        return 0;
    }

    // User pilih '1'
    clearScreen();
    initializeBoard();
    fillBoardWithIslands();

    turnCount = getTurnAmount(level);

    // Loop utama game
    while(1){
        printBoard();

        // Cek kalo turn habis -> Game Over
        if(turnCount <= 0){
            clearScreen();
            printf("No more turns left! Game Over!\n\n");
            asciiGenerator();
            printf("\nHigh score: %d\n", totalScore);
            printf("Press any key to exit...\n");
            _getch();
            break;
        }

        // Baca input
        char c = _getch();
        // Jika neken '2' di dlm game -> keluar
        if(c == '2'){
            break;
        }
        turnCount--;

        moveArrows(c);
    }

    clearScreen();
    return 0;
}


