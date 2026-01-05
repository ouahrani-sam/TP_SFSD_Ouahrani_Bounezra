//
// Created by Musne on 12/30/2025.
//

#include "part2.h"
#include "menu.h"


long create_students_file(LnOF_std **F, idx_table *t1, const char *filename, const long n) {
    LnOF_open(F, filename, 'N');
    long C2 = 0;
    t1->sz = 0;
    t1->tab = malloc(sizeof(idx) * (n+1));
    int ns= (n<=8000) ? n: 8000;
    // initialize bitmapd before creating a file
    init_bitmaps(&g_blood_type_idx, &g_resident_idx,&g_gender_idx, &g_year_study_idx,
                 &g_speciality_idx, &g_birth_year_idx, ns);

    long i = 1, off = 0, wly;
    long m = 8000 / n;
    student temp;
    LnOF_blk buf;

    for (int j = 0; j < ns; j++) {
        temp.student_id = get_random_unique_id();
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
            if (j!=n-1) {
                buf.next = i + 1;
            }
            else {
                buf.next = -1;
            }
            LnOF_writeBlock(*F, i, &buf);
            C2 += 1;
            i++;
            off = 0;
        }

        //inserting in index
        long lo = 0, hi = t1->sz - 1, mid;
        while (lo <= hi) {
            mid = (lo + hi) / 2;
            if (t1->tab[mid].key < temp.student_id)
                lo = mid + 1;
            else
                hi = mid - 1;
        }

// lo is now the insertion index
        long insert_pos = lo;

// Shift elements to the right to make space
        for (long k = t1->sz; k > insert_pos; k--) {
            t1->tab[k] = t1->tab[k - 1];
        }

// Insert the new entry
        t1->tab[insert_pos].key    = temp.student_id;
        t1->tab[insert_pos].block  = (off == 0) ? i - 1 : i;
        t1->tab[insert_pos].offset = (off == 0) ? MAXTAB - 1 : off - 1;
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
    green();
    printf("\n\t\t\t\t╔════════════════════════════════════════════════════════╗\n");
    printf("\t\t\t\t║                  FILE CREATION COMPLETED               ║\n");
    printf("\t\t\t\t╚════════════════════════════════════════════════════════╝\n\n");
    white();
    printf("\t\t\t\tTotal students: %d\n", ns);
    printf("\t\t\t\tCost (C2): %ld block writes\n", C2);
    printf("\t\t\t\tIndexes built successfully!\n");

    return C2;
}