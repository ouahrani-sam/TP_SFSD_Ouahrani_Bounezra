//
// Created by Musne on 1/3/2026.
//

#include "menu.h" 
#include "file_structures.h"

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
void dark_gray(void) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    
    SetConsoleTextAttribute(h, 8);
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

    // Big ESI in red (centered like other titles)
    white();
printf("\t\t\t\t_______   ________  ___     \n");
printf("\t\t\t\t|\\  ___ \\ |\\   ____\\|\\  \\    \n");
printf("\t\t\t\t\\ \\   __/|\\ \\  \\___|\\ \\  \\   \n");
printf("\t\t\t\t \\ \\  \\_|/_\\ \\_____  \\ \\  \\  \n");
printf("\t\t\t\t  \\ \\  \\_|\\ \\|____|\\  \\ \\  \\ \n");
printf("\t\t\t\t   \\ \\_______\\____\\_\\  \\ \\__\\\n");
printf("\t\t\t\t    \\|_______|\\_________\\|__|\n");
printf("\t\t\t\t             \\|_________|\n");


    dark_gray();
    printf("\t\t\t\tEcole Supérieure d’Informatique (ESI) – Algiers\n\n");

    // Main title box in green
    green();
    printf("\t\t╔═══════════════════════════════════════════════════════════════╗\n");
    printf("\t\t║                                                               ║\n");
    printf("\t\t║           STUDENT FILE MANAGEMENT SYSTEM - ESI                ║\n");
    printf("\t\t║                                                               ║\n");
    printf("\t\t║              LnOF File Structure with Bitmap Indexes          ║\n");
    printf("\t\t║                                                               ║\n");
    printf("\t\t╚═══════════════════════════════════════════════════════════════╝\n");

    // Credits and controls
    white();
    printf("\n\t\t\t\t  Made by: Ouahrani Mustapha and Bounezra Ahmed Iyad, Group 4\n");
    printf("\t\t\t\t  Academic Year: 2025/2026\n\n");

    dark_gray();
    printf("\t\t\t\tControls: Press ENTER to continue.\n");
    white();

    while (_getch() != KEY_ENTER);
    clearScreen();
}




void displayMainMenu(int h) {
    green();
    printf("\n\t\t\t\t╔════════════════════════════════════════════════════════════╗\n");
    printf("\t\t\t\t║          STUDENT FILE MANAGEMENT - MAIN MENU               ║\n");
    printf("\t\t\t\t╚════════════════════════════════════════════════════════════╝\n\n");
    white();
    red();
printf("\t\t\t\t_____ ______   _______   ________   ___  ___     \n");
printf("\t\t\t\t|\\   _ \\  _   \\|\\  ___ \\ |\\   ___  \\|\\  \\|\\  \\    \n");
printf("\t\t\t\t\\ \\  \\\\\\__\\ \\  \\ \\   __/|\\ \\  \\\\ \\  \\ \\  \\\\\\  \\   \n");
white();
printf("\t\t\t\t \\ \\  \\\\|__| \\  \\ \\  \\_|/_\\ \\  \\\\ \\  \\ \\  \\\\\\  \\  \n");
printf("\t\t\t\t  \\ \\  \\    \\ \\  \\ \\  \\_|\\ \\ \\  \\\\ \\  \\ \\  \\\\\\  \\ \n");
green();
printf("\t\t\t\t   \\ \\__\\    \\ \\__\\ \\_______\\ \\__\\\\ \\__\\ \\_______\\\n");
printf("\t\t\t\t    \\|__|     \\|__|\\|_______|\\|__| \\|__|\\|_______|\n");
white();
    printf("\n");
     printf("\n");
      printf("\n");


    if (h == 1) red(); else white();
    printf("\t\t\t\t  ► 1. File loading / creation\n");
    dark_gray();
    printf("\t\t\t\t      Load an existing file or create a new one.\n");
    white();

    if (h == 2) red(); else white();
    printf("\t\t\t\t  ► 2. Student operations\n");
    dark_gray();
    printf("\t\t\t\t      Search, insert, delete or modify students.\n");
    white();

    if (h == 3) red(); else white();
    printf("\t\t\t\t  ► 3. Queries with bitmap indexes\n");
    dark_gray();
    printf("\t\t\t\t      Run predefined queries using bitmap indexes.\n");
    white();

    if (h == 4) red(); else white();
    printf("\t\t\t\t  ► 4. Create CP students file\n");
    dark_gray();
    printf("\t\t\t\t      Build the LOF file for CP students only.\n");
    white();

    if (h == 5) red(); else white();
    printf("\t\t\t\t  ► 5. Utility (print) functions\n");
    dark_gray();
    printf("\t\t\t\t      Display headers, blocks or the entire file.\n");
    white();

    if (h == 6) red(); else white();
    printf("\t\t\t\t  ► 6. Exit program\n");
    dark_gray();
    printf("\t\t\t\t      Close the application.\n\n");
    white();

    gray();
    printf("\t\t\t\tControls: Use ↑ and ↓ to move, ENTER to select, ESC to exit.\n");
    white();
}


void displayPart2Menu(int h) {
    cyan();
    printf("\n\t\t\t\t╔════════════════════════════════════════════════════════════╗\n");
    printf("\t\t\t\t║                  FILE CREATION AND LOADING                 ║\n");
    printf("\t\t\t\t╚════════════════════════════════════════════════════════════╝\n\n");
    white();

    if (h == 1) red(); else white();
    printf("\t\t\t\t  ► 1. Load file and indexes\n");
    dark_gray();
    printf("\t\t\t\t      Open the students file and load all bitmap indexes.\n");
    white();

    if (h == 2) red(); else white();
    printf("\t\t\t\t  ► 2. Create new file of N students\n");
    dark_gray();
    printf("\t\t\t\t      Generate N random students and build the file.\n");
    white();

    if (h == 3) red(); else white();
    printf("\t\t\t\t  ► 3. Back to main menu\n");
    dark_gray();
    printf("\t\t\t\t      Return to the main menu.\n\n");
    white();

    gray();
    printf("\t\t\t\tControls: Use ↑ and ↓ to move, ENTER to select, ESC to go back.\n");
    white();
}


void displayPart3Menu(int h) {
    cyan();
    printf("\n\t\t\t\t╔════════════════════════════════════════════════════════════╗\n");
    printf("\t\t\t\t║                   STUDENT FILE OPERATIONS                  ║\n");
    printf("\t\t\t\t╚════════════════════════════════════════════════════════════╝\n\n");
    white();

    // 1. Search
    if (h == 1) red(); else white();
    printf("\t\t\t\t  ► 1. Search a student by ID\n");
    dark_gray();
    printf("\t\t\t\t      Find a student by ID and display their information.\n");
    white();

    // 2. Insert
    if (h == 2) red(); else white();
    printf("\t\t\t\t  ► 2. Add a new student\n");
    dark_gray();
    printf("\t\t\t\t      Create a new student record with all required data.\n");
    white();

    // 3. Delete
    if (h == 3) red(); else white();
    printf("\t\t\t\t  ► 3. Delete an existing student\n");
    dark_gray();
    printf("\t\t\t\t      Remove a student from the file using their ID.\n");
    white();

    // 4. Modify
    if (h == 4) red(); else white();
    printf("\t\t\t\t  ► 4. Modify student information\n");
    dark_gray();
    printf("\t\t\t\t      Change one field of an existing student (name, year, etc.).\n");
    white();

    // 5. Back
    if (h == 5) red(); else white();
    printf("\t\t\t\t  ► 5. Return to the main menu\n");
    dark_gray();
    printf("\t\t\t\t      Go back to the main application menu.\n\n");
    white();

    dark_gray();
    printf("\t\t\t\tControls: Use ↑ and ↓ to move, ENTER to select, ESC to go back.\n");
    white();
}




void displayPart4Menu(int h) {
    cyan();
    printf("\n\t\t\t\t╔════════════════════════════════════════════════════════════╗\n");
    printf("\t\t\t\t║                        BITMAP QUERIES                      ║\n");
    printf("\t\t\t\t╚════════════════════════════════════════════════════════════╝\n\n");
    white();

    if (h == 1) red(); else white();
    printf("\t\t\t\t  ► 1. Query 4.1: Blood type and resident\n");
    dark_gray();
    printf("\t\t\t\t      List students by blood type and residence status.\n");
    white();

    if (h == 2) red(); else white();
    printf("\t\t\t\t  ► 2. Query 4.2: By speciality\n");
    dark_gray();
    printf("\t\t\t\t      List students matching a given speciality.\n");
    white();

    if (h == 3) red(); else white();
    printf("\t\t\t\t  ► 3. Query 4.3: Birth year range\n");
    dark_gray();
    printf("\t\t\t\t      List students born between two given years.\n");
    white();

    if (h == 4) red(); else white();
    printf("\t\t\t\t  ► 4. Query 4.4: By year of study\n");
    dark_gray();
    printf("\t\t\t\t      List students by academic year (1CP, 2CP, ...).\n");
    white();

    if (h == 5) red(); else white();
    printf("\t\t\t\t  ► 5. Complex query\n");
    dark_gray();
    printf("\t\t\t\t      Combine several filters using bitmap operations.\n");
    white();

    if (h == 6) red(); else white();
    printf("\t\t\t\t  ► 6. Back to main menu\n");
    dark_gray();
    printf("\t\t\t\t      Return to the main menu.\n\n");
    white();

dark_gray();
    printf("\t\t\t\tControls: Use ↑ and ↓ to move, ENTER to select, ESC to go back.\n");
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
    printf("\t\t\t\t║                        UTILITY FUNCTIONS                   ║\n");
    printf("\t\t\t\t╚════════════════════════════════════════════════════════════╝\n\n");
    white();

    // 1. LnOF header
    if (h == 1) red(); else white();
    printf("\t\t\t\t  ► 1. Display LnOF file header\n");
    dark_gray();
    printf("\t\t\t\t      Show head, tail and number of blocks in STUDENTSESI.BIN.\n");
    white();

    // 2. One LnOF block
    if (h == 2) red(); else white();
    printf("\t\t\t\t  ► 2. Display one LnOF block\n");
    dark_gray();
    printf("\t\t\t\t      Print the contents of a specific LnOF block by number.\n");
    white();

    // 3. Entire LnOF file
    if (h == 3) red(); else white();
    printf("\t\t\t\t  ► 3. Display entire LnOF file\n");
    dark_gray();
    printf("\t\t\t\t      Print all blocks of the main students file.\n");
    white();

    // 4. One LOF (CP) block
    if (h == 4) red(); else white();
    printf("\t\t\t\t  ► 4. Display one LOF (CP file) block\n");
    dark_gray();
    printf("\t\t\t\t      Print one block from STUDENTSCP.BIN (CP students file).\n");
    white();

    // 5. Entire LOF (CP) file
    if (h == 5) red(); else white();
    printf("\t\t\t\t  ► 5. Display entire LOF (CP file)\n");
    dark_gray();
    printf("\t\t\t\t      Print all blocks of the CP students LOF file.\n");
    white();

    // 6. Back
    if (h == 6) red(); else white();
    printf("\t\t\t\t  ► 6. Back to main menu\n\n");
    white();

    gray();
    printf("\t\t\t\tControls: Use ↑ and ↓ to move, ENTER to select, ESC to go back.\n");
    white();
}
// In menu.c

int ensure_file_loaded(LnOF_std *F) {
    if (F == NULL) {
        red();
        printf("\n\t\t\t\t╔════════════════════════════════════════════════════════════╗\n");
        printf("\t\t\t\t║                     NO FILE LOADED YET                     ║\n");
        printf("\t\t\t\t╠════════════════════════════════════════════════════════════╣\n");
        white();
        printf("\t\t\t\t  Please load or create the students file first.\n");
        printf("\t\t\t\t  Use option 1 in the main menu (File loading / creation).\n");
        green();
        printf("\t\t\t\t╚════════════════════════════════════════════════════════════╝\n\n");
        white();
        system("pause");
        return 0;   // not ok
    }
    return 1;       // ok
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
                        printf("\t\t\t\t║            NO EXISTING FILES!          ║\n");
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
    clearScreen();
    if (!ensure_file_loaded(*F)) return;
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

    long cost = rech_idx(*F, *T1, id, &i, &j, &pl);    

    if (cost != -1) {                                  
        green();
        printf("\n\t\t\t\t╔════════════════════════════════════════════════════════╗\n");
        printf("\t\t\t\t║                 STUDENT FOUND                          ║\n");
        printf("\t\t\t\t╠════════════════════════════════════════════════════════╣\n");
        white();
        printf("\t\t\t\t Block : %ld\n", i);
        printf("\t\t\t\t Offset: %ld\n", j);
        printf("\t\t\t\t Cost  : %ld block reads\n\n", cost);   //  display cost
    } else {
        red();
        printf("\n\t\t\t\t╔════════════════════════════════════════════════════════╗\n");
        printf("\t\t\t\t║                 STUDENT NOT FOUND                      ║\n");
        printf("\t\t\t\t╚════════════════════════════════════════════════════════╝\n\n");
    }
    white();
    system("pause");
    break;
}
 case 2: { // Insert New Student with full validation
    student s;
    s.student_id = get_random_unique_id();
    clearScreen();

    if (s.student_id == -1) {
        red();
        printf("\n\t\t\t\t╔════════════════════════════════════════════════════════╗\n");
        printf("\t\t\t\t║           STUDENTS FILE FULL (8001 IDs USED)          ║\n");
        printf("\t\t\t\t╚════════════════════════════════════════════════════════╝\n\n");
        white();
        system("pause");
        break;
    }

    // Clear leftover newline from previous scanf, if any
    while (getchar() != '\n');

    // ======== HEADER ========
    cyan();
    printf("\n\t\t\t\t[ NEW STUDENT INSERTION ]\n");
    white();
    printf("\t\t\t\tGenerated ID: ");
    green();
    printf("%d\n", s.student_id);
    white();

    // ======== NAMES ========
    printf("\n\t\t\t\tEnter Last Name: ");
    fgets(s.family_name, 31, stdin);
    s.family_name[strcspn(s.family_name, "\n")] = '\0';

    printf("\t\t\t\tEnter First Name: ");
    fgets(s.first_name, 31, stdin);
    s.first_name[strcspn(s.first_name, "\n")] = '\0';

    // ======== BIRTH DATE (YYYY-MM-DD, 2003–2008) ========
    printf("\t\t\t\tEnter Birth Date (YYYY-MM-DD, 2003–2008): ");
    fgets(s.date_birth, 11, stdin);
    s.date_birth[strcspn(s.date_birth, "\n")] = '\0';

    while (!is_valid_date_yyyy_mm_dd(s.date_birth)) {
        red();
        printf("\t\t\t\tInvalid date. Must be YYYY-MM-DD with year in [2003–2008].\n");
        white();
        printf("\t\t\t\tRe-enter Birth Date: ");
        fgets(s.date_birth, 11, stdin);
        s.date_birth[strcspn(s.date_birth, "\n")] = '\0';
    }

    // ======== WILAYA (1–58) ========
    int wly;
    printf("\t\t\t\tEnter Birth Wilaya number [1–58]: ");
    scanf("%d", &wly);
    while (wly < 1 || wly > 58) {
        red();
        printf("\t\t\t\tInvalid wilaya. Enter a number between 1 and 58: ");
        white();
        scanf("%d", &wly);
    }
    strcpy(s.wilaya_birth, wilayas[wly]);

    // ======== GENDER (1/2) ========
    printf("\t\t\t\tGender (1 = Male, 2 = Female): ");
    scanf("%d", &s.gender);
    while (s.gender != 1 && s.gender != 2) {
        red();
        printf("\t\t\t\tInvalid gender. Enter 1 for Male, 2 for Female: ");
        white();
        scanf("%d", &s.gender);
    }

    while (getchar() != '\n'); // clear buffer

    // ======== BLOOD TYPE ========
    char bt_input[8];
    printf("\t\t\t\tBlood Type (O+/A+/B+/O-/A-/AB+/B-/AB-): ");
    fgets(bt_input, sizeof(bt_input), stdin);
    bt_input[strcspn(bt_input, "\n")] = '\0';

    char bt_tmp[8];
    strncpy(bt_tmp, bt_input, sizeof(bt_tmp) - 1);
    bt_tmp[sizeof(bt_tmp) - 1] = '\0';
    str_to_lower(bt_tmp);

    int ok_bt = 0;
    for (int k = 1; k <= 8; ++k) {
        if (strcmp(bt_tmp, blood_types_1[k]) == 0) {
            ok_bt = 1;
            break;
        }
    }
    while (!ok_bt) {
        red();
        printf("\t\t\t\tInvalid blood type. Allowed: O+/A+/B+/O-/A-/AB+/B-/AB-\n");
        white();
        printf("\t\t\t\tRe-enter Blood Type: ");
        fgets(bt_input, sizeof(bt_input), stdin);
        bt_input[strcspn(bt_input, "\n")] = '\0';
        strncpy(bt_tmp, bt_input, sizeof(bt_tmp) - 1);
        bt_tmp[sizeof(bt_tmp) - 1] = '\0';
        str_to_lower(bt_tmp);
        ok_bt = 0;
        for (int k = 1; k <= 8; ++k) {
            if (strcmp(bt_tmp, blood_types_1[k]) == 0) {
                ok_bt = 1;
                break;
            }
        }
    }
    strncpy(s.blood_type, bt_input, sizeof(s.blood_type) - 1);
    s.blood_type[sizeof(s.blood_type) - 1] = '\0';

    // ======== YEAR STUDY (1CP/2CP/1CS/2CS/3CS) ========
    char ys_input[8];
    printf("\t\t\t\tYear Study (1CP/2CP/1CS/2CS/3CS): ");
    fgets(ys_input, sizeof(ys_input), stdin);
    ys_input[strcspn(ys_input, "\n")] = '\0';

    char ys_tmp[8];
    strncpy(ys_tmp, ys_input, sizeof(ys_tmp) - 1);
    ys_tmp[sizeof(ys_tmp) - 1] = '\0';
    str_to_lower(ys_tmp);

    int ok_year = 0, ys_index = -1; // 1..5 => 1cp..3cs
    for (int k = 1; k <= 5; ++k) {
        if (strcmp(ys_tmp, study_years[k]) == 0) {
            ok_year = 1;
            ys_index = k;
            break;
        }
    }
    while (!ok_year) {
        red();
        printf("\t\t\t\tInvalid year. Allowed: 1CP/2CP/1CS/2CS/3CS\n");
        white();
        printf("\t\t\t\tRe-enter Year Study: ");
        fgets(ys_input, sizeof(ys_input), stdin);
        ys_input[strcspn(ys_input, "\n")] = '\0';

        strncpy(ys_tmp, ys_input, sizeof(ys_tmp) - 1);
        ys_tmp[sizeof(ys_tmp) - 1] = '\0';
        str_to_lower(ys_tmp);

        ok_year = 0; ys_index = -1;
        for (int k = 1; k <= 5; ++k) {
            if (strcmp(ys_tmp, study_years[k]) == 0) {
                ok_year = 1;
                ys_index = k;
                break;
            }
        }
    }
    strncpy(s.year_study, ys_input, sizeof(s.year_study) - 1);
    s.year_study[sizeof(s.year_study) - 1] = '\0';

    // ======== SPECIALITY (linked to year) ========
    if (ys_index == 1 || ys_index == 2) {
        // 1CP or 2CP -> Integrated Preparatory Classes (long form)
        strcpy(s.speciality, fixed_speciality[1]); // "Integrated Preparatory Classes"
    } else if (ys_index == 3) {
        // 1CS -> Common Core
        strcpy(s.speciality, fixed_speciality[3]); // "Common Core"
    } else {
        // 2CS or 3CS -> ask and validate CS speciality
        char spec_input[50];
        int valid_spec = 0;
        while (!valid_spec) {
            printf("\t\t\t\tChoose Speciality (SIT/SIQ/SIL/SID): ");
            fgets(spec_input, sizeof(spec_input), stdin);
            spec_input[strcspn(spec_input, "\n")] = '\0';

            char spec_tmp[32];
            strncpy(spec_tmp, spec_input, sizeof(spec_tmp) - 1);
            spec_tmp[sizeof(spec_tmp) - 1] = '\0';
            str_to_lower(spec_tmp);

            int chosen_idx = -1;
            for (int k = 1; k <= 4; ++k) {
                if (strcmp(spec_tmp, cs_speciality_1[k]) == 0) {
                    chosen_idx = k;
                    valid_spec = 1;
                    break;
                }
            }

            if (!valid_spec) {
                red();
                printf("\t\t\t\tInvalid speciality. Allowed: SIT, SIQ, SIL, SID.\n");
                white();
            } else {
                // store LONG display string
                strncpy(s.speciality, cs_speciality[chosen_idx],
                        sizeof(s.speciality) - 1);
                s.speciality[sizeof(s.speciality) - 1] = '\0';
            }
        }
    }

    // ======== RESIDENT (0/1) ========
    int res;
    printf("\t\t\t\tResident (1 = Yes, 0 = No): ");
    scanf("%d", &res);
    while (res != 0 && res != 1) {
        red();
        printf("\t\t\t\tInvalid choice. Enter 1 for Yes, 0 for No: ");
        white();
        scanf("%d", &res);
    }
    s.resident_uc = (res == 1);

    // ======== INSERT INTO FILE/INDEX ========
    long cost = ins_student(*F, T1, s);
    clearScreen();

    if (cost == -1) {
        red();
        printf("\n\t\t\t\t╔════════════════════════════════════════════════════════╗\n");
        printf("\t\t\t\t║                 STUDENT ALREADY EXISTS                ║\n");
        printf("\t\t\t\t╚════════════════════════════════════════════════════════╝\n\n");
        white();
        printf("\t\t\t\tYou can modify this student via option 4 (Modify).\n\n");
    } else {
        green();
printf("\n\t\t\t\t╔══════════════════════════════════════════════════════════════════════╗\n");
printf("\t\t\t\t║                          STUDENT INSERTED                            ║\n");
printf("\t\t\t\t╠══════════════════════════════════════════════════════════════════════╣\n");
printf("\t\t\t\t║  ID    : %-56d    ║\n", s.student_id);
printf("\t\t\t\t║  Name  : %-56s    ║\n", ""); 
printf("\t\t\t\t║          %-1s %-50s      ║\n", s.family_name, s.first_name);
printf("\t\t\t\t║  Year  : %-56s    ║\n", s.year_study);
printf("\t\t\t\t║  Spec  : %-56s    ║\n", s.speciality);
printf("\t\t\t\t║  Cost  : %-56ld    ║\n", cost);  
printf("\t\t\t\t╚══════════════════════════════════════════════════════════════════════╝\n\n");
white();
    }

    system("pause");
    break;
}


                case 3: {
    int id;
    int scan_ok = 0;

    clearScreen();
    cyan();
    printf("\n\t\t\t\t[ DELETE STUDENT ]\n\n");
    white();

    // --- ID input with validation ---
    while (!scan_ok) {
        printf("\t\t\t\tEnter Student ID to delete: ");
        if (scanf("%d", &id) != 1) {
            // invalid non-numeric input
            red();
            printf("\t\t\t\tInvalid input. Please enter a numeric ID.\n");
            white();
            // clear stdin
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
        } else if (id <= 0) {
            red();
            printf("\t\t\t\tInvalid ID. It must be a positive integer.\n");
            white();
        } else {
            scan_ok = 1;
        }
    }

    // clear leftover newline
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);

    // --- perform deletion ---
    cost = del_student(*F, T1, id);
    clearScreen();

    if (cost == -1) {
        red();
        printf("\n\t\t\t\t╔════════════════════════════════════════════════════════╗\n");
        printf("\t\t\t\t║                     STUDENT NOT FOUND                  ║\n");
        printf("\t\t\t\t╚════════════════════════════════════════════════════════╝\n\n");
        white();
        printf("\t\t\t\tNo record with ID %d exists in the file.\n\n", id);
    } else {
        green();
printf("\n\t\t\t\t╔══════════════════════════════════════════════════════════════════════╗\n");
printf("\t\t\t\t║                           STUDENT DELETED                            ║\n");
printf("\t\t\t\t╠══════════════════════════════════════════════════════════════════════╣\n");
printf("\t\t\t\t║  Deleted ID              : %-36d      ║\n", id);
printf("\t\t\t\t║  Cost of deletion (C35)  : %-36ld      ║\n", cost);
printf("\t\t\t\t╚══════════════════════════════════════════════════════════════════════╝\n\n");
white();
    }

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
                    printf("\t\t\t\t║                  STUDENT MODIFIED                      ║\n");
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
    clearScreen();
    if (!ensure_file_loaded(F)) return;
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
                    printf("\t\t\t\t║                   OPERATION C41 RESULT                 ║\n");
                    printf("\t\t\t\t╚════════════════════════════════════════════════════════╝\n\n");
                    printf("\t\t\t\tCost: %ld block reads\n\n", cost);
                    white();
                    system("pause");
                    break;

                case 2:
                    cost = query_4_2(F);
                    green();
                    printf("\n\t\t\t\t╔════════════════════════════════════════════════════════╗\n");
                    printf("\t\t\t\t║                   OPERATION C42 RESULT                 ║\n");
                    printf("\t\t\t\t╚════════════════════════════════════════════════════════╝\n\n");
                    printf("\t\t\t\tCost: %ld block reads\n\n", cost);
                    white();
                    system("pause");
                    break;

                case 3:
                    cost = query_4_3(F);
                    green();
                    printf("\n\t\t\t\t╔════════════════════════════════════════════════════════╗\n");
                    printf("\t\t\t\t║                   OPERATION C43 RESULT                 ║\n");
                    printf("\t\t\t\t╚════════════════════════════════════════════════════════╝\n\n");
                    printf("\t\t\t\tCost: %ld block reads\n\n", cost);
                    white();
                    system("pause");
                    break;

                case 4:
                    cost = query_4_4(F);
                    green();
                    printf("\n\t\t\t\t╔════════════════════════════════════════════════════════╗\n");
                    printf("\t\t\t\t║                   OPERATION C44 RESULT                 ║\n");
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
    clearScreen();
    if (!ensure_file_loaded(F)) return;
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
    clearScreen();
    if (!ensure_file_loaded(F)) return;
    int choice = 1;
    const int maxChoice = 6;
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
    case 1: { // LnOF header
        clearScreen();
        green();
        printf("\n\t\t\t\t╔════════════════════════════════════════════════════════════╗\n");
        printf("\t\t\t\t║                    LnOF FILE HEADER (STUDENTSESI)          ║\n");
        printf("\t\t\t\t╚════════════════════════════════════════════════════════════╝\n\n");
        white();
        printf("\t\t\t\tHead block : %ld\n", getHeader(F, "head"));
        printf("\t\t\t\tTail block : %ld\n", getHeader(F, "tail"));
        printf("\t\t\t\tBlocks     : %ld\n\n", getHeader(F, "nblk"));
        dark_gray();
        printf("\t\t\t\tPress any key to return to the utility menu.\n");
        white();
        _getch();
        break;
    }

    case 2: { // one LnOF block
        long blk;
        clearScreen();
        yellow();
        printf("\n\t\t\t\t╔════════════════════════════════════════════════════════════╗\n");
        printf("\t\t\t\t║                   DISPLAY ONE LnOF BLOCK                   ║\n");
        printf("\t\t\t\t╚════════════════════════════════════════════════════════════╝\n\n");
        white();
        printf("\t\t\t\tEnter LnOF block number to display: ");
        scanf("%ld", &blk);
        clearScreen();
        long tail = getHeader(F, "tail");
if (blk < 1 || blk > tail) {
    red();
    printf("Invalid block. Valid range: 1..%ld\n", tail);
    white();
} else {
    LnOF_print_block( F, blk);
}
        dark_gray();
        printf("\n\t\t\t\tPress any key to return to the utility menu.\n");
        white();
        _getch();
        break;
    }

    case 3: { // entire LnOF file
        clearScreen();
        long tail = getHeader(F, "tail");
        green();
        printf("\n\t\t\t\t╔════════════════════════════════════════════════════════════╗\n");
        printf("\t\t\t\t║                  ENTIRE LnOF FILE CONTENT                  ║\n");
        printf("\t\t\t\t╚════════════════════════════════════════════════════════════╝\n\n");
        white();
        for (long i = 1; i <= tail; ++i) {
            LnOF_print_block(F, i);
        }
        dark_gray();
        printf("\n\t\t\t\tPress any key to return to the utility menu.\n");
        white();
        _getch();
        break;
    }

   case 4: { // one LOF block
    clearScreen();
    yellow();
    printf("\n\t\t\t\t╔════════════════════════════════════════════════════════════╗\n");
    printf("\t\t\t\t║               DISPLAY ONE LOF (CP FILE) BLOCK             ║\n");
    printf("\t\t\t\t╚════════════════════════════════════════════════════════════╝\n\n");
    white();

    Lof_std *CF = NULL;
    Lof_open(&CF, "STUDENTSCP.BIN", 'E');   // open existing CP file
    if (!CF) {
        red();
        printf("\t\t\t\t╔════════════════════════════════════════════════════════════╗\n");
        printf("\t\t\t\t║            CP FILE STUDENTSCP.BIN NOT FOUND               ║\n");
        printf("\t\t\t\t╚════════════════════════════════════════════════════════════╝\n\n");
        dark_gray();
        printf("\t\t\t\tCreate the CP file first using menu option 4 (CP FILE CREATION).\n");
        printf("\t\t\t\tPress any key to return to the utility menu.\n");
        white();
        _getch();
        break;
    }

    long blk;
    printf("\t\t\t\tEnter LOF block number to display: ");
    scanf("%ld", &blk);
    clearScreen();
    Lof_print_block(CF, blk);
    Lof_close(CF);

    dark_gray();
    printf("\n\t\t\t\tPress any key to return to the utility menu.\n");
    white();
    _getch();
    break;
}


    case 5: { // entire LOF file
        clearScreen();
        green();
        printf("\n\t\t\t\t╔════════════════════════════════════════════════════════════╗\n");
        printf("\t\t\t\t║               ENTIRE LOF (CP STUDENTS) FILE                ║\n");
        printf("\t\t\t\t╚════════════════════════════════════════════════════════════╝\n\n");
        white();

        Lof_std *CF = NULL;
        Lof_open(&CF, "STUDENTSCP.BIN", 'E');
        if (!CF) {
            red();
            printf("\t\t\t\tCP file STUDENTSCP.BIN not found.\n\n");
            white();
            dark_gray();
            printf("\t\t\t\tPress any key to return to the utility menu.\n");
            white();
            _getch();
            break;
        }

        long nblk = CF->h.nblk;
        for (long i = 1; i <= nblk; ++i) {
            Lof_print_block(CF, i);
        }
        Lof_close(CF);

        dark_gray();
        printf("\n\t\t\t\tPress any key to return to the utility menu.\n");
        white();
        _getch();
        break;
    }

    case 6:
        return;
}

        }
    } while (1);
}
