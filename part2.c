//
// Created by Musne on 12/30/2025.
//

#include "part2.h"


long create_students_file(LnOF_std **F, idx_table *t1, const char *filename, const long n) {
    LnOF_open(F, filename, 'N');
    long C2 = 0;
    t1->sz = 0;
    t1->tab = malloc(sizeof(idx) * (n+1));

    // initialize bitmapd before creatign a file
    init_bitmaps(&g_blood_type_idx, &g_resident_idx,&g_gender_idx, &g_year_study_idx,
                         &g_speciality_idx, &g_birth_year_idx, n);

    long i = 1, off = 0, wly;
    long m = 8000 / n;
    student temp;
    LnOF_blk buf;

    for (int j = 0; j < n; j++) {
        temp.student_id = rand_between(1000 + j * m, 1000 + j * m + m - 1);
        create_name(&temp, 1);
        create_name(&temp, 2);
        create_date(&temp);

        //wilaya
        wly = rand_between(1, 58);
        strncpy(temp.wilaya_birth, wilayas[wly], sizeof(temp.wilaya_birth) - 1);
        temp.wilaya_birth[sizeof(temp.wilaya_birth) - 1] = '\0';

        //gender
        temp.gender = rand_between(1, 2);

        //blood type
        wly = rand_between(1, 8);
        strncpy(temp.blood_type, blood_types[wly], sizeof(temp.blood_type) - 1);
        temp.blood_type[sizeof(temp.blood_type) - 1] = '\0';

        //study year
        wly = rand_between(1, 5);
        strncpy(temp.year_study, study_years[wly], sizeof(temp.year_study) - 1);
        temp.year_study[sizeof(temp.year_study) - 1] = '\0';

        //speciality
        if (wly < 4) {
            strncpy(temp.speciality, fixed_speciality[wly], sizeof(temp.speciality) - 1);
        } else {
            wly = rand_between(1, 4);
            strncpy(temp.speciality, cs_speciality[wly], sizeof(temp.speciality) - 1);
        }
        temp.speciality[sizeof(temp.speciality) - 1] = '\0';

        //resident?
        temp.resident_uc = (rand_between(0, 1) == 1);

        buf.tab[off] = temp;
        off++;

        //inserting in block
        if (off == MAXTAB) {
            buf.nb = MAXTAB;
            if (j!=n-1) buf.next = i + 1;
            else buf.next = -1;
            LnOF_writeBlock(*F, i, &buf);
            C2 += 1;
            i++;
            off = 0;
        }

        //inserting in index
        t1->tab[j].key = temp.student_id;
        t1->tab[j].block = (off == 0) ? i-1 : i;
        t1->tab[j].offset = (off == 0) ? MAXTAB-1 : off - 1;
        t1->sz++;
        // update bitmaps for student (position = j)
        update_bitmaps_student(&g_blood_type_idx, &g_resident_idx,&g_gender_idx,
                                &g_year_study_idx, &g_speciality_idx,
                                &g_birth_year_idx, &temp, j);
    }

    if (off > 0) {
        buf.nb = off;
        buf.next = -1;
        LnOF_writeBlock(*F, i, &buf);
        C2 += 1;
    }
    else i--;

    setHeader(*F, "head", 1);
    setHeader(*F, "tail", i); 
    setHeader(*F, "nblk", i);
      printf("DEBUG after creation: head=%ld tail=%ld nblk=%ld\n", getHeader(*F, "head"), getHeader(*F, "tail"), getHeader(*F, "nblk"));
    printf("\n========================================\n");
    printf("File creation completed!\n");
    printf("Total students: %ld\n", n);
    printf("Cost (C2): %ld block writes\n", C2);
    printf("Indexes built successfully!\n");
    printf("========================================\n");

    return C2;
}

