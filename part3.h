//
// Created by Musne on 12/30/2025.
//

#ifndef PART3_H
#define PART3_H
#include "part2.h"

/**** ****************************************** ****/
/**** Functions of TP part3                      ****/
/**** ****************************************** ****/

long save_index_to_TOF(idx_table T1, idx_TOF **F);
long load_TOF_to_index(idx_TOF *F, idx_table *T1);
long rech_idx(LnOF_std *F, idx_table t, int key, long *i, long *j, long *pl);// pl where its found or where its placed
long ins_student(LnOF_std *F, idx_table *T1, student s);// returns -1 if already existing
long del_student(LnOF_std *F, idx_table *T1, int key);//returns -1 if not found
long modify_student_info(LnOF_std *F, idx_table T1, int key, int choice); //modifies anything about the student

#endif //PART3_H