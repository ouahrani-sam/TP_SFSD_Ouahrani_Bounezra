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

Bitmap * getBitmap(char *s) {
    if (!s) return NULL;
    str_to_lower(s);
    int ops = count_logical_ops(s);
    if (ops == -1) return NULL;
    if (ops == 0) {

    }



}

