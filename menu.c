//
// Created by Musne on 1/3/2026.
//

#include "menu.h"

void clearScreen(void) { system("cls"); }

void green(void) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
}

void white(void) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, FOREGROUND_INTENSITY | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
}

void red(void) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, FOREGROUND_RED | FOREGROUND_INTENSITY);
}

void cyan(void) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
}

void yellow(void) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, FOREGROUND_GREEN | FOREGROUND_RED);
}

void gray(void) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
}

void purple(void) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
}

void blue(void) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, FOREGROUND_INTENSITY | FOREGROUND_BLUE);
}

int getMenuChoice(void) {
    int ch = _getch();
    if (ch == 0 || ch == 224) ch = _getch();
    switch (ch) {
        case KEY_UP: return -1;
        case KEY_DOWN: return 1;
        case KEY_ENTER: return 0;
        case KEY_ESC: return 2;
        default: return 7;
    }
}

void welcome(void) {
    system("chcp 65001 > nul");
    printf("\n\n");
    green();
    printf("\t\t╔═══════════════════════════════════════════════════════════════╗\n");
    printf("\t\t║                                                               ║\n");
    printf("\t\t║         STUDENT FILE MANAGEMENT SYSTEM - ESI                  ║\n");
    printf("\t\t║                                                               ║\n");
    printf("\t\t║              LnOF File Structure with Bitmap Indexes          ║\n");
    printf("\t\t║                                                               ║\n");
    printf("\t\t╚═══════════════════════════════════════════════════════════════╝\n");
    white();
    printf("\n\t\t\t\t  Made by: Ouahrani Mustapha and Bounezra Iyad, Group 4\n");
    printf("\t\t\t\t  Academic Year: 2025/2026\n\n");
    gray();
    printf("\t\t\t\t  Press ENTER to continue...");
    while (_getch() != KEY_ENTER);
    clearScreen();
}

void displayMainMenu(int h) {
    green();
    printf("\n\t\t\t\t╔════════════════════════════════════════════════════════════╗\n");
    printf("\t\t\t\t║          STUDENT FILE MANAGEMENT - MAIN MENU               ║\n");
    printf("\t\t\t\t╚════════════════════════════════════════════════════════════╝\n\n");
    white();
    if (h == 1) red(); else white();
    printf("\t\t\t\t  ► 1. File Loading/Creation\n");
    if (h == 2) red(); else white();
    printf("\t\t\t\t  ► 2. Student Operations (Search/Insert/Delete/Modify)\n");
    if (h == 3) red(); else white();
    printf("\t\t\t\t  ► 3. Queries with Bitmap Indexes\n");
    if (h == 4) red(); else white();
    printf("\t\t\t\t  ► 4. Creating CP students' File\n");
    if (h == 5) red(); else white();
    printf("\t\t\t\t  ► 5. Utility (Print) Functions\n");
    if (h == 6) red(); else white();
    printf("\t\t\t\t  ► 6. Exit Program\n\n");

    gray();
    printf("\t\t\t\t  Use ↑↓ to navigate | ENTER to select | ESC to exit\n");
    white();
}

void displayPart2Menu(int h) {
    cyan();
    printf("\n\t\t\t\t╔════════════════════════════════════════════════════════════╗\n");
    printf("\t\t\t\t║                     FILE CREATION & LOADING                ║\n");
    printf("\t\t\t\t╚════════════════════════════════════════════════════════════╝\n\n");
    white();

    if (h == 1) red(); else white();
    printf("\t\t\t\t  ► 1. Loading File Along with Its Indexes\n");
    if (h == 2) red(); else white();
    printf("\t\t\t\t  ► Creating new file of N given students\n");
    if (h == 3) red(); else white();
    printf("\t\t\t\t  ► 3. Back to Main Menu\n\n");
    gray();
    printf("\t\t\t\t  Use ↑↓ to navigate | ENTER to select | ESC to return\n");
    white();
}

void displayPart3Menu(int h) {
    cyan();
    printf("\n\t\t\t\t╔════════════════════════════════════════════════════════════╗\n");
    printf("\t\t\t\t║                   STUDENT OPERATIONS                       ║\n");
    printf("\t\t\t\t╚════════════════════════════════════════════════════════════╝\n\n");
    white();

    if (h == 1) red(); else white();
    printf("\t\t\t\t  ► 1. Search Student by ID \n");
    if (h == 2) red(); else white();
    printf("\t\t\t\t  ► 2. Insert New Student \n");
    if (h == 3) red(); else white();
    printf("\t\t\t\t  ► 3. Delete Student \n");
    if (h == 4) red(); else white();
    printf("\t\t\t\t  ► 4. Modify Student Information \n");
    if (h == 5) red(); else white();
    printf("\t\t\t\t  ► 5. Back to Main Menu\n\n");

    gray();
    printf("\t\t\t\t  Use ↑↓ to navigate | ENTER to select | ESC to return\n");
    white();
}

void displayPart4Menu(int h) {
    cyan();
    printf("\n\t\t\t\t╔════════════════════════════════════════════════════════════╗\n");
    printf("\t\t\t\t║                   BITMAP QUERIES                           ║\n");
    printf("\t\t\t\t╚════════════════════════════════════════════════════════════╝\n\n");
    white();

    if (h == 1) red(); else white();
    printf("\t\t\t\t  ► 1. Query 4.1: Given Blood Type + Resident \n");
    if (h == 2) red(); else white();
    printf("\t\t\t\t  ► 2. Query 4.2: By Speciality \n");
    if (h == 3) red(); else white();
    printf("\t\t\t\t  ► 3. Query 4.3: Birth Year Range \n");
    if (h == 4) red(); else white();
    printf("\t\t\t\t  ► 4. Query 4.4: By Year of Study \n");
    if (h == 5) red(); else white();
    printf("\t\t\t\t  ► 5. Complex Query \n");
    if (h == 6) red(); else white();
    printf("\t\t\t\t  ► 6. Back to Main Menu\n\n");

    gray();
    printf("\t\t\t\t  Use ↑↓ to navigate | ENTER to select | ESC to return\n");
    white();
}

void displayPart5Menu(int h) {
    cyan();
    printf("\n\t\t\t\t╔════════════════════════════════════════════════════════════╗\n");
    printf("\t\t\t\t║                         CP FILE CREATION                   ║\n");
    printf("\t\t\t\t╚════════════════════════════════════════════════════════════╝\n\n");
    white();

    if (h == 1) red(); else white();
    printf("\t\t\t\t  ► 1. Create STUDENTS_CP.BIN (LOF File with 75/100 loading factor)\n");

    if (h == 2) red(); else white();
    printf("\t\t\t\t  ► 2. Back to Main Menu\n\n");

    gray();
    printf("\t\t\t\t  Use ↑↓ to navigate | ENTER to select | ESC to return\n");
    white();
}


void displayUtilityMenu(int h) {
    cyan();
    printf("\n\t\t\t\t╔════════════════════════════════════════════════════════════╗\n");
    printf("\t\t\t\t║                     UTILITY FUNCTIONS                      ║\n");
    printf("\t\t\t\t╚════════════════════════════════════════════════════════════╝\n\n");
    white();

    if (h == 1) red(); else white();
    printf("\t\t\t\t  ► 1. Display File Header\n");
    if (h == 2) red(); else white();
    printf("\t\t\t\t  ► 2. Display Block Contents\n");
    if (h == 3) red(); else white();
    printf("\t\t\t\t  ► 3. Display Entire File\n");
    if (h == 4) red(); else white();
    printf("\t\t\t\t  ► 4. Back to Main Menu\n\n");
    gray();
    printf("\t\t\t\t  Use ↑↓ to navigate | ENTER to select | ESC to return\n");
    white();
}
void handlePart2(LnOF_std **F, idx_table *T1) {
    int choice = 1;
    const int maxChoice = 3;
    do {
        clearScreen();
        displayPart2Menu(choice);
        int arrow = getMenuChoice();

        if (arrow == -1) choice = (choice - 2 + maxChoice) % maxChoice + 1;
        else if (arrow == 1) choice = choice % maxChoice + 1;
        else if (arrow == 2) return;
        else if (arrow == 0) {
            clearScreen();
            long cost;
            switch (choice) {
                case 1: {
                    idx_TOF *idxF = NULL;
                    LnOF_open(F,"STUDENTS_ESI.BIN",'E');
                    if(!*F){
                        red();
                        printf("\n\t\t\t\t╔════════════════════════════════════════╗\n");
                        printf("\t\t\t\t║            NO EXISTING FILES!         ║\n");
                        printf("\t\t\t\t╚════════════════════════════════════════╝\n\n");
                        white();
                        system("pause");
                        break;
                    };
                    long cost1 = load_TOF_to_index(idxF,T1);
                    long cost2 = load_bitmaps_from_files(&g_blood_type_idx, &g_resident_idx, &g_gender_idx,
                                                         &g_year_study_idx, &g_speciality_idx, &g_birth_year_idx);
                    green();
                    printf("\n\t\t\t\t╔════════════════════════════════════════╗\n");
                    printf("\t\t\t\t║          FILE AND INDEX LOADED         ║\n");
                    printf("\t\t\t\t╠════════════════════════════════════════╣\n");
                    white();
                    printf("\t\t\t\t  Primary Index Cost: %ld block reads\n", cost1);
                    printf("\t\t\t\t  Bitmap Index Cost:  %ld block reads\n", cost2);
                    green();
                    printf("\t\t\t\t╚════════════════════════════════════════╝\n\n");
                    white();
                    system("pause");
                    return;
                }
                case 2: {
                    long n;
                    printf("\n\t\t\t\tEnter number of students to generate: ");
                    scanf("%ld", &n);
                    cost = create_students_file(F, T1, "STUDENTS_ESI.BIN", n);

                    white();
                    system("pause");
                    return;
                }
                case 3: return;
            }
        }
    } while (1);
}

void handlePart3(LnOF_std **F, idx_table *T1) {
    int choice = 1;
    const int maxChoice = 5;
    do {
        clearScreen();
        displayPart3Menu(choice);
        int arrow = getMenuChoice();

        if (arrow == -1) choice = (choice - 2 + maxChoice) % maxChoice + 1;
        else if (arrow == 1) choice = choice % maxChoice + 1;
        else if (arrow == 2) return;
        else if (arrow == 0) {
            clearScreen();
            long cost;
            switch (choice) {
                case 1: {
                    int id;
                    long i, j, pl;
                    printf("\n\t\t\t\tEnter Student ID to search: ");
                    scanf("%d", &id);
                    clearScreen();
                    if (rech_idx(*T1, id, &i, &j, &pl) == 0) {
                        green();
                        printf("\n\t\t\t\t╔════════════════════════════════════════════════════════╗\n");
                        printf("\t\t\t\t║                     STUDENT FOUND                       ║\n");
                        printf("\t\t\t\t╚════════════════════════════════════════════════════════╝\n\n");
                        printf("\t\t\t\tBlock: %ld, Offset: %ld\n", i, j);
                    } else {
                        red();
                        printf("\n\t\t\t\t╔════════════════════════════════════════════════════════╗\n");
                        printf("\t\t\t\t║                   STUDENT NOT FOUND                     ║\n");
                        printf("\t\t\t\t╚════════════════════════════════════════════════════════╝\n\n");
                    }
                    white();
                    system("pause");
                    break;
                }
                case 2: {
                    student s;
                    s.student_id = get_random_unique_id();
                    clearScreen();
                    if (s.student_id == -1) {
                        red();
                        printf("\n\t\t\t\t╔════════════════════════════════════════════════════════╗\n");
                        printf("\t\t\t\t║             STUDENTS FILE FULL (8001)                  ║\n");
                        printf("\t\t\t\t╚════════════════════════════════════════════════════════╝\n\n");
                        white();
                        system("pause");
                        break;
                    };
                    while (getchar() != '\n');
                    printf("\t\t\t\tEnter Last Name: ");
                    fgets(s.family_name, 31, stdin);
                    s.family_name[strcspn(s.family_name, "\n")] = '\0';
                    printf("\t\t\t\tEnter First Name: ");
                    fgets(s.first_name, 31, stdin);
                    s.first_name[strcspn(s.first_name, "\n")] = '\0';
                    printf("\t\t\t\tEnter Birth Date (YYYY-MM-DD): ");
                    fgets(s.date_birth, 11, stdin);
                    s.date_birth[strcspn(s.date_birth, "\n")] = '\0';
                    int wly;
                    printf("\t\t\t\tEnter Birth Wilaya number: ");
                    scanf("%d", &wly);
                    while (wly < 1 || wly > 58) {
                        printf("\t\t\t\tPlease insert a valid wilaya number (1–58): ");
                        scanf("%d", &wly);
                    }
                    strcpy(s.wilaya_birth, wilayas[wly]);
                    printf("\t\t\t\tGender (1=M, 2=F): ");
                    scanf("%d", &s.gender);
                    while (getchar() != '\n');
                    printf("\t\t\t\tBlood Type: ");
                    fgets(s.blood_type, 4, stdin);
                    s.blood_type[strcspn(s.blood_type, "\n")] = '\0';
                    printf("\t\t\t\tYear Study (1CP/2CP/etc): ");
                    fgets(s.year_study, 4, stdin);
                    s.year_study[strcspn(s.year_study, "\n")] = '\0';
                    printf("\t\t\t\tSpeciality: ");
                    fgets(s.speciality, 50, stdin);
                    s.speciality[strcspn(s.speciality, "\n")] = '\0';
                    printf("\t\t\t\tResident (1=Yes, 0=No): ");
                    int res;
                    scanf("%d", &res);
                    s.resident_uc = (res == 1);

                    cost = ins_student(*F, T1, s);
                    clearScreen();
                    if (cost == -1) {
                        red();
                        printf("\n\t\t\t\t╔════════════════════════════════════════════════════════╗\n");
                        printf("\t\t\t\t║               STUDENT ALREADY EXISTS                    ║\n");
                        printf("\t\t\t\t╚════════════════════════════════════════════════════════╝\n\n");
                        printf("\t\t\t\tPossible to modify data\n");
                    } else {
                        green();
                        printf("\n\t\t\t\t╔════════════════════════════════════════════════════════╗\n");
                        printf("\t\t\t\t║                 STUDENT INSERTED                       ║\n");
                        printf("\t\t\t\t╚════════════════════════════════════════════════════════╝\n\n");
                        printf("\t\t\t\tCost (C34): %ld\n", cost);
                    }
                    white();
                    system("pause");
                    break;
                }
                case 3: {
                    int id;
                    printf("\n\t\t\t\tEnter Student ID to delete: ");
                    scanf("%d", &id);
                    cost = del_student(*F, T1, id);
                    clearScreen();
                    if (cost == -1) {
                        red();
                        printf("\n\t\t\t\t╔════════════════════════════════════════════════════════╗\n");
                        printf("\t\t\t\t║                  STUDENT NOT FOUND                      ║\n");
                        printf("\t\t\t\t╚════════════════════════════════════════════════════════╝\n\n");
                    } else {
                        green();
                        printf("\n\t\t\t\t╔════════════════════════════════════════════════════════╗\n");
                        printf("\t\t\t\t║                  STUDENT DELETED                        ║\n");
                        printf("\t\t\t\t╚════════════════════════════════════════════════════════╝\n\n");
                        printf("\t\t\t\tCost (C35): %ld\n", cost);
                    }
                    white();
                    system("pause");
                    break;
                }
                case 4: {
                    int id, mod_choice;
                    printf("\n\t\t\t\tEnter Student ID: ");
                    scanf("%d", &id);
                    printf("\n\t\t\t\tWhat to modify?\n");
                    printf("\t\t\t\t1=LastName  2=FirstName  3=Date  4=Wilaya  5=Gender  6=BloodType  7=Year  8=Spec  9=Resident\n");
                    printf("\t\t\t\tChoice: ");
                    scanf("%d", &mod_choice);
                    while (getchar() != '\n');
                    cost = modify_student_info(*F, *T1, id, mod_choice);
                    clearScreen();
                    green();
                    printf("\n\t\t\t\t╔════════════════════════════════════════════════════════╗\n");
                    printf("\t\t\t\t║                  STUDENT MODIFIED                       ║\n");
                    printf("\t\t\t\t╚════════════════════════════════════════════════════════╝\n\n");
                    printf("\t\t\t\tCost (C36): %ld\n", cost);
                    white();
                    system("pause");
                    break;
                }
                case 5: return;
            }
        }
    } while (1);
}

void handlePart4(LnOF_std *F) {
    int choice = 1;
    const int maxChoice = 6;
    do {
        clearScreen();
        displayPart4Menu(choice);
        int arrow = getMenuChoice();

        if (arrow == -1) choice = (choice - 2 + maxChoice) % maxChoice + 1;
        else if (arrow == 1) choice = choice % maxChoice + 1;
        else if (arrow == 2) return;
        else if (arrow == 0) {
            clearScreen();
            long cost;
            switch (choice) {
                case 1:
                    cost = query_4_1(F);
                    green();
                    printf("\n\t\t\t\t╔════════════════════════════════════════════════════════╗\n");
                    printf("\t\t\t\t║                   OPERATION C41 RESULT                  ║\n");
                    printf("\t\t\t\t╚════════════════════════════════════════════════════════╝\n\n");
                    printf("\t\t\t\tCost: %ld block reads\n\n", cost);
                    white();
                    system("pause");
                    break;

                case 2:
                    cost = query_4_2(F);
                    green();
                    printf("\n\t\t\t\t╔════════════════════════════════════════════════════════╗\n");
                    printf("\t\t\t\t║                   OPERATION C42 RESULT                  ║\n");
                    printf("\t\t\t\t╚════════════════════════════════════════════════════════╝\n\n");
                    printf("\t\t\t\tCost: %ld block reads\n\n", cost);
                    white();
                    system("pause");
                    break;

                case 3:
                    cost = query_4_3(F);
                    green();
                    printf("\n\t\t\t\t╔════════════════════════════════════════════════════════╗\n");
                    printf("\t\t\t\t║                   OPERATION C43 RESULT                  ║\n");
                    printf("\t\t\t\t╚════════════════════════════════════════════════════════╝\n\n");
                    printf("\t\t\t\tCost: %ld block reads\n\n", cost);
                    white();
                    system("pause");
                    break;

                case 4:
                    cost = query_4_4(F);
                    green();
                    printf("\n\t\t\t\t╔════════════════════════════════════════════════════════╗\n");
                    printf("\t\t\t\t║                   OPERATION C44 RESULT                  ║\n");
                    printf("\t\t\t\t╚════════════════════════════════════════════════════════╝\n\n");
                    printf("\t\t\t\tCost: %ld block reads\n\n", cost);
                    white();
                    system("pause");
                    break;
                case 5:
                    break;

                case 6: return;
            }
        }
    } while (1);
}


void handlePart5(LnOF_std *F) {
    int choice = 1;
    const int maxChoice = 2;
    do {
        clearScreen();
        displayPart5Menu(choice);
        int arrow = getMenuChoice();

        if (arrow == -1)
            choice = (choice - 2 + maxChoice) % maxChoice + 1;
        else if (arrow == 1)
            choice = choice % maxChoice + 1;
        else if (arrow == 2)
            return;
        else if (arrow == 0) {
            clearScreen();
            long cost;
            switch (choice) {
                case 1: {
                    idx_table T = { NULL, 0 };
                    green();
                    printf("\n\t\t\t\t╔════════════════════════════════════════════════════════╗\n");
                    printf("\t\t\t\t║                   CREATE CP FILE RESULT                ║\n");
                    printf("\t\t\t\t╚════════════════════════════════════════════════════════╝\n\n");
                    cost = create_cp_file(F, &T, "STUDENTS_CP.BIN");
                    white();
                    printf("\t\t\t\tCost of Operation (C5): %ld block reads\n\n", cost);
                    green();
                    printf("\t\t\t\t╚════════════════════════════════════════════════════════╝\n\n");
                    white();
                    system("pause");
                    break;
                }
                case 2:
                    return;
            }
        }
    } while (1);
}

void handleUtility(LnOF_std *F) {
    int choice = 1;
    const int maxChoice = 5;
    do {
        clearScreen();
        displayUtilityMenu(choice);
        int arrow = getMenuChoice();

        if (arrow == -1) choice = (choice - 2 + maxChoice) % maxChoice + 1;
        else if (arrow == 1) choice = choice % maxChoice + 1;
        else if (arrow == 2) return;
        else if (arrow == 0) {
            clearScreen();
            switch (choice) {
                case 1: {  // File header
                    green();
                    printf("\n\t\t\t\t╔════════════════════════════════════════════════════════╗\n");
                    printf("\t\t\t\t║                        FILE HEADER                     ║\n");
                    printf("\t\t\t\t╚════════════════════════════════════════════════════════╝\n\n");
                    white();
                    printf("\t\t\t\tHead   : %ld\n", getHeader(F, "head"));
                    printf("\t\t\t\tTail   : %ld\n", getHeader(F, "tail"));
                    printf("\t\t\t\tBlocks : %ld\n\n", getHeader(F, "nblk"));
                    green();
                    printf("\t\t\t\t╚════════════════════════════════════════════════════════╝\n\n");
                    white();
                    system("pause");
                    break;
                }
                case 2: {  // Display specific block
                    long blk;
                    printf("\t\t\t\tEnter block number: ");
                    scanf("%ld", &blk);
                    printf("\n");
                    LnOF_print_block(F, blk);
                    printf("\n\n");
                    system("pause");
                    break;
                }
                case 3: {  // Display entire file
                    long tail = getHeader(F, "tail");
                    green();
                    printf("\n\t\t\t\t╔════════════════════════════════════════════════════════╗\n");
                    printf("\t\t\t\t║                     ENTIRE FILE CONTENT                ║\n");
                    printf("\t\t\t\t╚════════════════════════════════════════════════════════╝\n\n");
                    white();
                    for (long i = 1; i <= tail; i++) {
                        LnOF_print_block(F, i);
                    }
                    printf("\n\n");
                    system("pause");
                    break;
                }
                case 4: return;
            }
        }
    } while (1);
}
