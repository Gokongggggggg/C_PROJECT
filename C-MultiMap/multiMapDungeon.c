#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <conio.h>
#include <windows.h>

int piercing_shot = 0;
int omni_shoot = 0;

void clearScreen() {
#ifdef _WIN32
    system("cls"); // klo wind
#else
    system("clear"); // klo linux
#endif
}

typedef struct MapNode {
    char map_data[100][100];
    struct MapNode *next;
    struct MapNode *prev;
} MapNode;

typedef struct Chest {
	int row;
    int priority;
    
    int col;
    struct Chest *next;
} Chest;
//push blekanag
void push_back(MapNode** head, char map[100][100]) {
    MapNode* newNode = (MapNode*)malloc(sizeof(MapNode));
    for (int i = 0; i < 100; i++) {
        strcpy(newNode->map_data[i], map[i]);
    }
    newNode->next = NULL;
    newNode->prev = NULL;
    if (*head == NULL) {
        *head = newNode;
    } else {
        MapNode* tail = *head;
        while (tail->next) {
            tail = tail->next;
        }
        tail->next = newNode;
        newNode->prev = tail;
    }
}

// push priority
void enqueue_chest(Chest** head, int priority, int row, int col) {
    Chest* newChest = (Chest*)malloc(sizeof(Chest));
    
    newChest->priority = priority;
    newChest->row = row;
    newChest->col = col;
    newChest->next = NULL;
    
    if (*head == NULL || priority > (*head)->priority) {
        newChest->next = *head;
        *head = newChest;
    } else {
    	
        Chest* current = *head;
        
        while (current->next && current->next->priority >= priority) {
            current = current->next;
        }
        newChest->next = current->next;
        current->next = newChest;
    }
}
// fungsi buat nanti baca file map
void read_map_file(const char* filename, char map[100][100]) {
    FILE* f = fopen(filename, "r");
    if (!f) {
        printf("Gagal buka file %s\n", filename);
        return;
    }
    char line[102];
    int row = 0;
    while (fgets(line, sizeof(line), f)) {
        int len = strlen(line);
        if (line[len - 1] == '\n') {
            line[len - 1] = '\0';
        }
        strcpy(map[row++], line);
    }
    
    fclose(f);
}


void display_map(char map[100][100]) {
    clearScreen();

    for (int i = 0; i < 100; i++) {
        if (map[i][0] == '\0') break;  // klo baris kosong, berhenti
        printf("%s\n", map[i]); 
    }
}


// fungsi buat ngacak posisi pemain di possisi yang kosong ' '
void randomize_player_position(char map[100][100], int *player_row, int *player_col) {
    int rowCount = 0;
    for (int i = 0; i < 100; i++) {
        if (map[i][0] == '\0') break;
        rowCount++;
    }
    while (1) {
        int row = rand() % rowCount;
        int col = rand() % strlen(map[row]); // di mod sama jumlah panjang barisnya 
        if (map[row][col] == ' ') {
            map[row][col] = 'O'; //tempatin pemain di lokasi tsb
            *player_row = row;
            *player_col = col;
            break;
        }
    }
}


void randomize_object_position(char map[100][100], char object, int jumlah) {
    int rowCount = 0;
    for (int i = 0; i < 100; i++) {
        if (map[i][0] == '\0') break;
        rowCount++;
    }
    while (jumlah > 0) {
        int row = rand() % rowCount;
        int col = rand() % strlen(map[row]); // di mod sama jumlah panjang barisnya 
        if (map[row][col] == ' ') {
            map[row][col] = object;
            jumlah--;
        }
    }
}

void randomize_chests_with_priority(char map[100][100], Chest** chestQueue, int jumlah) {
    int rowCount = 0;
    for (int i = 0; i < 100; i++) {
        if (map[i][0] == '\0') break;
        rowCount++;
    }
    while (jumlah > 0) {
        int row = rand() % rowCount;
        int col = rand() % strlen(map[row]); // di mod sama jumlah panjang barisnya 
        if (map[row][col] == ' ') {
            map[row][col] = 'n';
            int priority = rand() % 100 + 1;
            enqueue_chest(chestQueue, priority, row, col);
            jumlah--;
        }
    }
}

void change_map(MapNode** head, MapNode** currentMapNode, int* current_map, int* player_row, int* player_col, int direction) {
	
    if (direction == 1) {
    	// kalo directionnya == 1, player pindah ke map berikutnya
        if ((*currentMapNode)->next) { // ini sama dengan *currenMapNode -> next != NULL
            *currentMapNode = (*currentMapNode)->next; 
            (*current_map)++; // update idx
            *player_col = 1;
        } else {
        	// kalo masuk ke sini berarti ga ada lagi map berikutnnya
            return;
        }
    } else if (direction == -1) { // kalo direction itu = -1 , player pindah ke map sebelumnya ( prev )
    
        if ((*current_map) > 1) { // ini buat ngecek klo di abukan map pertama , soalnya klo dia map pertama ga bsa mundur
            MapNode* temp = *head;
            int targetIndex = (*current_map) - 1;
            for (int i = 1; i < targetIndex; i++) {
                if (temp->next) {
                    temp = temp->next;
                }
            }
            *currentMapNode = temp;
            (*current_map)--; // update idx
            *player_col = strlen((*currentMapNode)->map_data[0]) - 2;
            if (*player_col < 0) {
                *player_col = 0;
            }
        } else {
            return;
        }
    }
    // buat ngacak posisi player di dlm map
    *player_row = rand() % 100;
    
    while ((*currentMapNode)->map_data[*player_row][*player_col] != ' ') {
        *player_row = rand() % 100;
    }
    
    (*currentMapNode)->map_data[*player_row][*player_col] = 'O';
}

void move_player(char map[100][100], int *player_row, int *player_col, char move, char *player_facing,
                 Chest** chestQueue, MapNode** head, MapNode** currentMapNode, int* current_map) {
    
	// simpenn dlu posisi awal playerr             	
    int new_row = *player_row;
    int new_col = *player_col;
    
    if (move == 'w') { new_row--; *player_facing = '^'; }
    else if (move == 'a') { new_col--; *player_facing = '<'; }
    else if (move == 's') { new_row++; *player_facing = 'v'; }
    else if (move == 'd') { new_col++; *player_facing = '>'; }
    
    // kalo player gerak kenanan terus ngelewatin batas map , pindahh ke map next
    if (new_col >= (int)strlen(map[new_row])) { // harus di type cast ke int soalnya strlen dsni returnya size_t  
        map[*player_row][*player_col] = ' ';
        change_map(head, currentMapNode, current_map, player_row, player_col, 1);
        return;
        
    } else if (new_col < 0) { // kalao pemain gerak kekiri terus ngelewatin batas map , dia pindah ke map sblmnya
        map[*player_row][*player_col] = ' ';
        change_map(head, currentMapNode, current_map, player_row, player_col, -1);
        return;
    }
    
    if (map[new_row][new_col] == ' ') {
        map[*player_row][*player_col] = ' ';
        map[new_row][new_col] = *player_facing;
        *player_row = new_row;
        *player_col = new_col;
    } else if (map[new_row][new_col] == '!') { // kalo pemain ketemu sama tanda seru (!)
        int randPowerUp = rand() % 2; // di random antara piercing / omni
        if (randPowerUp == 0) {
            piercing_shot = 1;
            printf("You got Piercing Shot!\n");
            Sleep(1000);
        } else {
            omni_shoot = 1;
            printf("You got Omni Shoot!\n");
            Sleep(1000);
        }
        map[new_row][new_col] = ' '; // hapus tanda ! dari mapp karena tadi udaah diambill
        map[*player_row][*player_col] = ' ';
        map[new_row][new_col] = *player_facing;
        *player_row = new_row;
        *player_col = new_col;
    } else if (map[new_row][new_col] == 'n') { // kalo player ketemu chest ('n')
    	// *chestQueue dsini itu kayak headnya queue chest ,maksudnya chest dengan prioritas tertinggi selalu yg paling depan
    	// soalnya chest itu dimasukin berdasarkan prioritas 
        if (*chestQueue &&(*chestQueue)->row == new_row && (*chestQueue)->col ==new_col) {
        	
            printf("Chest with priority %d cleared!\n", (*chestQueue)->priority);
            Sleep(1000);
            
            *chestQueue = (*chestQueue)->next;
            map[new_row][new_col] = ' ';
            map[*player_row][*player_col] = ' ';
            
            map[new_row][new_col] = *player_facing;
            *player_row = new_row;
            *player_col = new_col;
        } else {
            printf("This chest is not the highest priority!\n");
            Sleep(1000);
            map[*player_row][*player_col] = *player_facing;
        }
    } else {
        map[*player_row][*player_col] = *player_facing;
    }
}

void shoot_bullet(char map[100][100], int player_row, int player_col, char player_facing) {
    int d_row = 0, d_col = 0;
    // buat nentuin arah pelurunya 
    if (player_facing == '^') d_row = -1;
    else if (player_facing == 'v') d_row = 1;
    else if (player_facing == '<') d_col = -1;
    else if (player_facing == '>') d_col = 1;
    
    
    int bullet_row = player_row + d_row;
    int bullet_col = player_col + d_col;
    
    // selama ada ruang kosong / ' ' pelurunya bisa kluar
    while (map[bullet_row][bullet_col] == ' ') {
        map[bullet_row][bullet_col] = '*';
        display_map(map);
        Sleep(10);
        map[bullet_row][bullet_col] = ' ';
        bullet_row += d_row;
        bullet_col += d_col;
    }
    
    // kalo pelurunya kena 'X' hapus dari mapp
    if (map[bullet_row][bullet_col] == 'X') {
        map[bullet_row][bullet_col] = ' ';
    }
}

void shoot_piercing(char map[100][100], int row, int col, int d_row, int d_col) {
	// posisi awal bulletnya
    int bullet_row = row + d_row;
    int bullet_col = col + d_col;
    
    // selama bullet_rownya && bullet_colnya ga keluar dari batas 
    while (bullet_row >= 0 && bullet_col >= 0 && map[bullet_row][bullet_col] != '\0') {
        if (map[bullet_row][bullet_col] == 'X') { 
            map[bullet_row][bullet_col] = ' '; // kalo kena musuh ('X') apus musunya
        }
        map[bullet_row][bullet_col] = '*';
         display_map(map);
        map[bullet_row][bullet_col] = ' ';
        bullet_row += d_row;
        bullet_col += d_col;
    }
}

void shoot_omni(char map[100][100], int row, int col) {
	// ke empat arah
    shoot_bullet(map, row, col, '^');
    shoot_bullet(map, row, col, 'v');
    shoot_bullet(map, row, col, '<');
    shoot_bullet(map, row, col, '>');
}

int is_player_dead(char map[100][100], int row, int col) {
    if (map[row-1][col] == 'X' || map[row+1][col] == 'X' ||
        map[row][col-1] == 'X' || map[row][col+1] == 'X') {
        return 1;
    }
    return 0;
}

int is_win(Chest* chestQueue) {
    return (chestQueue == NULL);
}

void showAbout() {
    printf("+------------------------------------------------+\n");
    printf("|               MaVenture Tutorial               |\n");
    printf("| O - Player                                     |\n");
    printf("| X - Enemy (Avoid contact!)                     |\n");
    printf("| n - Table                                      |\n");
    printf("| Weapons:                                       |\n");
    printf("| > ^ < v - Direction weapons                    |\n");
    printf("| Collectibles:                                  |\n");
    printf("| + - Items to place on tables                   |\n");
    printf("| @ - Portal (Appears after all tables done)     |\n");
    printf("| || or # - Wall                                 |\n");
    printf("+------------------------------------------------+\n");
    printf("|                   Controls                     |\n");
    printf("+------------------------------------------------+\n");
    printf("| WASD  - Move                                   |\n");
    printf("| SPACE - Use weapon                             |\n");
    printf("| Q     - Quit game                              |\n");
    printf("+------------------------------------------------+\n");
    system("pause");
}

int main() {
    int choice;

    while (1) {  
        printf("\n MAVENTURE\n");
        printf("1. Play Game\n");
        printf("2. About\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        while (getchar() != '\n'); 
        
        if (choice < 1 || choice > 3) {
            printf("Invalid choice! Please enter 1, 2, or 3.\n");
            continue;  
        }

        switch (choice) {
            case 1: {
                srand(time(NULL));
                char filenames[3][20] = {"map_1.txt", "map_2.txt", "map_3.txt"};
                MapNode* map_list_head = NULL;
                Chest* chestQueue = NULL;
                
                for (int i = 0; i < 3; i++) {
                    char tempMap[100][100] = {{0}};
                    read_map_file(filenames[i], tempMap); 
                    randomize_object_position(tempMap, 'X', 3); // tempatin musuh 'x' secara acak
                    randomize_chests_with_priority(tempMap, &chestQueue, 1); // tempatin chestnya acak juga
                    randomize_object_position(tempMap, '!', 1); // tempatin ! scra acak
                    push_back(&map_list_head, tempMap); // msukin ke Linkedlist
                }
                
                MapNode* currentMapNode = map_list_head;
                int current_map = 1;
                int player_row, player_col;
                char input, player_facing = 'O';
                
                randomize_player_position(currentMapNode->map_data, &player_row, &player_col);
                display_map(currentMapNode->map_data);
                
                while (1) {
                    input = getch();
                    if (input == 'q') {
                        break;
                    } else if (input == ' ') {
                        if (piercing_shot) {
                            int d_row = 0, d_col = 0;
                            
                            if (player_facing == '^') d_row = -1;
                            else if (player_facing == 'v') d_row = 1;
                            else if (player_facing == '<') d_col = -1;
                            else if (player_facing == '>') d_col = 1;
                            
                            shoot_piercing(currentMapNode->map_data, player_row, player_col, d_row, d_col);
                            piercing_shot = 0; // habis dipakai di 0 in karena cuma bisa dipakai sekali
                        } else if (omni_shoot) {
                            shoot_omni(currentMapNode->map_data, player_row, player_col);
                            omni_shoot = 0; // habis dipakai di balikin ke 0 lagi karena cuma bisa dipakai sekali
                        } else {
                            shoot_bullet(currentMapNode->map_data, player_row, player_col, player_facing);
                        }
                    } else {
                        move_player(currentMapNode->map_data, &player_row, &player_col, input, &player_facing,
                                    &chestQueue, &map_list_head, &currentMapNode, &current_map);
                    }
                    if (is_player_dead(currentMapNode->map_data, player_row, player_col)) {
                        display_map(currentMapNode->map_data);
                        printf("\nKamu mati, Game Over!\n");
                        break;
                    }
                    if (is_win(chestQueue) && current_map == 3) {
                        display_map(currentMapNode->map_data);
                        printf("\nSelamat, Kamu menang!\n");
                        break;
                    }
                    display_map(currentMapNode->map_data);
                }
                break;
            }
            
            case 2:
                showAbout();
                break;

            case 3:
                printf("Exiting program...\n");
                return 0;  // kelliarr dri  program
        }
    }
}
