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

