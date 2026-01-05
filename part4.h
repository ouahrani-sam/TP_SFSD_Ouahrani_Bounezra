//
// Created by Musne on 12/30/2025.
//

#ifndef PART4_H
#define PART4_H

#include "part3.h"
#include "file_structures.h"
void read_limited_input(char *buffer, int max_len);

long query_4_1(LnOF_std *F);
long query_4_2(LnOF_std *F);
long query_4_3(LnOF_std *F);
long query_4_4(LnOF_std *F);

/**** ****************************************** ****/
/**** Extra functions                            ****/
/**** ****************************************** ****/

int count_logical_ops(const char *input);
Bitmap bitmap_from_condition(const char *cond);
Bitmap getBitmap(char *s);
#endif //PART4_H