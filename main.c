#include "menu.h"

int main(void) {
    srand(time(NULL));

    welcome();

    LnOF_std *F = NULL;
    idx_table T1 = {NULL, 0};

    int choice = 1;
    const int maxChoice = 5;

    do {
        clearScreen();
        displayMainMenu(choice);
        int arrow = getMenuChoice();

        if (arrow == -1) choice = (choice - 2 + maxChoice) % maxChoice + 1;
        else if (arrow == 1) choice = choice % maxChoice + 1;
        else if (arrow == 2 || (arrow == 0 && choice == 5)) {
            yellow();
            printf("\n\nAre you sure you want to exit? (1=Yes, other=No): ");
            int confirm;
            scanf("%d", &confirm);
            if (confirm == 1) {
                if (F) LnOF_close(F);
                if (T1.tab) free(T1.tab);
                free_bitmaps(&g_blood_type_idx, &g_resident_idx, &g_gender_idx,
                            &g_year_study_idx, &g_speciality_idx, &g_birth_year_idx);
                green();
                printf("\nThank you for using the system!\n");
                white();
                return 0;
            }
        }
        else if (arrow == 0) {
            switch (choice) {
                case 1: handlePart2(&F, &T1); break;
                case 2: handlePart3(&F, &T1); break;
                case 3: handlePart4(F); break;
                case 4: handleUtility(F); break;
                case 5: break;
            }
        }
    } while (1);

    return 0;
}