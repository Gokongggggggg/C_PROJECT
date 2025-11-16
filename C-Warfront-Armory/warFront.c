#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <time.h>
#define ROWS 20
#define COLS 40
#define CYAN "\033[1;36m"
#define RED "\033[1;31m"
#define GREEN "\033[1;32m"
#define YELLOW "\033[1;33m"
#define ORANGE "\033[38;5;214m"
#define RESET "\033[0m"
#define MAX_WEAPONS 100
#define ADMIN_PASSWORD "Admin!1234"

typedef struct {
    char id[10];
    char name[50];
    char type[20];
    int price;
    int quantity;
    char threatLevel[20];
} Weapon;

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

int readArmoryData(Weapon weapons[]){
    FILE *fp = fopen("armory.txt", "r");
    if (!fp) {
        printf("error file ga bisa dibuka\n");
        return 0;
    }
    int count = 0;
    char line[200];
    while (fgets(line, sizeof(line),fp)) {
      char *pos;
        if ((pos = strchr(line,'\n')) != NULL) *pos = '\0';
        char *token = strtok(line, "#");
        if (!token) continue;
       strcpy(weapons[count].id, token);
         token = strtok(NULL, "#");
        if (!token) continue;
        strcpy(weapons[count].name, token);
        token = strtok(NULL, "#");
        if (!token) continue;
        strcpy(weapons[count].type, token);
         token = strtok(NULL, "#");
        if (!token) continue;
        weapons[count].price = atoi(token);
         token = strtok(NULL, "#");
       if (!token) continue;
        weapons[count].quantity = atoi(token);
        token = strtok(NULL, "#");
        if (!token) continue;
         strcpy(weapons[count].threatLevel, token);
        count++;
    }

    fclose(fp);
    return count;
}

int saveArmoryData(Weapon weapons[], int total) {
    FILE *fp = fopen("armory.txt", "w");
    if (!fp) {
        printf("error file ga bisa dibuka\n");
        return 0;
    }
    for (int i = 0; i < total; i++) {
        fprintf(fp, "%s#%s#%s#%d#%d#%s\n",
                weapons[i].id,
                weapons[i].name,
                weapons[i].type,
                weapons[i].price,
                weapons[i].quantity,
                weapons[i].threatLevel);
    }
    fclose(fp);
    return 1;
}
void loadMap(char map[ROWS][COLS + 1]){
    FILE *file = fopen("battlefield.txt", "r");
    if (file == NULL) {
        perror("Error filenya\n"); // perror(print error ) buat print errornya
        getch();
        return;
    }
    char  buffer[COLS + 2];
   int row = 0;
    while(fgets(buffer, sizeof(buffer), file) != NULL && row < ROWS) {
        int len = strlen(buffer);
        if (buffer[len - 1] == '\n')  buffer[len - 1] = '\0';
         strncpy(map[row], buffer, COLS);
        map[row][COLS] = '\0';
         row++;
    }
    fclose(file);
}

void showWeapons(Weapon weapons[], int total, int page, int mode) {
    const int perPage = 10;
    int start = page * perPage;
    int end = start + perPage;
    if (end > total) end = total;
    printf("ALL WEAPON\n");
    printf("Current Page: %d/%d\n", page + 1, (total + perPage - 1) / perPage);
    for (int i = 0; i < 84; i++) printf("-");
    printf("\n");
    printf("| %-5s | %-24s | %-8s | %-8s | %-8s | %-12s |\n",
           "ID", "Weapon Name", "Type", "Price", "Quantity", "Threat Level");
    for (int i = 0; i < 84; i++) printf("-");
    printf("\n");
    for (int i = start; i < end; i++) {
        printf("| %-5.5s | %-24.24s | %-8.8s | %8d | %8d | %-12.12s |\n",
               weapons[i].id,
               weapons[i].name,
               weapons[i].type,
               weapons[i].price,
               weapons[i].quantity,
               weapons[i].threatLevel);
    }
    for (int i = 0; i < 84; i++) printf("-");
    printf("\n");
    if (mode == 0) {
        printf("[N] Next Page | [P] Previous Page | [I] Insert | [U] Update | [D] Delete | [E] Exit\n");
    }
}

void insertWeapon(Weapon weapons[], int *total) {
    if (*total >= 100) {
        printf("Armory is full. Cannot insert new weapon.\n");
        getch();
        return;
    }
    Weapon newWeapon;
    clearScreen();
    printf("New Weapon Insertion\n");
    printf("====================\n");
    while (1) {
        printf("Weapon Name [ >= 2 words && 5 - 30 characters ]: ");
        scanf(" %[^\n]", newWeapon.name);
        int length = strlen(newWeapon.name);
        if (length < 5 || length > 30) {
            printf(RED "Must be between 5 - 30 characters!\n" RESET);
            continue;
        }
        int wordCount = 0;
        char tempName[50];
        strcpy(tempName, newWeapon.name);
        char *token = strtok(tempName, " ");
        while (token != NULL) {
            if (strlen(token) > 0) wordCount++;
            token = strtok(NULL, " ");
        }
        if (wordCount < 2) {
            printf(RED "Must be at least 2 words.\n" RESET);
            continue;
        }
        break;
    }
    while (1) {
        printf("Weapon Type [ Melee | Range | Explosive ]: ");
        scanf("%s", newWeapon.type);
        if (strcmp(newWeapon.type, "Melee") == 0 ||
            strcmp(newWeapon.type, "Range") == 0 ||
            strcmp(newWeapon.type, "Explosive") == 0) {
            break;
        } else {
            printf("Must be Melee, Range, or Explosive!\n");
        }
    }
    while (1) {
        printf("Weapon Price [100 - 50000]: ");
        scanf("%d", &newWeapon.price);
        if (newWeapon.price >= 100 && newWeapon.price <= 50000) {
            break;
        } else {
            printf("Must be between 100 - 50000!\n");
        }
    }
    while (1) {
        printf("Weapon Quantity [1 - 50]: ");
        scanf("%d", &newWeapon.quantity);
        if (newWeapon.quantity >= 1 && newWeapon.quantity <= 50) {
            break;
        } else {
            printf("Must be between 1 - 50!\n");
        }
    }
    while (1) {
        printf("Weapon Threat Level [ Individual | Group | City ]: ");
        scanf("%s", newWeapon.threatLevel);
        if (strcmp(newWeapon.threatLevel, "Individual") == 0 ||
            strcmp(newWeapon.threatLevel, "Group") == 0 ||
            strcmp(newWeapon.threatLevel, "City") == 0) {
            break;
        } else {
            printf("Must be 'Individual', 'Group', or 'City'!\n");
        }
    }
    while (1) {
        printf("Weapon ID: ");
        scanf("%s", newWeapon.id);
        if (strlen(newWeapon.id) == 0) {
            printf("ID cannot be empty.\n");
        } else {
            break;
        }
    }
    weapons[*total] = newWeapon;
    (*total)++;
    if (saveArmoryData(weapons, *total)) {
        printf(GREEN "Weapon inserted successfully.\n" RESET);
    } else {
        printf(RED "Failed to save data.\n" RESET);
    }
    printf("Press any key to continue...\n");
    getch();
}

void deleteWeapon(Weapon weapons[], int *total) {
    if (*total == 0) {
        printf(RED "No weapons available to delete.\n" RESET);
        getch();
        return;
    }
    int currentPage = 0;
    int totalPages = (*total + 9) / 10;
    while (1) {
        clearScreen();
        printf(YELLOW "DELETE WEAPON\n" RESET);
        printf("\n");
        showWeapons(weapons, *total, currentPage, 1);
        printf("[N] Next Page | [P] Previous Page | [E] Exit\n");
        printf("Enter weapon ID to delete (or type 'E' to exit): ");
        char idToDelete[10];
        scanf("%s", idToDelete);
        if (strcmp(idToDelete, "E") == 0 || strcmp(idToDelete, "e") == 0) break;
        int found = -1;
        for (int i = 0; i < *total; i++) {
            if (strcmp(weapons[i].id, idToDelete) == 0) {
                found = i;
                break;
            }
        }
        if (found == -1) {
            printf(RED "Weapon with ID %s not found. Try again.\n" RESET, idToDelete);
            getch();
            continue;
        }
        for (int i = found; i < *total - 1; i++) {
            weapons[i] = weapons[i + 1];
        }
        (*total)--;
        saveArmoryData(weapons, *total);
        printf(GREEN "Weapon deleted successfully.\n" RESET);
        getch();
    }
}

void updateWeapon(Weapon weapons[], int total) {
    if(total == 0) {
        printf(RED "No weapons available to update.\n" RESET);
        getch();
        return;
    }
    int currentPage= 0;
    int totalPages= (total + 9) / 10;
    while (1){
        clearScreen();
        printf(YELLOW "UPDATE WEAPON\n" RESET);
        printf("\n");
        showWeapons(weapons, total, currentPage, 1);
        printf("[N] Next Page | [P] Previous Page | [E] Exit\n");
        printf("Enter weapon ID to update (or type 'E' to exit): ");
        char idToUpdate[10];
        scanf("%s", idToUpdate);
        if (strcmp(idToUpdate, "E") == 0 || strcmp(idToUpdate, "e") == 0) break;
        int found = -1;
        for (int i = 0; i < total; i++) {
            if (strcmp(weapons[i].id, idToUpdate) == 0) {
                found = i;
                break;
            }
        }
        if(found == -1) {
            printf(RED "Weapon with ID %s not found. Try again.\n" RESET, idToUpdate);
            getch();
            continue;
        }
        printf(GREEN "\nCurrent Data:\n" RESET);
        printf("Weapon Name: %s\n", weapons[found].name);
        printf("Weapon Type: %s\n", weapons[found].type);
        printf("Weapon Price: %d\n", weapons[found].price);
        printf("Weapon Quantity: %d\n", weapons[found].quantity);
        printf("Weapon Threat Level: %s\n", weapons[found].threatLevel);
        int newQuantity;
        while (1){
            printf("\nEnter new quantity [1 - 50]: ");
            scanf("%d", &newQuantity);
            if (newQuantity >= 1 && newQuantity <= 50) break;
            else printf(RED "Quantity must be between 1 - 50.\n" RESET);
        }
        weapons[found].quantity= newQuantity;
        saveArmoryData(weapons, total);
        printf(GREEN "Weapon updated successfully.\n" RESET);
        getch();
    }
}

Weapon getRandomWeapon() {
    Weapon weapons[MAX_WEAPONS];
    int total = readArmoryData(weapons);
    if (total == 0) {
        Weapon emptyWeapon = {"", "No Weapon", "", 0, 0, ""};
        return emptyWeapon;
    }
    srand(time(NULL));
    int randomIndex = rand() % total;
    return weapons[randomIndex];
}

void displayMap(char map[ROWS][COLS + 1]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (map[i][j] == 'V')
                printf(GREEN "%c" RESET, map[i][j]);
            else if (map[i][j] == 'O')
                printf(RED "%c" RESET, map[i][j]);
            else if (map[i][j] == 'C')
                printf(ORANGE "%c" RESET, map[i][j]);
            else if (map[i][j] == 'P')
                printf(CYAN "%c" RESET, map[i][j]);
            else
                printf("%c", map[i][j]);
        }
        printf("\n");
    }
    fflush(stdout);
}

int main() {
    char choice;
    char map[ROWS][COLS + 1];
    
    //ascii arttt
    char ascii_art[5][100] = {
        "  __    __ __    __            __                 ",
        " / / /\\ \\ / / /\\ \\ \\__ _ _ __ / _| __ _ _ __ ___  ",
        " \\ \\/  \\/ \\ \\/  \\/ / _` | '__| |_ / _` | '__/ _ \\",
        "  \\  /\\  / \\  /\\  | (_| | |  |  _| (_| | | |  __/ ",
        "   \\/  \\/   \\/  \\/ \\__,_|_|  |_|  \\__,_|_|  \\___| "
    };
    while (1) {
        clearScreen();
        printf(CYAN);
        for (int i = 0; i < 5; i++) printf("%s\n", ascii_art[i]);
        printf(RESET);
        printf("\n");
        printf("[1] Enter Battlefield\n");
        printf("[2] Tales on Warfront\n");
        printf("[3] Weapons Armory\n");
        printf("[0] Exit\n");
        choice = getch();
        switch (choice) {
            case '0': {
                printf("\nKeluarrrrrr.\n");
                return 0;
            }
            case '1': {
    clearScreen();
    loadMap(map);
    char originalMap[ROWS][COLS + 1];
    for (int i = 0; i < ROWS; i++)
        strcpy(originalMap[i], map[i]);
    srand(time(NULL));
    int chestCount = 5;
    int placed = 0;
    while (placed < chestCount) {
        int randY = rand() % ROWS;
        int randX = rand() % COLS;
        if (originalMap[randY][randX] == ' ' && (randY != 1 || randX != 1)) {
            map[randY][randX] = 'C';
            placed++;
        }
    }
    int collected = 0;
    int px = 1, py = 1;
    if (originalMap[py][px] != 'V')
        map[py][px] = 'P';

    
    Weapon inventory[100];
    int inventoryCount = 0;

    displayMap(map);
    printf("\nUse W/A/S/D to move, Q to view inventory.\n");
    while (1) {
        char input = getch();
       // kalo semisal q buka inventoryy
        if (input == 'q' || input == 'Q') {
            while (1) {
                clearScreen();
                printf("=== Inventory ===\n");
                if (inventoryCount == 0) {
                    printf("Inventory is empty.\n");
                } else {
                    for (int i = 0; i < inventoryCount; i++) {
                        printf("%d. %s (Type: %s, Price: %d, Threat Level: %s)\n", 
                               i + 1, inventory[i].name, inventory[i].type, 
                               inventory[i].price, inventory[i].threatLevel);
                    }
                }
                printf("\nPress E to exit inventory view...\n");
                char invInput = getch();
                if (invInput == 'e' || invInput == 'E')
                    break;
            }
            clearScreen();
            displayMap(map);
            printf("\nUse W/A/S/D to move, Q to view inventory.\n");
            continue;
        }
     
        if (originalMap[py][px] != 'V')
            map[py][px] = originalMap[py][px];
        int new_px = px, new_py = py;
        if (input == 'w' || input == 'W') new_py = py - 1;
        else if (input == 's' || input == 'S') new_py = py + 1;
        else if (input == 'a' || input == 'A') new_px = px - 1;
        else if (input == 'd' || input == 'D') new_px = px + 1;
        else continue;  

        if (new_px < 0 || new_px >= COLS || new_py < 0 || new_py >= ROWS) {
            new_px = px;
            new_py = py;
        }
        if (originalMap[new_py][new_px] == '#') {
            new_px = px;
            new_py = py;
        }
        if (map[new_py][new_px] == 'O') {
            px = new_px;
            py = new_py;
            clearScreen();
            displayMap(map);
            printf(RED "\nMission Incompleted!\n" RESET);
            break;
        }
        if (map[new_py][new_px] == 'C') {
            clearScreen();
            Weapon newWeapon = getRandomWeapon();
            printf("\nYou found a chest!\n");
            printf("Weapon Obtained: " RED "%s\n" RESET, newWeapon.name);
            printf("Type: " YELLOW "%s\n" RESET, newWeapon.type);
            printf("Price: " GREEN "%d\n" RESET, newWeapon.price);
            printf("Threat Level: " CYAN "%s\n" RESET, newWeapon.threatLevel);
            // Tambahkan weapon ke inventory
            inventory[inventoryCount++] = newWeapon;
            originalMap[new_py][new_px] = ' ';
            collected++;
            if (collected == chestCount) {
                printf(GREEN"\nMission Completed! All chests collected.\n" RESET);
                printf("Press any key to return to menu...\n");
                getch();
                break;
            }
            printf("\nPress any key to continue...\n");
            getch();
        }
        px = new_px;
        py = new_py;
        if (originalMap[py][px] != 'V')
            map[py][px] = 'P';
        clearScreen();
        displayMap(map);
        if (originalMap[py][px] == 'V')
            printf("\nYou are invisible. Use W/A/S/D to move, Q to view inventory.\n");
        else
            printf("\nUse W/A/S/D to move, Q to view inventory.\n");
    }
    printf("Press any key to return to menu...\n");
    getch();
    break;
}

            case '2': {
                clearScreen();
                printf("\n");
                printf("The battlefield stretched out under a gray sky, scarred by years of conflict.\n");
                printf("Soldiers, armed with everything from " CYAN "ancient swords" RESET " to " CYAN "enchanted rifles" RESET ", prepared for the coming assault.\n");
                printf("\n");
                printf("Deep in the fortress's underbelly, the " CYAN "Armory" RESET " stood-silent, yet teeming with deadly potential.\n");
                printf("Rows upon rows of weapons: " CYAN "melee blades" RESET " glinting in the torchlight, " CYAN "explosive charges" RESET " ready for chaos,\n");
                printf("and rifles, each engraved with a history of bloodshed.\n");
                printf("But it wasn't just technology that filled the shelves-" CYAN "magic" RESET ", too, had found its place among steel.\n");
                printf("\n");
                printf("" CYAN "Mages" RESET " whispered incantations, preparing their arcane spells to alter the very fabric of reality.\n");
                printf("The " CYAN "biological weapons" RESET ", designed to decimate entire battalions, sat in their vials, ready to unleash terror.\n");
                printf("\n");
                printf("Beyond the gates, the sound of " CYAN "marching boots" RESET " filled the air.\n");
                printf("The war was at a turning point—both sides armed with the deadliest combination of " CYAN "science" RESET " and " CYAN "sorcery" RESET ".\n");
                printf("\n");
                printf("Tonight, the " CYAN "Armory" RESET " would decide who would wield these weapons of destruction.\n");
                printf("And in the heart of the battlefield, the true power would reveal itself—between " CYAN "bullets" RESET " and " CYAN "spells" RESET ",\n");
                printf("" CYAN "explosions" RESET " and " CYAN "blades" RESET ".\n");
                printf("\n");
                printf("\nPress any key to return to menu...\n");
                getch();
                break;
                break;
            }
          case '3': {
    clearScreen();
    printf("Enter Admin Password: ");
    char password[50];
    int i = 0;
    char ch;
    while ((ch = getch()) != '\r' && ch != '\n') {
        if (ch == '\b' && i > 0) {
            i--;
            printf("\b \b");
        } else if(ch != '\b'){
            password[i++] = ch;
            printf("*");
        }
    }
    password[i] = '\0';
    if (strcmp(password, ADMIN_PASSWORD) != 0) {
        printf("\nIncorrect password. Press any key to return to menu...\n");
        getch();
        break;
    }
    
   //armoryyyy
    while (1) {
        clearScreen();
        printf("=== Armory Page ===\n");
        printf("0. Exit Armory\n");
        printf("1. Filtering System\n");
        printf("Enter your choice: ");
        char armoryChoice = getch();
        printf("%c\n", armoryChoice);
        if (armoryChoice == '0') {
            break;  
        } else if (armoryChoice == '1') {
      
            clearScreen();
            printf("Display Options:\n");
            printf("1. Display All Weapons\n");
            printf("2. Display Only Melee Weapons\n");
            printf("3. Display Only Range Weapons\n");
            printf("4. Display Only Explosive Weapons\n");
            printf("Enter your choice: ");
            char filterChoice = getch();
            printf("%c\n", filterChoice);
            
        Weapon weapons[100];
            int total = readArmoryData(weapons);
            Weapon filtered[100];
            int filteredTotal = 0;
            if (filterChoice == '1') {
                for (int i = 0; i < total; i++)
                    filtered[filteredTotal++] =weapons[i];
            } else if (filterChoice == '2') {
                for (int i = 0; i < total; i++) {
                    if (strcmp(weapons[i].type, "Melee") == 0)
                        filtered[filteredTotal++] = weapons[i];
                }
            } else if (filterChoice == '3') {
                for (int i = 0; i < total; i++) {
                    if (strcmp(weapons[i].type, "Range") == 0)
                        filtered[filteredTotal++] = weapons[i];
                }
            } else if (filterChoice == '4') {
                for (int i = 0; i < total; i++) {
                    if (strcmp(weapons[i].type, "Explosive") == 0)
                        filtered[filteredTotal++] = weapons[i];
                }
            } else {
                printf("\nInvalid option. Press any key to return to Armory Page...\n");
                getch();
                continue;
            }
            if (filteredTotal == 0) {
                printf("\nNo weapons found for the selected filter. Press any key to return to Armory Page...\n");
                getch();
                continue;
            }
          
            int currentPage = 0;
            int perPage = 10;
            int totalPages = (filteredTotal + perPage - 1) / perPage;
            while (1) {
                clearScreen();
                showWeapons(filtered, filteredTotal, currentPage, 0);
              
                char nav = getch();
                if (nav == 'N' || nav == 'n') {
                    if (currentPage < totalPages - 1) currentPage++;
                } else if (nav == 'P' || nav == 'p') {
                    if (currentPage > 0) currentPage--;
                } else if (nav == 'I' || nav == 'i') {
                   
                    insertWeapon(weapons, &total);
                    
                    total = readArmoryData(weapons);
                    filteredTotal = 0;
                    if (filterChoice == '1') {
                        for (int i = 0; i < total; i++)
                            filtered[filteredTotal++] = weapons[i];
                    } else if (filterChoice == '2') {
                        for (int i = 0; i < total; i++) {
                            if (strcmp(weapons[i].type, "Melee") == 0)
                                filtered[filteredTotal++] = weapons[i];
                        }
                    } else if (filterChoice == '3') {
                        for (int i = 0; i < total; i++) {
                            if (strcmp(weapons[i].type, "Range") == 0)
                                filtered[filteredTotal++] = weapons[i];
                        }
                    } else if (filterChoice == '4') {
                        for (int i = 0; i < total; i++) {
                            if (strcmp(weapons[i].type, "Explosive") == 0)
                                filtered[filteredTotal++] = weapons[i];
                        }
                    }
                    totalPages = (filteredTotal + perPage - 1) / perPage;
                    currentPage = 0;
                } else if (nav == 'D' || nav == 'd') {
                
                    deleteWeapon(weapons, &total);
                    total = readArmoryData(weapons);
                    filteredTotal = 0;
                    if (filterChoice == '1') {
                        for (int i = 0; i < total; i++)
                            filtered[filteredTotal++] = weapons[i];
                    } else if (filterChoice == '2') {
                        for (int i = 0; i < total; i++) {
                            if (strcmp(weapons[i].type, "Melee") == 0)
                                filtered[filteredTotal++] = weapons[i];
                        }
                    } else if (filterChoice == '3') {
                        for (int i = 0; i < total; i++) {
                            if (strcmp(weapons[i].type, "Range") == 0)
                                filtered[filteredTotal++] = weapons[i];
                        }
                    } else if (filterChoice ==  '4') {
                        for (int i = 0; i < total; i++) {
                            if (strcmp(weapons[i].type , "Explosive") == 0)
                                filtered[filteredTotal++] = weapons[i];
                        }
                    }
                    totalPages = (filteredTotal + perPage - 1) / perPage;
                    currentPage = 0;
                } else if (nav == 'U' || nav == 'u') {
                    updateWeapon(weapons, total);
                    total = readArmoryData(weapons);
                    filteredTotal = 0;
                    if (filterChoice == '1') {
                        for (int i = 0; i < total; i++)
                            filtered[filteredTotal++] = weapons[i];
                    } else if (filterChoice   == '2') {
                        for (int i = 0; i < total; i++) {
                            if (strcmp(weapons[i].type, "Melee") == 0)
                                filtered[filteredTotal++] = weapons[i];
                        }
                    } else if (filterChoice == '3') {
                        for (int i = 0; i <   total; i++) {
                            if (strcmp(weapons[i].type, "Range") == 0)
                                filtered[filteredTotal++] = weapons[i];
                        }
                    } else if (filterChoice == '4') {
                        for (int i = 0; i <total; i++) {
                            if (strcmp(weapons[i].type, "Explosive") == 0)
                                filtered[filteredTotal++] = weapons[i];
                        }
                    }
                    totalPages = (filteredTotal + perPage - 1) / perPage;
                    currentPage = 0;
                } else if (nav == 'E' || nav == 'e') {
                    
                    break;
                }
            } 
        } else {
            printf("\nInvalid option. Press any key to try again...\n");
            getch();
        }
    } 
    break;
}

           
        }
    }
    return 0;
}

