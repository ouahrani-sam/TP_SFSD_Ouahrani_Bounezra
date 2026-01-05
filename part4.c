//
// Created by Musne on 12/30/2025.
//

#include "part4.h"
#include "menu.h"

void str_to_lower(char *s) {
    if (!s) return;
    for (int i = 0; s[i]; i++) {
        s[i] = tolower((unsigned char)s[i]);
    }
}

int count_logical_ops(const char *input) {
    if (!input || !*input) return -1;

    char buf[256];
    strncpy(buf, input, sizeof(buf) - 1);
    buf[sizeof(buf)-1] = '\0';
    str_to_lower(buf);

    int ops = 0;
    char *token = strtok(buf, " ");
    int expect_condition = 1;

    while (token) {
        if (strcmp(token, "and") == 0 || strcmp(token, "or") == 0) {
            if (expect_condition) return -1;
            ops++;
            expect_condition = 1;
        } else if (strcmp(token, "not") == 0) {
            // "not" is part of a condition
        } else {
            if (!expect_condition) return -1;
            expect_condition = 0;
        }
        token = strtok(NULL, " ");
    }

    if (expect_condition) return -1;

    if (ops == 0) return 0;
    else if (ops == 1) return 1;
    else return 2;
}

Bitmap bitmap_from_condition(const char *cond) {
    if (!cond) return createBitmap(0);
    if (strcmp(cond, "resident") == 0)
        return bitmapClone(&g_resident_idx.resident);
    if (strcmp(cond, "male") == 0)
        return bitmapClone(&g_gender_idx.male);
    if (strcmp(cond, "female") == 0)
        return bitmapNOT(&g_gender_idx.male);

    int bt = getBloodTypeIndex(cond);
    if (bt != -1)
        return bitmapClone(&g_blood_type_idx.bitmaps[bt]);

    int ys = getYearStudyIndex(cond);
    if (ys != -1)
        return bitmapClone(&g_year_study_idx.bitmaps[ys]);

    int sp = getSpecialityIndex(cond);
    if (sp != -1)
        return bitmapClone(&g_speciality_idx.bitmaps[sp]);

    return createBitmap(0);
}

Bitmap getBitmap(char *s) {
    Bitmap invalid = createBitmap(0);
    if (!s) return invalid;
    str_to_lower(s);
    int ops = count_logical_ops(s);
    if (ops == -1 || ops > 1) return invalid;

    char *token = strtok(s, " ");
    int not1 = 0, not2 = 0;
    char *op = NULL;

    if (strcmp(token, "not") == 0) {
        not1 = 1;
        token = strtok(NULL, " ");
        if (!token) return invalid;
    }
    Bitmap bm1 = bitmap_from_condition(token);
    if (!bm1.data) return invalid;
    if (not1) {
        Bitmap tmp = bitmapNOT(&bm1);
        freeBitmap(&bm1);
        bm1 = tmp;
    }
    if (ops == 0)
        return bm1;

    op = strtok(NULL, " ");
    if (!op) { freeBitmap(&bm1); return invalid; }

    token = strtok(NULL, " ");
    if (!token) { freeBitmap(&bm1); return invalid; }

    if (strcmp(token, "not") == 0) {
        not2 = 1;
        token = strtok(NULL, " ");
        if (!token) { freeBitmap(&bm1); return invalid; }
    }
    Bitmap bm2 = bitmap_from_condition(token);
    if (!bm2.data) { freeBitmap(&bm1); return invalid; }

    if (not2) {
        Bitmap tmp = bitmapNOT(&bm2);
        freeBitmap(&bm2);
        bm2 = tmp;
    }

    Bitmap result;
    if (strcmp(op, "and") == 0)
        result = bitmapAND(&bm1, &bm2);
    else if (strcmp(op, "or") == 0)
        result = bitmapOR(&bm1, &bm2);
    else
        result = invalid;
    freeBitmap(&bm1);
    freeBitmap(&bm2);
    return result;
}

// FIXED: Helper function to read limited input (blocks excess characters)
void read_limited_input(char *buffer, int max_len) {
    int i = 0;
    int ch;
    while (1) {
        ch = _getch();

        if (ch == 13) { // ENTER
            printf("\n");  // move to next line
            break;
        }
        else if (ch == 8) { // BACKSPACE
            if (i > 0) {
                i--;
                printf("\b \b"); // erase character from console
            }
        }
        else if (ch >= 32 && ch <= 126) { // printable characters INCLUDING space
            if (i < max_len - 1) {
                buffer[i++] = (char)ch;
                printf("%c", ch);
            }
        }
        // ignore other control characters
    }
    buffer[i] = '\0';
}


// FIXED: Query 4.1 - Added input validation & return option
long query_4_1(LnOF_std *F) {
    char input[4];
    LnOF_blk buf;
    student temp;
    long C41 = 0;

    printf("\nPlease Enter The Blood Type Needed: ");
    read_limited_input(input, 4);  // FIXED: Limits to 3 chars

    int bt_idx = getBloodTypeIndex(input);
    while (bt_idx == -1) {
        red();
        printf("Invalid blood type! ");
        white();
        printf("Press ESC to Return to Main Menu, Any Other Key to Try Again: ");
        int ch = _getch();
        if (ch == 27) {  // FIXED: ESC returns to menu
            printf("\nReturning to Menu...\n");
            return 0;
        }
        printf("Please Enter The Blood Type Needed: \n");
        read_limited_input(input, 4);
        bt_idx = getBloodTypeIndex(input);
    }

    Bitmap bm1 = g_blood_type_idx.bitmaps[bt_idx];
    Bitmap bm2 = g_resident_idx.resident;
    Bitmap res = bitmapAND(&bm1, &bm2);

    printf("\n");
    print_student_table_header();
    int current_block = -1;

    for (int byte_i = 0; byte_i < res.num_bytes; byte_i++) {
        if (res.data[byte_i] == 0) continue;

        for (int bit_j = 0; bit_j < 8; bit_j++) {
            int pos = byte_i * 8 + bit_j;
            if (getBit(&res, pos)) {
                int block_num = (pos / MAXTAB) + 1;
                int off = pos % MAXTAB;

                if (block_num != current_block) {
                    LnOF_readBlock(F, block_num, &buf);
                    C41++;
                    current_block = block_num;
                }
                temp = buf.tab[off];
                display_student(temp, block_num, off);
            }
        }
    }
    printf("\n");
    freeBitmap(&res);
    return C41;
}

// FIXED: Query 4.2 - Added input validation & return option
long query_4_2(LnOF_std *F) {
    char input[4];
    long C42 = 0;
    LnOF_blk buf;
    student temp;

    printf("\nPlease enter the specialty (max 3 chars): ");
    read_limited_input(input, 4);  // FIXED: Limits to 3 chars

    int spec_idx = getSpeciality_input(input);
    while (spec_idx == -1) {
        red();
        printf("Invalid speciality! ");
        white();
        printf("Press ESC to Return to Main Menu, Any Other Key to Try Again: ");        int ch = _getch();
        if (ch == 27) {  // FIXED: ESC returns to menu
            printf("\nReturning to menu...\n");
            getch();
            return 0;
        }
        printf("\n");
        read_limited_input(input, 4);
        spec_idx = getSpecialityIndex(input);
    }

    Bitmap res = g_speciality_idx.bitmaps[spec_idx];
    printf("\n");
    print_student_table_header();
    int current_block = -1;

    for (int byte_i = 0; byte_i < res.num_bytes; byte_i++) {
        if (res.data[byte_i] == 0) continue;

        for (int bit_j = 0; bit_j < 8; bit_j++) {
            int pos = byte_i * 8 + bit_j;
            if (getBit(&res, pos)) {
                int block_num = (pos / MAXTAB) + 1;
                int off = pos % MAXTAB;

                if (block_num != current_block) {
                    LnOF_readBlock(F, block_num, &buf);
                    C42++;
                    current_block = block_num;
                }
                temp = buf.tab[off];
                display_student(temp, block_num, off);
            }
        }
    }
    printf("\n");

    return C42;
}

// FIXED: Query 4.3 - Added input validation & return option
long query_4_3(LnOF_std *F) {
    long C43 = 0;
    LnOF_blk buf;
    int yr1 = 0, yr2 = 0, i1 = 0, i2 = 0;

    while (1) {
        printf("\nPlease enter the first year (2003-2008): ");
        if (scanf("%d", &yr1) != 1) {
            while (getchar() != '\n');  // Clear input buffer
            red();
            printf("Invalid input! ");
            white();
            continue;
        }

        printf("Please enter the second year (2003-2008): ");
        if (scanf("%d", &yr2) != 1) {
            while (getchar() != '\n');
            red();
            printf("Invalid input! ");
            white();
            continue;
        }

        i1 = getBirthYearIndex(yr1);
        i2 = getBirthYearIndex(yr2);

        if (i1 == -1 && i2 == -1) {
            red();
            printf("Invalid year(s) entered. ");
            white();
            printf("Press ESC to Return to Main Menu, Any Other Key to Try Again: ");
            int ch = _getch();
            if (ch == 27) {  // FIXED: ESC returns to menu
                printf("\nReturning to menu...\n");
                return 0;
            }
            printf("\n");
            continue;
        }

        if (yr1 <= 2005 && yr2 <= 2005) {
            red();
            printf("At least one year must be greater than 2005. ");
            white();
            printf("Try again.\n\n");
            continue;
        }

        if (yr1 <= 2005) yr1 = 2006;
        if (yr2 <= 2005) yr2 = 2006;

        if (yr2 < yr1) {
            int temp = yr1;
            yr1 = yr2;
            yr2 = temp;
        }

        i1 = getBirthYearIndex(yr1);
        i2 = getBirthYearIndex(yr2);
        break;
    }

    Bitmap res = bitmapClone(&g_birth_year_idx.bitmaps[i1]);  // FIXED: Clone to avoid freeing original
    for (int idx = i1 + 1; idx <= i2; idx++) {
        Bitmap bm = g_birth_year_idx.bitmaps[idx];
        Bitmap temp = bitmapOR(&res, &bm);
        freeBitmap(&res);
        res = temp;
    }

    printf("\n");
    print_student_table_header();
    int current_block = -1;
    student temp_student;

    for (int byte_i = 0; byte_i < res.num_bytes; byte_i++) {
        if (res.data[byte_i] == 0) continue;

        for (int bit_j = 0; bit_j < 8; bit_j++) {
            int pos = byte_i * 8 + bit_j;
            if (getBit(&res, pos)) {
                int block_num = (pos / MAXTAB) + 1;
                int off = pos % MAXTAB;

                if (block_num != current_block) {
                    LnOF_readBlock(F, block_num, &buf);
                    C43++;
                    current_block = block_num;
                }
                temp_student = buf.tab[off];
                display_student(temp_student, block_num, off);
            }
        }
    }

    freeBitmap(&res);
    return C43;
    printf("\n");
}

// FIXED: Query 4.4 - Added input validation & return option
long query_4_4(LnOF_std *F) {
    long C44 = 0;
    LnOF_blk buf;
    char input[4];

    printf("\nPlease enter the study year (max 3 chars): ");
    read_limited_input(input, 4);  // FIXED: Limits to 3 chars

    int ys_idx = getYearStudyIndex(input);
    while (ys_idx == -1) {
        red();
        printf("Invalid study year! ");
        white();
        printf("Try again (or press ESC to return): ");

        int ch = _getch();
        if (ch == 27) {  // FIXED: ESC returns to menu
            printf("\nReturning to menu...\n");
            return 0;
        }
        printf("\n");
        read_limited_input(input, 4);
        ys_idx = getYearStudyIndex(input);
    }

    Bitmap res = g_year_study_idx.bitmaps[ys_idx];
    printf("\n");
    print_student_table_header();
    int current_block = -1;
    student temp;

    for (int byte_i = 0; byte_i < res.num_bytes; byte_i++) {
        if (res.data[byte_i] == 0) continue;

        for (int bit_j = 0; bit_j < 8; bit_j++) {
            int pos = byte_i * 8 + bit_j;
            if (getBit(&res, pos)) {
                int block_num = (pos / MAXTAB) + 1;
                int off = pos % MAXTAB;

                if (block_num != current_block) {
                    LnOF_readBlock(F, block_num, &buf);
                    C44++;
                    current_block = block_num;
                }
                temp = buf.tab[off];
                display_student(temp, block_num, off);
            }
        }
    }
    printf("\n");
    return C44;
}