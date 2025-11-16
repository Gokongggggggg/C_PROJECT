#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define TOTAL_CARDS 52
#define MAX_QUEUE_SIZE 20

char *cardRanks[] = {
    "2", "3", "4", "5", "6", "7", "8", "9", "10",
    "Jack", "Queen", "King", "Ace"
};

char *cardSuits[] = {
    "Diamond", "Club", "Heart", "Spade"
};



typedef struct {
    char rank[6];
    char suit[8];
} Card;

typedef struct {
    Card cards[TOTAL_CARDS];
    int top;
} Deck;

typedef struct {
    Card queueCards[MAX_QUEUE_SIZE];
    int front, rear;
} CardQueue;

int playerChips = 1000;
int enemyChips = 1000;
int bettingPool = 0;
int round = 1;


Card playerHand[7];
Card enemyHand[7];
Card communityCards[5];
int playerChoice;

Deck pokerDeck;
CardQueue cardQueue;

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// fungsi buat inisialisasi kartu dulu (52 cards ) sebelum dikocok
void initializeDeck() {
    int index = 0;
    for (int suit = 0; suit < 4; suit++) {
        for (int rank = 0; rank < 13; rank++) {
            strcpy(pokerDeck.cards[index].rank, cardRanks[rank]);
            strcpy(pokerDeck.cards[index].suit, cardSuits[suit]);
            index++;
        }
    }
    pokerDeck.top = TOTAL_CARDS - 1;
}

// dikocok biar ngacak tiap dimainin
void shuffleDeck() {
    srand(time(NULL));
    for (int i = 0; i < TOTAL_CARDS; i++) {
        int randomIndex = rand() % TOTAL_CARDS;
        Card tempCard = pokerDeck.cards[i];
        pokerDeck.cards[i] = pokerDeck.cards[randomIndex];
        pokerDeck.cards[randomIndex] = tempCard;
    }
}

Card drawCard() {
    return pokerDeck.cards[pokerDeck.top--];
}

void initializeQueue() {
    cardQueue.front = 0;
    cardQueue.rear = -1;
}


void enqueueCard(Card newCard) {
    cardQueue.queueCards[++cardQueue.rear] = newCard;
}

Card dequeueCard() {
    return cardQueue.queueCards[cardQueue.front++];
}

int getRankValue(char rank[]) {
    if (strcmp(rank, "Ace") == 0) return 14;
    if (strcmp(rank, "King") == 0) return 13;
    if (strcmp(rank, "Queen") == 0) return 12;
    if (strcmp(rank, "Jack") == 0) return 11;
    return atoi(rank);
}


int evaluateHand(Card hand[], int size) {
    int rankCounter[15] = {0};

    for (int i = 0; i < size; i++) {
        rankCounter[getRankValue(hand[i].rank)]++;
    }

    int pairs = 0, threeOfKind = 0, fourOfKind = 0;
    int pairRank[2] = {0}, pairIndex = 0, threeRank = 0, fourRank = 0;

    for (int i = 14; i >= 2; i--) {
        if (rankCounter[i] == 4) {
            fourOfKind = 1;
            fourRank = i;
        } else if (rankCounter[i] == 3) {
            threeOfKind = 1;
            threeRank = i;
        } else if (rankCounter[i] == 2 && pairs < 2) {
            pairRank[pairIndex++] = i;
            pairs++;
        }
    }

    if (fourOfKind) {
        printf("Four of a Kind (%d)\n", fourRank);
        return 6;
    }
    if (threeOfKind && pairs >= 1) {
        printf("Full House (%d & %d)\n", threeRank, pairRank[0]);
        return 5;
    }
    if (threeOfKind){
        printf("Three of a Kind (%d)\n", threeRank);
        return 4;  
    } 
    if (pairs >= 2) {
        printf("Double Pair (%d & %d)\n", pairRank[0], pairRank[1]);
        return 3;  
    }
    if (pairs == 1) {
        printf("Pair (%d)\n", pairRank[0]);
        return 2;  
    }else{
  		  int highCard = 0;
    for(int i = 14; i >= 2; i--){
        if(rankCounter[i]){
            highCard = i;
            break;
        }
    }
    printf("High Card (%d)\n", highCard);
    return 1;  	
	}
  
}


void determineWinner(Card player[], Card enemy[]) {
    int playerRank = evaluateHand(player, 7);
    int enemyRank = evaluateHand(enemy, 7);

    printf("\n--- GAME RESULT ---\n");
    if(playerRank > enemyRank) {
        printf("You Win! I think you're on a lucky streak, why stop now?\n");
        playerChips += bettingPool;
    }
    else if(playerRank < enemyRank) {
        printf("You Lose! Oof... You can’t stop now, right? One more round!\n");
        enemyChips += bettingPool;
    }
    else {
        printf("It's a Tie! You're right on the edge One more and it's yours!\n");
        playerChips += bettingPool / 2;
        enemyChips += bettingPool / 2;
    }

    printf("Your chips: %d | Enemy chips: %d\n", playerChips, enemyChips);
}


void showGameStatus() {
    printf("\nRound: %d\n", round);
    printf("Player Chips: %d | Enemy Chips: %d | Betting Pool: %d\n", playerChips, enemyChips, bettingPool);
}

// enemy selalu bet 200
void enemyBet() {
    enemyChips -= 200;
    bettingPool += 200;
    printf("Enemy bets 200 chips.\n");
}
// kalau player tergantung inputnya
void playerRaise(int amount) {
    playerChips -= amount;
    bettingPool += amount;
}

int getMainMenuChoice() {
    int choice;
    do {
    	clearScreen();
        printf("\n=== Texas GoldeN Poker ===\n");
        printf("1. New Game\n2. Continue\n3. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);
    } while(choice < 1 || choice > 3);
    return choice;
}


int getPlayerChoiceInGame() {
    int choice;
    do {
        printf("\nYour move:\n");
        printf("[1] Raise\n");
        printf("[2] Skip Turn\n");
        printf("[3] Peek Enemy Cards\n");
        printf("[4] End Game\n");
        printf("[5] Exit to Main Menu\n");
        printf("Choice: ");
        scanf("%d", &choice);
    } while(choice < 1 || choice > 5);
    clearScreen();
    return choice;
}


int getRaiseAmount(int playerChips) {
    char input[10];
    int amount;
    while (1) {
        printf("Enter bet amount (type 'ALL IN' to bet everything): ");
        scanf("%s", input);
        if (strcmp(input, "ALL") == 0) {
            scanf("%s", input); 
            return playerChips;
        }
        amount = atoi(input);
        if (amount > 0 && amount <= playerChips)
            return amount;
        printf("Invalid amount, try again.\n");
    }
}
void printLine() {
    printf("=================================\n");
}

void displayCard(Card card) {
    printf("| %-5s of %-7s |\n", card.rank, card.suit);
}

void displayPlayerInfo() {
    printLine();
    printf(" YOUR CARDS:\n");
    for(int i = 0; i < 2; i++) displayCard(playerHand[i]);
    printf("\n YOUR CHIPS: %d\n", playerChips);
    printLine();
}

void displayEnemyInfo(int showCards) {
    printLine();
    printf("ENEMY CARDS:\n");
    if (showCards) {
        for(int i = 0; i < 2; i++) displayCard(enemyHand[i]);
    } else {
        printf("| ????? of ?????   |\n");
        printf("| ????? of ?????   |\n");
    }
    printf("\n ENEMY CHIPS: %d\n", enemyChips);
    printLine();
}

void displayCommunityCards(int round) {
    printLine();
    printf(" COMMUNITY CARDS:\n");
    for (int i = 0; i < round; i++)
        displayCard(communityCards[i]);
    for (int i = round; i < 5; i++)
        printf("| ????? of ?????   |\n");
    printLine();
}

void displayGameInfo(int round, int showEnemyCards) {
    printf("\n===== ROUND %d =====\n", round);
    displayPlayerInfo();
    displayCommunityCards(round);
    displayEnemyInfo(showEnemyCards);
    printf("\n Betting Pool: %d\n", bettingPool);
    printLine();
}


// save & load biar kalo player mau lanjut ntar bisa
void saveGameData(int chips) {
    FILE *file = fopen("savedata.txt", "w");
    fprintf(file, "%d", chips);
    fclose(file);
}

int loadGameData() {
    int chips;
    FILE *file = fopen("savedata.txt", "r");
    if(file == NULL) return -1;
    fscanf(file, "%d", &chips);
    fclose(file);
    return chips;
}


void printCard(Card card) {
    printf("%s of %s\n", card.rank, card.suit);
}

int main() {
    while(1) {
        int menuChoice = getMainMenuChoice();
        if(menuChoice == 3) {
            printf("Thanks for playing!\n");
            break;
        } else if(menuChoice == 1 || menuChoice == 2) {
            if(menuChoice == 2) {
                int loadedChips = loadGameData();
                if(loadedChips == -1) {
                    printf("No previous data found.\n");
                    continue;
                } else {
                    playerChips = loadedChips;
                    printf("Data loaded successfully. Your chips: %d\n", playerChips);
                }
            } else {
                playerChips = 1000;
            }
            
            enemyChips = 1000;
            bettingPool = 0;
            round = 1;
            initializeDeck();
            shuffleDeck();
            initializeQueue();
            for (int i = 0; i < 9; i++) enqueueCard(drawCard());

            for (int i = 0; i < 2; i++) playerHand[i] = dequeueCard();
            for (int i = 0; i < 2; i++) enemyHand[i] = dequeueCard();
            for (int i = 0; i < 5; i++) communityCards[i] = dequeueCard();

            while(round <= 5 && playerChips > 0) {
                displayGameInfo(round, 0);
                int playerChoice = getPlayerChoiceInGame();

                if(playerChoice == 1) {
                    int betAmount = getRaiseAmount(playerChips);
                    playerRaise(betAmount);
                    printf("You raised %d chips.\n", betAmount);
                } else if(playerChoice == 2) {
                    printf("You skipped your turn.\n");
                } else if(playerChoice == 3) {
                    printf("\n Enemy Cards:\n");
                    for(int i = 0; i < 2; i++) {
                        displayCard(enemyHand[i]);
                    }
                    sleep(1);
                    clearScreen();
                    continue;
                } else if(playerChoice == 4) {
                    printf("\nYou chose to end the game early.\n");
                    break;
                } else if(playerChoice == 5) {
                    printf("Exiting to main menu...\n");
                    break;
                }

                enemyBet();
                round++;
            }

            displayGameInfo(5, 1);
            printf("\nYour Best Combo:\n");
            evaluateHand(playerHand, 7);

            printf("\nEnemy Best Combo:\n");
            evaluateHand(enemyHand, 7);

			determineWinner(playerHand, enemyHand);
			
            saveGameData(playerChips);
            printf("\n Game saved automatically.\n");
            
            sleep(2);
            clearScreen();
        }
    }
    return 0;
}
