#include <time.h>

#include "part3.h"

LnOF_blk *buf;

int main(void) {
    srand(time(NULL));
    long n=8000;
    LnOF_std *F;
    idx_table T1;
    long C2= create_students_file(&F, &T1, "students_esi.bin",n);
    printf("%ld\n",C2);
    printf("\n\n\n");
    LnOF_print_block(F,1);

    for (int i=0; i< 5; i++) {
        printf("%d      ",g_resident_idx.resident_yes.data[i]);
    }

}