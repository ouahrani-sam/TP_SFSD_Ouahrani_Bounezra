
#include "part4.h"

LnOF_blk *buf;

int main(void) {
    srand(time(NULL));
    long n=40;
    LnOF_std *F;
    idx_table T1;
    long C2= create_students_file(&F, &T1, "students_esi.bin",n);
    LnOF_print_block(F, C2);
    printf("\n\n\n");
    for (int a = 0; a < 8; ++a) {
        query_4_1(F);
    }
}