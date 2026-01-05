#include "menu.h"

int main(void) {
    srand(time(NULL));

    welcome();

    LnOF_std *F = NULL;
    idx_table T1 = {NULL, 0};

    int choice = 1;
    const int maxChoice = 6;

    do {
        clearScreen();
        displayMainMenu(choice);
        int arrow = getMenuChoice();

        if (arrow == -1)
            choice = (choice - 2 + maxChoice) % maxChoice + 1;
        else if (arrow == 1)
            choice = choice % maxChoice + 1;
        else if (arrow == 2 || (arrow == 0 && choice == 6)) {
            yellow();
printf("\n\n\t\t\t\t╔════════════════════════════════════════════════════════════╗\n");
printf("\t\t\t\t║                      EXIT CONFIRMATION                     ║\n");
printf("\t\t\t\t╚════════════════════════════════════════════════════════════╝\n\n");
white();

printf("\t\t\t\tAre you sure you want to exit? (1 = Yes, other = No): ");
int confirm;
scanf("%d", &confirm);

if (confirm == 1) {
    if (F) LnOF_close(F);
    clearScreen();

    green();
    printf("\n\t\t\t\t╔════════════════════════════════════════════════════════════╗\n");
    printf("\t\t\t\t║                         FILE CLOSED                        ║\n");
    printf("\t\t\t\t╠════════════════════════════════════════════════════════════╣\n");
    white();

    idx_TOF *idxf;
    long cost1 = 0, cost2 = 0;

    if (T1.tab) {
        cost1 = save_index_to_TOF(T1, &idxf);
        cost2 = save_bitmaps_to_files(&g_blood_type_idx, &g_resident_idx, &g_gender_idx,
                                      &g_year_study_idx, &g_speciality_idx, &g_birth_year_idx);

        free(T1.tab);
        free_bitmaps(&g_blood_type_idx, &g_resident_idx, &g_gender_idx,
                     &g_year_study_idx, &g_speciality_idx, &g_birth_year_idx);

        gray();
        printf("\t\t\t\t  Indexes saved successfully.\n");
        printf("\t\t\t\t  Primary index saving cost : %ld block accesses.\n", cost1);
        printf("\t\t\t\t  Bitmap indexes saving cost: %ld block accesses.\n", cost2);
        white();
    } else {
        gray();
        printf("\t\t\t\t  No indexes to save (index table is empty).\n");
        white();
    }

    green();
    printf("\t\t\t\t╚════════════════════════════════════════════════════════════╝\n\n");
    white();

    dark_gray();
    printf("\t\t\t\tPress any key to terminate the program.\n");
    white();
                _getch();
                return 0;
            }
        }
        else if (arrow == 0) {
            switch (choice) {
                case 1: handlePart2(&F, &T1); break;
                case 2: handlePart3(&F, &T1); break;
                case 3: handlePart4(F); break;
                case 4: handlePart5(F); break;
                case 5: handleUtility(F); break;
                case 6: break;
            }
        }
    } while (1);

    return 0;
}
