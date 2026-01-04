
#include "part4.h"
#include "part3.h"  
#include "part5.h"
//#include "part2.h"
LnOF_blk *buf;

int main(void) {
    srand(time(NULL));
    long n=1000;
    LnOF_std *F;
    idx_table T1;
    long C2= create_students_file(&F, &T1, "students_esi.bin",n);
    LnOF_print_block(F, C2);
    printf("\n\n\n");
    //LnOF_print_block(F,1);



// insert test 
if (T1.sz > 0) {
    student s;
    memset(&s, 0, sizeof(s)); 
    s.student_id = T1.tab[T1.sz - 1].key + 1; // unique id since we increment for now 

    strncpy(s.family_name, "ouahrani", sizeof(s.family_name)-1);
    strncpy(s.first_name,  "mustpha", sizeof(s.first_name)-1);
    strncpy(s.date_birth,  "2026-01-01", sizeof(s.date_birth)-1);
    strncpy(s.wilaya_birth,"Annaba", sizeof(s.wilaya_birth)-1);
    s.gender = 1;
    strncpy(s.blood_type, "A+", sizeof(s.blood_type)-1);
    strncpy(s.year_study, "2CP", sizeof(s.year_study)-1);
    strncpy(s.speciality, "Integrated Preparatory Classes", sizeof(s.speciality)-1);
    s.resident_uc = true;

    printf("\n--- Inserting test student (id=%d) ---\n", s.student_id);
    long rc = ins_student(F, &T1, s);
    printf("ins_student returned: %ld\n", rc);
    printf("Index size now: %ld\n", T1.sz);

    long bi, bj, bpl;
    rech_idx(T1, s.student_id, &bi, &bj, &bpl);
    printf("Found at block=%ld offset=%ld (pl=%ld)\n", bi, bj, bpl);

    LnOF_blk blk;
    LnOF_readBlock(F, bi, &blk);
    print_student_table_header();
    display_student(blk.tab[bj], bi, bj);

    printf("\n--- Tail block (for visual verification) ---\n");
    LnOF_print_block(F, getHeader(F, "tail"));
} else {
    printf("No students in file to base test ID on.\n");
    idx f = T1.tab[T1.sz-1]; 
    printf("Last index entry: key=%d block=%ld offset=%ld\n", f.key, f.block, f.offset);    
}

//  --- Delete last student test --- 
if (T1.sz > 0) {
    long last_id = T1.tab[T1.sz - 1].key;
    printf("\n--- Deleting last student id=%ld ---\n", last_id);
    long rc_del = del_student(F, &T1, (int)last_id);
    printf("del_student returned: %ld\n", rc_del);
    printf("Index size now: %ld\n", T1.sz);
    long bi, bj, bpl;
    if (rech_idx(T1, (int)last_id, &bi, &bj, &bpl) == -1) 
        printf("Student %ld not found (deleted)\n", last_id);
    else
        printf("ERROR: Student %ld still found at block=%ld offset=%ld\n", last_id, bi, bj);
    LnOF_print_block(F, getHeader(F, "tail"));
} else {
    printf("No students available for delete test.\n");
}



// --- Delete middle student test --- 
if (T1.sz > 2) {
    long mid_idx = T1.sz / 2;
    long mid_id = T1.tab[mid_idx].key;
    long last_before = T1.tab[T1.sz - 1].key; // record that will be moved
    printf("\n--- Deleting middle student id=%ld (slot index=%ld) ---\n", mid_id, mid_idx);
    long rc_del = del_student(F, &T1, (int)mid_id);
    printf("del_student returned: %ld\n", rc_del);
    printf("Index size now: %ld\n", T1.sz);
    long bi, bj, bpl;
    if (rech_idx(T1, (int)mid_id, &bi, &bj, &bpl) == -1)
        printf("Student %ld not found (deleted)\n", mid_id);
    else
        printf("ERROR: Student %ld still found at block=%ld offset=%ld\n", mid_id, bi, bj);

    // verify moved student (previous last) now exists and has moved into deleted slot
    if (rech_idx(T1, (int)last_before, &bi, &bj, &bpl) == 0) {
        printf("Moved student %ld now at block=%ld offset=%ld\n", last_before, bi, bj);
    } else {
        printf("ERROR: moved student %ld not found after delete\n", last_before);
    }
    LnOF_print_block(F, bi);
} else {
    printf("Not enough students for middle-delete test.\n");
}



    //--- Create and inspect STUDENTS_CP.BIN  --- 
    printf("\n--- Creating STUDENTS_CP.BIN (1CP & 2CP) ---\n"); 
    long C5 = create_cp_file(F, &T1, "students_cp.bin");
    printf("create_cp_file returned C5 = %ld\n", C5);

    // Open the new LOF file and print its first block 
    Lof_std *cpF;
    Lof_open(&cpF, "students_cp.bin", 'E');

    printf("\n---blocks of STUDENTS_CP.BIN ---\n"); 
    int i =0; 
    for(i=1; i<=cpF->h.nblk; i++) Lof_print_block(cpF, i);

    Lof_close(cpF);

return 0; 
} 