#include "part5.h"

long create_cp_file(LnOF_std *srcF, idx_table *T1, const char *cp_name) {
    long C5 = 0;

    Bitmap cp_bitmap = bitmapOR(&g_year_study_idx.bitmaps[0], &g_year_study_idx.bitmaps[1]);

    int num_cp = 0;
    for (int b = 0; b < cp_bitmap.num_bytes; b++) {
        unsigned char byte = cp_bitmap.data[b];
        while (byte) {
            num_cp += (byte & 1);   // count bits set to 1
            byte >>= 1;
        }
    }

    if (num_cp == 0) {
        printf("No 1CP/2CP students found.\n");
        freeBitmap(&cp_bitmap);
        return C5;
    }

    student *cp_students = malloc(sizeof(student) * num_cp);
    if (!cp_students) {
        perror("malloc cp_students");
        freeBitmap(&cp_bitmap);
        return 0;
    }

    int num_students = cp_bitmap.num_students;  // from bitmap header
    LnOF_blk buf;
    long current_block = -1;
    long cp_sz = 0;

    for (int pos = 0; pos < num_students; pos++) {
        if (!getBit(&cp_bitmap, pos)) continue;  // not 1CP/2CP

        long blk = (pos / MAXTAB) + 1;
        int  off = pos % MAXTAB;

        // read block if not already in buffer
        if (blk != current_block) {
            LnOF_readBlock(srcF, blk, &buf);
            C5++;               // count read
            current_block = blk;
        }

        cp_students[cp_sz] = buf.tab[off];
        cp_sz++;
    }

    if (cp_sz == 0) {  // safety, should not happen if num_cp>0
        printf("No CP students found in file.\n");
        free(cp_students);
        freeBitmap(&cp_bitmap);
        return C5;
    }

    int cmp_students_by_id(const void *a, const void *b) { 
        const student *sa = (const student *)a;
        const student *sb = (const student *)b;
        return (sa->student_id - sb->student_id);
    }
    qsort(cp_students, (size_t)cp_sz, sizeof(student), cmp_students_by_id);

    Lof_std *cpF;
    Lof_open(&cpF, cp_name, 'N');     // new LOF file

    int cap = (int)(MAXTAB * uaf);    // uaf=0.75 
    lof_blk out_buf;
    long out_blk_num = 0;
    int out_off = 0;

    for (long i = 0; i < cp_sz; i++) {
        if (out_off == 0) {
            // allocate new block
            out_blk_num = Lof_allocBlock(cpF);
            out_buf.nb = 0;
        }

        out_buf.tab[out_off] = cp_students[i];
        out_buf.nb++;
        out_off++;

        // if block is full at 75% capacity, write it
        if (out_off == cap) {
            Lof_writeBlock(cpF, out_blk_num, &out_buf);
            C5++;          // count write
            out_off = 0;
        }
    }

    // Write last partially filled block if needed
    if (out_off > 0) {
        Lof_writeBlock(cpF, out_blk_num, &out_buf);
        C5++;
    }

    // in the header nblk already updated via Lof_allocBlock
    Lof_close(cpF);
    free(cp_students);
    freeBitmap(&cp_bitmap);
    
    printf("STUDENTS_CP.BIN created successfully.\n");
    printf("Number of CP students: %ld\n", cp_sz);
    printf("Cost C5: %ld block I/Os\n", C5);

    return C5;
}
