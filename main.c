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
            printf("\n\n\t\t\t\t╔════════════════════════════════════════════════════════╗\n");
            printf("\t\t\t\t║                  EXIT CONFIRMATION                     ║\n");
            printf("\t\t\t\t╚════════════════════════════════════════════════════════╝\n\n");
            white();
            printf("\t\t\t\tAre you sure you want to exit? (1=Yes, other=No): ");
            int confirm;
            scanf("%d", &confirm);
            if (confirm == 1) {
                if (F) LnOF_close(F);
                clearScreen();
                green();
                printf("\n\t\t\t\t╔════════════════════════════════════════════════════════╗\n");
                printf("\t\t\t\t║                        FILE CLOSED                      ║\n");
                printf("\t\t\t\t╚════════════════════════════════════════════════════════╝\n\n");
                white();

                idx_TOF *idxf;
                long cost1, cost2;
                if (T1.tab) {
                    cost1 = save_index_to_TOF(T1, &idxf);
                    cost2 = save_bitmaps_to_files(&g_blood_type_idx, &g_resident_idx, &g_gender_idx,
                                                  &g_year_study_idx, &g_speciality_idx, &g_birth_year_idx);
                    free(T1.tab);
                    free_bitmaps(&g_blood_type_idx, &g_resident_idx, &g_gender_idx,
                                 &g_year_study_idx, &g_speciality_idx, &g_birth_year_idx);

                    printf("\t\t\t\tIndexes Saved Successfully!\n");
                    printf("\t\t\t\tPrimary Index Saving Cost  : %ld\n", cost1);
                    printf("\t\t\t\tBitmap (Secondary) Cost    : %ld\n\n", cost2);
                }

                green();
                printf("\t\t\t\t╚════════════════════════════════════════════════════════╝\n\n");
                white();
                printf("\t\t\t\tSee you another time! ");
                red();
                printf("Press Any Key to terminate... ");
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
