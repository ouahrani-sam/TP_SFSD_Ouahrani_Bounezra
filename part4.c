//
// Created by Musne on 12/30/2025.
//

#include "part4.h"




void str_to_lower(char *s) {
    if (!s) return;
    for (int i = 0; s[i]; i++) {
        s[i] = tolower((unsigned char)s[i]);
    }
}

int count_logical_ops(const char *input) {
    if (!input || !*input) return -1;

    // make a lowercase copy to avoid modifying original
    char buf[256];
    strncpy(buf, input, sizeof(buf) - 1);
    buf[sizeof(buf)-1] = '\0';
    str_to_lower(buf);

    int ops = 0;
    char *token = strtok(buf, " ");
    int expect_condition = 1; // first token should be condition or "not"

    while (token) {
        if (strcmp(token, "and") == 0 || strcmp(token, "or") == 0) {
            if (expect_condition) return -1; // operator comes before condition
            ops++;
            expect_condition = 1; // next token must be a condition
        } else if (strcmp(token, "not") == 0) {
            // "not" is part of a condition, do nothing
        } else {
            if (!expect_condition) return -1; // two conditions in a row
            expect_condition = 0; // next token must be operator
        }
        token = strtok(NULL, " ");
    }

    if (expect_condition) return -1; // ends with operator -> invalid

    if (ops == 0) return 0;
    else if (ops == 1) return 1;
    else return 2; // more than one logical operator
}

Bitmap bitmap_from_condition(const char *cond) {
    if (!cond) return createBitmap(0); // invalid bitmap
    if (strcmp(cond, "resident") == 0)
        return bitmapClone(&g_resident_idx.resident);
    if (strcmp(cond, "male") == 0)
        return bitmapClone(&g_gender_idx.male);
    if (strcmp(cond, "female") == 0)
        return bitmapNOT(&g_gender_idx.male);\



    int bt = getBloodTypeIndex(cond);
    if (bt != -1)
        return bitmapClone(&g_blood_type_idx.bitmaps[bt]);

    int ys = getYearStudyIndex(cond);
    if (ys != -1)
        return bitmapClone(&g_year_study_idx.bitmaps[ys]);
    int sp = getSpecialityIndex(cond);
    if (sp != -1)
        return bitmapClone(&g_speciality_idx.bitmaps[sp]);

    return createBitmap(0); // invalid
};

Bitmap getBitmap(char *s) {
    Bitmap invalid = createBitmap(0);
    if (!s) return invalid;

    str_to_lower(s);

    int ops = count_logical_ops(s);
    if (ops == -1 || ops > 1) return invalid;

    char *token = strtok(s, " ");
    int not1 = 0, not2 = 0;
    char *op = NULL;

    // ---- first condition ----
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
    //op
    op = strtok(NULL, " ");
    if (!op) { freeBitmap(&bm1); return invalid; }

    // ---- second condition ----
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

    //apply op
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


long query_4_1(LnOF_std *F) {
    char input[4];
    LnOF_blk buf;
    printf("Please enter the blood type needed:  ");
    scanf("%s", input);
    int i = getBloodTypeIndex(input);
    while (i == -1) {
        printf("\nPlease enter a valid blood type: ");
        scanf("%s", input);
        i = getBloodTypeIndex(input);
    }

    Bitmap bm1 = g_blood_type_idx.bitmaps[i];
    Bitmap bm2 = g_resident_idx.resident;
    Bitmap res = bitmapAND(&bm1, &bm2);

    int j, check = 0;
    i = 0;
    student temp;
    print_student_table_header();
    long C41 = 0;
    int current_block = -1;
    while (i < res.num_bytes) {
        if (res.data[i] != 0) {
            int position = i * 8;
            int block_num = (position / MAXTAB) + 1;

            if (block_num!=current_block) {
                LnOF_readBlock(F, block_num, &buf);
                C41++;
                current_block = block_num;
            }
            j = 0;
            int pos=i*8;
            while (j < 8) {
                check = getBit(&res, (i * 8 + j));
                if (check == 1) {
                    pos+=j;
                    int off = pos % MAXTAB;
                    temp = buf.tab[off];
                    display_student(temp, block_num, off);
                }
                j++;
            }
        }
        i++;
    }
    freeBitmap(&res);
    return C41;
}

long query_4_2(LnOF_std *F) {
    char input[4];
    long C42=0;
    LnOF_blk buf;
    printf("Please enter the specialty to search:  ");
    scanf("%s", input);
    int i = getSpecialityIndex(input);
    while (i == -1) {
        printf("\nPlease enter a valid speciality: ");
        scanf("%s", input);
        i = getSpecialityIndex(input);
    };
    Bitmap res = g_speciality_idx.bitmaps[i];
    int j, check = 0, can_read = 1;
    student temp;
    print_student_table_header();
    i = 0;
    int current_block = -1;
    while (i < res.num_bytes) {
        if (res.data[i] != 0) {
            int position = i * 8;
            int block_num = (position / MAXTAB) + 1;

            if (block_num!=current_block) {
                LnOF_readBlock(F, block_num, &buf);
                C42++;
                current_block = block_num;
            }
            j = 0;
            int pos = i * 8;
            while (j < 8) {
                check = getBit(&res, (i * 8 + j));
                if (check == 1) {
                    pos+=j;
                    int off = pos % MAXTAB;
                    temp = buf.tab[off];
                    display_student(temp, block_num, off);
                }
                j++;
            }
        }
        i++;
    }
    freeBitmap(&res);
    return C42;
}

long query_4_3(LnOF_std *F) {
    long C43=0;
    LnOF_blk buf;
    int yr1 = 0, yr2 = 0, i1=0, i2 = 0;

    while (1) {
        printf("Please enter the first year: ");
        scanf("%d", &yr1);
        printf("Please enter the second year: ");
        scanf("%d", &yr2);
        i1 = getBirthYearIndex(yr1);
         i2 = getBirthYearIndex(yr2);

        if (i1 == -1 || i2 == -1) {
            printf("Invalid year(s) entered. Please try again.\n\n");
            continue;
        }

        // Ensure at least one year is greater than 2005
        if (yr1 <= 2005 && yr2 <= 2005) {
            printf("At least one year must be greater than 2005. Please try again.\n\n");
            continue;
        }

        // Adjust the lower bound if necessary
        if (yr1 <= 2005) yr1 = 2006;
        if (yr2 <= 2005) yr2 = 2006;

        // Ensure yr1 <= yr2
        if (yr2 < yr1) {
            int temp = yr1;
            yr1 = yr2;
            yr2 = temp;
        }

        break;  // valid input
    }


    // Initialize result bitmap with the first year
    Bitmap res = g_birth_year_idx.bitmaps[i1];

    // OR with remaining years in the range (i1+1 to i2 inclusive)
    for (int idx = i1 + 1; idx <= i2; idx++) {
        Bitmap bm = g_birth_year_idx.bitmaps[idx];
        Bitmap temp = bitmapOR(&res, &bm);
        freeBitmap(&res);
        res = temp;
    }

    int i = 0, j;
    int current_block = -1;
    int check;
    student temp_student;
    print_student_table_header();

    while (i < res.num_bytes) {
        if (res.data[i] != 0) {
            int position = i * 8;
            int block_num = (position / MAXTAB) + 1;

            if (block_num != current_block) {
                LnOF_readBlock(F, block_num, &buf);
                C43++;
                current_block = block_num;
            }

            for (j = 0; j < 8; j++) {
                check = getBit(&res, position + j);
                int pos = i * 8;
                if (check == 1) {
                    pos+=j;
                    int off = pos % MAXTAB;
                    temp_student = buf.tab[off];
                    display_student(temp_student, block_num, off);
                }
            }
        }
        i++;
    }
    freeBitmap(&res);
    return C43;
}

long query_4_4(LnOF_std *F) {
    long C44=0;
    LnOF_blk buf;
    char input[4];
    printf("Please enter the study year: ");
    scanf("%s", input);
    printf("\n");
    int i=getYearStudyIndex(input);
    while (i==-1) {
        printf("Please enter a valid study year (1CP,2CP..): ");
        scanf("%s", input);
        printf("\n");
    };
    Bitmap res = g_speciality_idx.bitmaps[i];
    int j, check = 0;
    i = 0;
    student temp;
    print_student_table_header();
    int current_block = -1;
    while (i < res.num_bytes) {
        if (res.data[i] != 0) {
            int position = i * 8;
            int block_num = (position / MAXTAB) + 1;

            if (block_num!=current_block) {
                LnOF_readBlock(F, block_num, &buf);
                C44++;
                current_block = block_num;
            }
            j = 0;
            int pos=i*8;
            while (j < 8) {
                check = getBit(&res, (i * 8 + j));
                if (check == 1) {
                    pos+=j;
                    int off = pos % MAXTAB;
                    temp = buf.tab[off];
                    display_student(temp, block_num, off);
                }
                j++;
            }
        }
        i++;
    }
    freeBitmap(&res);
    return C44;
}


