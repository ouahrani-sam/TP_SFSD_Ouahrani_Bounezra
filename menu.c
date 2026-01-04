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
    red();
    printf("\t\t║                                                               ║\n");
    green();
    printf("\t\t║         STUDENT FILE MANAGEMENT SYSTEM - ESI                  ║\n");
    red();
    printf("\t\t║                                                               ║\n");
    green();
    printf("\t\t║              LnOF File Structure with Bitmap Indexes          ║\n");
    red();
    printf("\t\t║                                                               ║\n");
    green();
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
    printf("\t\t\t\t  ► 1. Part 2: Create File & Initial Loading\n");
    if (h == 2) red(); else white();
    printf("\t\t\t\t  ► 2. Part 3: Operations (Insert/Delete/Modify/Search)\n");
    if (h == 3) red(); else white();
    printf("\t\t\t\t  ► 3. Part 4: Queries with Bitmap Indexes\n");
    if (h == 4) red(); else white();
    printf("\t\t\t\t  ► 4. Part 5 & 6: Utility Functions\n");
    if (h == 5) red(); else white();
    printf("\t\t\t\t  ► 5. Exit Program\n\n");

    gray();
    printf("\t\t\t\t  Use ↑↓ to navigate | ENTER to select | ESC to exit\n");
    white();
}

void displayPart2Menu(int h) {
    green();
    printf("\n\t\t\t\t╔════════════════════════════════════════════════════════════╗\n");
    printf("\t\t\t\t║             PART 2: FILE CREATION & LOADING                ║\n");
    printf("\t\t\t\t╚════════════════════════════════════════════════════════════╝\n\n");
    white();

    if (h == 1) red(); else white();
    printf("\t\t\t\t  ► 1. Create Student File (STUDENTS_ESI.BIN)\n");
    if (h == 2) red(); else white();
    printf("\t\t\t\t  ► 2. Save Index to File (C31)\n");
    if (h == 3) red(); else white();
    printf("\t\t\t\t  ► 3. Load Index from File (C32)\n");
    if (h == 4) red(); else white();
    printf("\t\t\t\t  ► 4. Save Bitmap Indexes to Files\n");
    if (h == 5) red(); else white();
    printf("\t\t\t\t  ► 5. Load Bitmap Indexes from Files\n");
    if (h == 6) red(); else white();
    printf("\t\t\t\t  ► 6. Back to Main Menu\n\n");

    gray();
    printf("\t\t\t\t  Use ↑↓ to navigate | ENTER to select | ESC to return\n");
    white();
}

void displayPart3Menu(int h) {
    green();
    printf("\n\t\t\t\t╔════════════════════════════════════════════════════════════╗\n");
    printf("\t\t\t\t║           PART 3: STUDENT OPERATIONS                       ║\n");
    printf("\t\t\t\t╚════════════════════════════════════════════════════════════╝\n\n");
    white();

    if (h == 1) red(); else white();
    printf("\t\t\t\t  ► 1. Search Student by ID (C33)\n");
    if (h == 2) red(); else white();
    printf("\t\t\t\t  ► 2. Insert New Student (C34)\n");
    if (h == 3) red(); else white();
    printf("\t\t\t\t  ► 3. Delete Student (C35)\n");
    if (h == 4) red(); else white();
    printf("\t\t\t\t  ► 4. Modify Student Information (C36)\n");
    if (h == 5) red(); else white();
    printf("\t\t\t\t  ► 5. Back to Main Menu\n\n");

    gray();
    printf("\t\t\t\t  Use ↑↓ to navigate | ENTER to select | ESC to return\n");
    white();
}

void displayPart4Menu(int h) {
    green();
    printf("\n\t\t\t\t╔════════════════════════════════════════════════════════════╗\n");
    printf("\t\t\t\t║           PART 4: BITMAP QUERIES                           ║\n");
    printf("\t\t\t\t╚════════════════════════════════════════════════════════════╝\n\n");
    white();

    if (h == 1) red(); else white();
    printf("\t\t\t\t  ► 1. Query 4.1: Blood Type + Resident (C41)\n");
    if (h == 2) red(); else white();
    printf("\t\t\t\t  ► 2. Query 4.2: By Speciality (C42)\n");
    if (h == 3) red(); else white();
    printf("\t\t\t\t  ► 3. Query 4.3: Birth Year Range (C43)\n");
    if (h == 4) red(); else white();
    printf("\t\t\t\t  ► 4. Query 4.4: By Year of Study (C44)\n");
    if (h == 5) red(); else white();
    printf("\t\t\t\t  ► 5. Back to Main Menu\n\n");

    gray();
    printf("\t\t\t\t  Use ↑↓ to navigate | ENTER to select | ESC to return\n");
    white();
}

void displayUtilityMenu(int h) {
    green();
    printf("\n\t\t\t\t╔════════════════════════════════════════════════════════════╗\n");
    printf("\t\t\t\t║         PART 5 & 6: UTILITY FUNCTIONS                      ║\n");
    printf("\t\t\t\t╚════════════════════════════════════════════════════════════╝\n\n");
    white();

    if (h == 1) red(); else white();
    printf("\t\t\t\t  ► 1. Display File Header\n");
    if (h == 2) red(); else white();
    printf("\t\t\t\t  ► 2. Display Block Contents\n");
    if (h == 3) red(); else white();
    printf("\t\t\t\t  ► 3. Display Entire File\n");
    if (h == 4) red(); else white();
    printf("\t\t\t\t  ► 4. Create STUDENTS_CP.BIN (75%% load)\n");
    if (h == 5) red(); else white();
    printf("\t\t\t\t  ► 5. Back to Main Menu\n\n");

    gray();
    printf("\t\t\t\t  Use ↑↓ to navigate | ENTER to select | ESC to return\n");
    white();
}

void handlePart2(LnOF_std **F, idx_table *T1) {
    int choice = 1;
    const int maxChoice = 6;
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
                    long n;
                    printf("\nEnter number of students to generate: ");
                    scanf("%ld", &n);
                    cost = create_students_file(F, T1, "STUDENTS_ESI.BIN", n);
                    green();
                    printf("\n✓ File created successfully! Cost: %ld\n", cost);
                    white();
                    printf("Press ENTER to continue...");
                    while (getchar() != '\n');
                    _getch();
                    break;
                }
                case 2: {
                    idx_TOF *idxF;
                    cost = save_index_to_TOF(*T1, &idxF);
                    green();
                    printf("\n✓ Index saved! Cost (C31): %ld\n", cost);
                    white();
                    printf("Press ENTER...");
                    _getch();
                    break;
                }
                case 3: {
                    idx_TOF *idxF = NULL;
                    cost = load_TOF_to_index(idxF, T1);
                    green();
                    printf("\n✓ Index loaded! Cost (C32): %ld\n", cost);
                    white();
                    printf("Press ENTER...");
                    _getch();
                    break;
                }
                case 4: {
                    cost = save_bitmaps_to_files(&g_blood_type_idx, &g_resident_idx, &g_gender_idx,
                                                  &g_year_study_idx, &g_speciality_idx, &g_birth_year_idx);
                    green();
                    printf("\n✓ Bitmaps saved! Cost: %ld\n", cost);
                    white();
                    printf("Press ENTER...");
                    _getch();
                    break;
                }
                case 5: {
                    cost = load_bitmaps_from_files(&g_blood_type_idx, &g_resident_idx, &g_gender_idx,
                                                    &g_year_study_idx, &g_speciality_idx, &g_birth_year_idx);
                    green();
                    printf("\n✓ Bitmaps loaded! Cost: %ld\n", cost);
                    white();
                    printf("Press ENTER...");
                    _getch();
                    break;
                }
                case 6: return;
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
                    printf("\nEnter Student ID to search: ");
                    scanf("%d", &id);
                    if (rech_idx(*T1, id, &i, &j, &pl) == 0) {
                        green();
                        printf("\n✓ Student found! Block: %ld, Offset: %ld\n", i, j);
                    } else {
                        red();
                        printf("\n✗ Student not found!\n");
                    }
                    white();
                    printf("Press ENTER...");
                    while (getchar() != '\n');
                    _getch();
                    break;
                }
                case 2: {
                    student s;
                    printf("\nEnter Student ID: ");
                    scanf("%d", &s.student_id);
                    while (getchar() != '\n');
                    printf("Enter Last Name: ");
                    fgets(s.family_name, 31, stdin);
                    s.family_name[strcspn(s.family_name, "\n")] = '\0';
                    printf("Enter First Name: ");
                    fgets(s.first_name, 31, stdin);
                    s.first_name[strcspn(s.first_name, "\n")] = '\0';
                    printf("Enter Birth Date (YYYY-MM-DD): ");
                    fgets(s.date_birth, 11, stdin);
                    s.date_birth[strcspn(s.date_birth, "\n")] = '\0';
                    printf("Enter Wilaya: ");
                    fgets(s.wilaya_birth, 31, stdin);
                    s.wilaya_birth[strcspn(s.wilaya_birth, "\n")] = '\0';
                    printf("Gender (1=M, 2=F): ");
                    scanf("%d", &s.gender);
                    while (getchar() != '\n');
                    printf("Blood Type: ");
                    fgets(s.blood_type, 4, stdin);
                    s.blood_type[strcspn(s.blood_type, "\n")] = '\0';
                    printf("Year Study (1CP/2CP/etc): ");
                    fgets(s.year_study, 4, stdin);
                    s.year_study[strcspn(s.year_study, "\n")] = '\0';
                    printf("Speciality: ");
                    fgets(s.speciality, 50, stdin);
                    s.speciality[strcspn(s.speciality, "\n")] = '\0';
                    printf("Resident (1=Yes, 0=No): ");
                    int res;
                    scanf("%d", &res);
                    s.resident_uc = (res == 1);

                    cost = ins_student(*F, T1, s);
                    if (cost == -1) {
                        red();
                        printf("\n✗ Student already exists!\n");
                    } else {
                        green();
                        printf("\n✓ Student inserted! Cost (C34): %ld\n", cost);
                    }
                    white();
                    printf("Press ENTER...");
                    while (getchar() != '\n');
                    _getch();
                    break;
                }
                case 3: {
                    int id;
                    printf("\nEnter Student ID to delete: ");
                    scanf("%d", &id);
                    cost = del_student(*F, T1, id);
                    if (cost == -1) {
                        red();
                        printf("\n✗ Student not found!\n");
                    } else {
                        green();
                        printf("\n✓ Student deleted! Cost (C35): %ld\n", cost);
                    }
                    white();
                    printf("Press ENTER...");
                    while (getchar() != '\n');
                    _getch();
                    break;
                }
                case 4: {
                    int id, mod_choice;
                    printf("\nEnter Student ID: ");
                    scanf("%d", &id);
                    printf("\nWhat to modify?\n");
                    printf("1=LastName 2=FirstName 3=DOB 4=Wilaya\n");
                    printf("5=Gender 6=BloodType 7=Year 8=Spec 9=Resident\n");
                    printf("Choice: ");
                    scanf("%d", &mod_choice);
                    while (getchar() != '\n');
                    cost = modify_student_info(*F, *T1, id, mod_choice);
                    green();
                    printf("\n✓ Student modified! Cost (C36): %ld\n", cost);
                    white();
                    printf("Press ENTER...");
                    _getch();
                    break;
                }
                case 5: return;
            }
        }
    } while (1);
}

void handlePart4(LnOF_std *F) {
    int choice = 1;
    const int maxChoice = 5;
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
                    printf("\nCost (C41): %ld block reads\n", cost);
                    white();
                    printf("Press ENTER...");
                    _getch();
                    break;
                case 2:
                    cost = query_4_2(F);
                    green();
                    printf("\nCost (C42): %ld block reads\n", cost);
                    white();
                    printf("Press ENTER...");
                    _getch();
                    break;
                case 3:
                    cost = query_4_3(F);
                    green();
                    printf("\nCost (C43): %ld block reads\n", cost);
                    white();
                    printf("Press ENTER...");
                    _getch();
                    break;
                case 4:
                    cost = query_4_4(F);
                    green();
                    printf("\nCost (C44): %ld block reads\n", cost);
                    white();
                    printf("Press ENTER...");
                    _getch();
                    break;
                case 5: return;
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
                case 1: {
                    printf("\n=== FILE HEADER ===\n");
                    printf("Head: %ld\n", getHeader(F, "head"));
                    printf("Tail: %ld\n", getHeader(F, "tail"));
                    printf("Blocks: %ld\n", getHeader(F, "nblk"));
                    printf("\nPress ENTER...");
                    _getch();
                    break;
                }
                case 2: {
                    long blk;
                    printf("\nEnter block number: ");
                    scanf("%ld", &blk);
                    LnOF_print_block(F, blk);
                    printf("\nPress ENTER...");
                    while (getchar() != '\n');
                    _getch();
                    break;
                }
                case 3: {
                    long tail = getHeader(F, "tail");
                    for (long i = 1; i <= tail; i++) {
                        LnOF_print_block(F, i);
                    }
                    printf("\nPress ENTER...");
                    _getch();
                    break;
                }
                case 4: {
                    printf("\n✓ Create STUDENTS_CP.BIN functionality here (Part 5)\n");
                    printf("Press ENTER...");
                    _getch();
                    break;
                }
                case 5: return;
            }
        }
    } while (1);
}
