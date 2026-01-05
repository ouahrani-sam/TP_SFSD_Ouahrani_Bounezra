//
// Created by Musne on 12/30/2025.
//

#include "file_structures.h"


long save_index_to_TOF(idx_table T1, idx_TOF **F) {
    long C31=0;
    // we check if T1.sz == 0  (avoid creating an empty file if not desired). good idea
    if (T1.sz==0) return 0;
    idx_TOF_open(F,"StudentID_INDEX.idx",'n');
    long off=0, i=1;
    idx temp;
    idx_blk block;
    for (long j = 0; j < T1.sz; j++) {
        temp.key=T1.tab[j].key;
        temp.block=T1.tab[j].block;
        temp.offset=T1.tab[j].offset;
        block.tab[off]=temp;
        off++;
        if (off>=MAXTAB*uaf) { //we may not make it all full for future insertions and deletions (loading factor )
            block.nb=off;
            idx_TOF_writeBlock(*F,i,&block);
            C31++;
            i++;
            off=0;
        }
    }
    if (off>0) {
        block.nb=off;  // number of records
        idx_TOF_writeBlock(*F,i,&block);
        C31++;
    }
    else i--;
    idx_TOF_setHeader(*F,"nBlock",i);
    idx_TOF_setHeader(*F,"nIns",T1.sz);
    idx_TOF_setHeader(*F,"nDel",0);
    idx_TOF_close(*F); //nrmlnt hka bach yb9a f fonction okhra (we passed a double pointer so we can save the opened file for later use)
    return C31;

}


long load_TOF_to_index(idx_TOF *F, idx_table *T1) {
    // we can here just make sure that Fis non null before proceeding (no open_idx_TOF)
    long C32=0;
    long nrec=0;
    idx_TOF_open(&F,"StudentID_INDEX.idx",'e'); //like this we just opened it locally since we just passed a idx_TOF pointer (not double pointer)
    if (!F) return -1; //couldnt open
    T1->tab=malloc(sizeof(idx)*(idx_TOF_getHeader(F,"nIns")+1));   //if our file isn't opened getheader will return -1 and malloc will fail so we swap the instrs
    if (!T1->tab) return -1;
    idx_blk buf;
    idx temp;
    for (int i=1; i<=idx_TOF_getHeader(F,"nBlock"); i++) {
        idx_TOF_readBlock(F,i,&buf);

        for (int j=0; j<buf.nb; j++) {  // only iterate over number of records in block
            temp.key=buf.tab[j].key;
            temp.block=buf.tab[j].block;
            temp.offset=buf.tab[j].offset;
            T1->tab[nrec]=temp;
            nrec++;
        }
        C32++;
    }
    T1->sz=nrec;
    return C32;
}

//no we dont because when we delete, we delete physically in the index table
long rech_idx(idx_table t, int key, long *i, long *j, long *pl) { // returns 0 if found, -1 if not
    if (t.tab == NULL) {
        printf("ERROR! MEMORY CORRUPTION.\n");
        return -1;
    }

    long lo = 0, hi = t.sz - 1; // cause sz is of type long
    long mid; //same (can be ignored)

    while (lo <= hi) {
        mid = (lo + hi) / 2;
        if (t.tab[mid].key == key) {
            *i = t.tab[mid].block;
            *j = t.tab[mid].offset;
            *pl = mid;
            return 0;  // found
        } else if (t.tab[mid].key > key) {
            hi = mid - 1;  // search left
        } else {
            lo = mid + 1;  // search right
        }
    }

    // not found
    *i = -1;
    *j = -1;
    *pl = lo;  // where the key would be inserted if not found
    return -1;
}

// here must be valid choice for wilaya........(i tried biskraa** and it worked )
long modify_student_info(LnOF_std *F, idx_table T1, int key, int choice) { //modifies anything about the student depending on choice
    long i = 0, j = 0, pl = 0;
    long a = rech_idx(T1,key,&i,&j,&pl);
    long C36 = 0;
    if (a==-1) {
        printf("Student not found. Please review the given student ID\n");
        return 0;
    }
    LnOF_blk buf;
    LnOF_readBlock(F, i, &buf);
    C36++;
    student temp = buf.tab[j];

    switch (choice) {
        case 1: {
            char ln[31];
            printf("Enter the student's modified last name: ");
            fgets(ln, sizeof(ln), stdin);
            ln[strcspn(ln, "\n")] = '\0';
            strncpy(temp.family_name, ln, sizeof(temp.family_name) - 1);
            temp.family_name[sizeof(temp.family_name) - 1] = '\0';
            break;
        }
        case 2: {
            char fn[31];
            printf("Enter the student's modified first name: ");
            fgets(fn, sizeof(fn), stdin);
            fn[strcspn(fn, "\n")] = '\0';
            strncpy(temp.first_name, fn, sizeof(temp.first_name) - 1);
            temp.first_name[sizeof(temp.first_name) - 1] = '\0';
            break;
        }
        case 3: {
            char dob[11];
            printf("Enter the student's modified date of birth (DD-MM-YYYY): ");
            fgets(dob, sizeof(dob), stdin);
            dob[strcspn(dob, "\n")] = '\0';
            strncpy(temp.date_birth, dob, sizeof(temp.date_birth) - 1);
            temp.date_birth[sizeof(temp.date_birth) - 1] = '\0';
            break;
        }
        case 4: {
            char wilaya[15];
            printf("Enter the student's modified wilaya of birth: ");
            fgets(wilaya, sizeof(wilaya), stdin);
            wilaya[strcspn(wilaya, "\n")] = '\0';
            strncpy(temp.wilaya_birth, wilaya, sizeof(temp.wilaya_birth) - 1);
            temp.wilaya_birth[sizeof(temp.wilaya_birth) - 1] = '\0';
            break;
        }
        case 5: {
            int g;
            printf("Enter the student's gender (1 for male, 2 for female): ");
            scanf("%d", &g);
            temp.gender = g;
            while (getchar() != '\n'); // clear input buffer
            break;
        }
        case 6: {
            char bt[3];
            printf("Enter the student's blood type (e.g., A+, O-): ");
            fgets(bt, sizeof(bt), stdin);
            bt[strcspn(bt, "\n")] = '\0';
            strncpy(temp.blood_type, bt, sizeof(temp.blood_type) - 1);
            temp.blood_type[sizeof(temp.blood_type) - 1] = '\0';
            break;
        }
        case 7: {
            char ys[4];
            printf("Enter the student's year of study (e.g., 2nd): ");
            fgets(ys, sizeof(ys), stdin);
            ys[strcspn(ys, "\n")] = '\0';
            strncpy(temp.year_study, ys, sizeof(temp.year_study) - 1);
            temp.year_study[sizeof(temp.year_study) - 1] = '\0';
            break;
        }
        case 8: {
            char sp[50];
            printf("Enter the student's speciality: ");
            fgets(sp, sizeof(sp), stdin);
            sp[strcspn(sp, "\n")] = '\0';
            strncpy(temp.speciality, sp, sizeof(temp.speciality) - 1);
            temp.speciality[sizeof(temp.speciality) - 1] = '\0';
            break;
        }
        case 9: {
            int res;
            printf("Is the student a resident of the university campus? (1 for yes, 0 for no): ");
            scanf("%d", &res);
            temp.resident_uc = res ? true : false;
            while (getchar() != '\n'); // clear input buffer ned checking
            break;
        }
        default:
            printf("Invalid choice.\n");
            break;
    }
    //i>=1
    update_bitmaps_student(&g_blood_type_idx, &g_resident_idx,&g_gender_idx,
                           &g_year_study_idx, &g_speciality_idx,
                           &g_birth_year_idx, &temp, (i-1)*MAXTAB +j);
    buf.tab[j] = temp;
    LnOF_writeBlock(F,i,&buf);
    C36++;
    return C36;
}

long ins_student(LnOF_std *F, idx_table *T1, student s){
    long i=0,j=0,pl=0;
    if (rech_idx(*T1, s.student_id, &i,&j,&pl) == 0) return -1; // duplicate id
    long tail = getHeader(F,"tail");
    LnOF_blk buf;
    long C34 = 0;
    long block_num, offset;

    if (tail <= 0) { //our file is empty so we allocate the first block
        block_num = LnOF_allocBlock(F);
        buf.tab[0] = s; buf.nb = 1; buf.next = -1;
        LnOF_writeBlock(F, block_num, &buf); C34++;
        setHeader(F,"head", block_num);
        setHeader(F,"tail", block_num);
        setHeader(F,"nblk", 1);
        offset = 0; // position in block
    } else {
        LnOF_readBlock(F, tail, &buf);
        if (buf.nb < MAXTAB) {
            offset = buf.nb; // next free position in block
            buf.tab[offset] = s;
            buf.nb++;
            LnOF_writeBlock(F, tail, &buf); C34++;
            block_num = tail;
        } else { // allocate new block
            long nb = LnOF_allocBlock(F);
            LnOF_blk nb_buf;
            nb_buf.tab[0] = s;
            nb_buf.nb = 1;
            nb_buf.next = -1;
            LnOF_writeBlock(F, nb, &nb_buf); C34++; // write the new block as a new tail
            buf.next = nb; LnOF_writeBlock(F, tail, &buf); C34++; // update the tail next
            setHeader(F,"tail", nb);
            block_num = nb; offset = 0;
        }
    }

    // insert into index at position pl
    idx e = { .key = s.student_id, .block = (int)block_num, .offset = (int)offset };
    idx *p = realloc(T1->tab, sizeof(idx) * (T1->sz + 1)); //we add one more entry
    if (!p) return -1; // mem error
    T1->tab = p;
    if (pl < T1->sz) memmove(&T1->tab[pl+1], &T1->tab[pl], sizeof(idx) * (T1->sz - pl)); //memove does the shifting
    T1->tab[pl] = e;
    T1->sz++;

    // update bitmaps
    insert_bitmaps_student(&s);

    return C34;
}



long del_student(LnOF_std *F, idx_table *T1, int key) {
    long blkD=0, offD=0, plD=0;
    if (rech_idx(*T1, key, &blkD, &offD, &plD) == -1) return -1; // not found

    long tail = getHeader(F, "tail");
    if (tail <= 0) return -1;

    long C35 = 0;
    // read tail block
    LnOF_blk tailBuf;
    LnOF_readBlock(F, tail, &tailBuf); C35++;
    if (tailBuf.nb <= 0) return -1;

    long last_off = tailBuf.nb - 1;
    long blkL = tail;
    // read block of record to delete
    LnOF_blk bufD;
    LnOF_readBlock(F, blkD, &bufD); C35++;

    int posD = (int)((blkD - 1) * MAXTAB + offD);
    int posL = (int)((blkL - 1) * MAXTAB + last_off);

    // if the  target is the last record
    if (blkD == blkL && offD == last_off) {
        student s_del = bufD.tab[offD];
        clear_bitmaps_student(&g_blood_type_idx, &g_resident_idx, &g_gender_idx,
                              &g_year_study_idx, &g_speciality_idx, &g_birth_year_idx,
                              &s_del, posD);

        tailBuf.nb--;
        if (tailBuf.nb == 0) {
            LnOF_freeBlock(F, blkL);
        } else {
            // we update the tail block
            LnOF_writeBlock(F, blkL, &tailBuf); C35++;
        }
        // remove from index
        if (plD < T1->sz - 1)
            memmove(&T1->tab[plD], &T1->tab[plD+1], sizeof(idx) * (T1->sz - plD - 1));
        T1->sz--;

        shrink_bitmaps_student();
        return C35;
    }

    // if not we  swap last into deleted stdent position
    student s_last = tailBuf.tab[last_off];
    student s_del = bufD.tab[offD];

    bufD.tab[offD] = s_last;
    LnOF_writeBlock(F, blkD, &bufD); C35++;

    tailBuf.nb--;
    if (tailBuf.nb == 0) {
        LnOF_freeBlock(F, blkL);
    } else {
        LnOF_writeBlock(F, blkL, &tailBuf); C35++;
    }
    // update index for moved student
    long btmp, otmp, plLast;
    if (rech_idx(*T1, s_last.student_id, &btmp, &otmp, &plLast) == 0) {
        // update block and offset
        T1->tab[plLast].block = (int)blkD;
        T1->tab[plLast].offset = (int)offD;
    }

    // remove deleted student from index
    if (plD < T1->sz - 1)
        memmove(&T1->tab[plD], &T1->tab[plD+1], sizeof(idx) * (T1->sz - plD - 1));
    T1->sz--;
    // we clear the bitmaps for deleted student and update for moved student
    clear_bitmaps_student(&g_blood_type_idx, &g_resident_idx, &g_gender_idx,
                          &g_year_study_idx, &g_speciality_idx, &g_birth_year_idx,
                          &s_del, posD);
    clear_bitmaps_student(&g_blood_type_idx, &g_resident_idx, &g_gender_idx,
                          &g_year_study_idx, &g_speciality_idx, &g_birth_year_idx,
                          &s_last, posL);
    update_bitmaps_student(&g_blood_type_idx, &g_resident_idx, &g_gender_idx,
                           &g_year_study_idx, &g_speciality_idx, &g_birth_year_idx,
                           &s_last, posD);

    shrink_bitmaps_student();

    return C35;
}