//
// Created by Musne on 12/29/2025.
//

#include "file_structures.h"

#include "part4.h"

BloodTypeIndex g_blood_type_idx;
ResidentIndex g_resident_idx;
GenderIndex g_gender_idx;
YearStudyIndex g_year_study_idx;
SpecialityIndex g_speciality_idx;
BirthYearIndex g_birth_year_idx;
long tails_LnOF[200];

const char *wilayas[59] = {
        "", "Adrar", "Chlef", "Laghouat", "Oum El Bouaghi",
        "Batna", "Bejaia", "Biskra", "Bechar", "Blida",
        "Bouira", "Tamanrasset", "Tebessa", "Tlemcen", "Tiaret",
        "Tizi Ouzou", "Algiers", "Djelfa", "Jijel", "Setif",
        "Saida", "Skikda", "Sidi Bel Abbes", "Annaba", "Guelma",
        "Constantine", "Medea", "Mostaganem", "M'Sila", "Mascara",
        "Ouargla", "Oran", "El Bayadh", "Illizi", "Bordj Bou Arreridj",
        "Boumerdes", "El Tarf", "Tindouf", "Tissemsilt", "El Oued",
        "Khenchela", "Souk Ahras", "Tipaza", "Mila", "Ain Defla",
        "Naama", "Ain Temouchent", "Ghardaia", "Relizane",
        "Timimoun", "Bordj Badji Mokhtar", "Ouled Djellal",
        "Beni Abbes", "In Salah", "In Guezzam", "Touggourt",
        "Djanet", "El M'Ghair", "El Meniaa"
};

const char *study_years[6] = { "", "1cp", "2cp", "1cs", "2cs", "3cs" };

const char *fixed_speciality[4] = {
        "",
        "Integrated Preparatory Classes",
        "Integrated Preparatory Classes",
        "Common Core"
};

const char *cs_speciality[5] = {
        "",
        "Information Systems and Technologies (SIT)",
        "Computer Systems (SIQ)",
        "Software and Computer Systems (SIL)",
        "Intelligent Systems and Data (SID)",
};

const char *fixed_speciality_1[4] = {
        "",
        "ipc",
        "pc",
        "cc"
};

const char *cs_speciality_1[5] = {
        "",
        "sit",
        "siq",
        "sil",
        "sid"
};

const char *blood_types[9]={
        "", "O+", "A+", "B+", "O-","A-", "AB+", "B-", "AB-"
};

const char *blood_types_1[9] = {
        "", "o+","a+","b+","o-","a-","ab+","b-","ab-"
};

/**** ****************************************** ****/
/**** The LnOF abstract machines                 ****/
/**** ****************************************** ****/

void LnOF_open(LnOF_std **F, const char *fname, char mode) {
    *F = malloc( sizeof( LnOF_std) );
    if ( mode == 'E' || mode == 'e' ) {
        (*F)->f = fopen( fname, "rb+" );
        if ( (*F)->f == NULL ) {
            perror( "LnOF_open" );
            exit( EXIT_FAILURE );
        }
        fread( &((*F)->h), sizeof(LnOF_hdr), 1, (*F)->f );
    }
    else {
        (*F)->f = fopen( fname, "wb+" );
        if ( (*F)->f == NULL ) {
            perror( "LnOF_open" );
            exit( EXIT_FAILURE );
        }
        (*F)->h.head=0;
        (*F)->h.tail = 0;
        (*F)->h.nblk =-1;
        fwrite( &((*F)->h), sizeof(LnOF_hdr), 1, (*F)->f );
    }
}

void LnOF_close(LnOF_std *F){
    fseek(F->f, 0L, SEEK_SET);
    fwrite( &F->h, sizeof(LnOF_hdr), 1, F->f );
    fclose(F->f);
    free( F );
}

void LnOF_readBlock(LnOF_std *F, long i, LnOF_blk *buf) {
    fseek(F->f, sizeof(LnOF_hdr) + (i-1)*sizeof(LnOF_blk), SEEK_SET);
    fread( buf, sizeof(LnOF_blk), 1, F->f );
}

void LnOF_writeBlock(LnOF_std *F, long i, LnOF_blk *buf){
    fseek(F->f, sizeof(LnOF_hdr) + (i-1)*sizeof(LnOF_blk), SEEK_SET);
    fwrite( buf, sizeof(LnOF_blk), 1, F->f );
}

void setHeader(LnOF_std *F, char *hname, long val){
    if ( strcmp( hname , "tail" ) == 0 ) { F->h.tail = val; return; }
    if ( strcmp( hname , "head" ) == 0 ) { F->h.head = val; return; }
    if ( strcmp( hname , "nblk" ) == 0 ) { F->h.nblk = val; return; }
    fprintf(stderr, "setHeader : Unknown headerName: \"%s\"\n", hname);
}

long getHeader(LnOF_std *F, char *hname){
    if ( strcmp( hname , "head" ) == 0 ) return F->h.head;
    if ( strcmp( hname , "tail" ) == 0 ) return F->h.tail;
    if ( strcmp( hname , "nblk" ) == 0 ) return F->h.nblk;
    fprintf(stderr, "getHeader : Unknown headerName: \"%s\"\n", hname);
    return -1;
}

long LnOF_allocBlock(LnOF_std *F){
    long i = F->h.nblk+1;
    F->h.nblk++;
    return i;
}

void LnOF_freeBlock(LnOF_std *F, long i){
    LnOF_blk buf;
    if (i>1) {
        LnOF_readBlock(F,i-1,&buf);
        buf.next=-1;
        LnOF_writeBlock(F,i-1,&buf);
        setHeader(F,"tail",i-1);
        setHeader(F,"nblk",i-1);
    }
    else {
        setHeader(F,"head",0);
        setHeader(F,"tail",0);
        setHeader(F,"nblk",0);
    }
}

/**** ****************************************** ****/
/**** The primary index abstract machines        ****/
/**** ****************************************** ****/

void idx_TOF_open( idx_TOF **F, char *fname, char mode ) {
    *F = malloc( sizeof( idx_TOF) );
    if ( mode == 'E' || mode == 'e' ) {
        (*F)->f = fopen( fname, "rb+" );
        if ( (*F)->f == NULL ) {
            perror( "idx_TOF_open" );
            exit( EXIT_FAILURE );
        }
        fread( &((*F)->h), sizeof(idx_hdr), 1, (*F)->f );
    }
    else {
        (*F)->f = fopen( fname, "wb+" );
        if ( (*F)->f == NULL ) {
            perror( "idx_TOF_open" );
            exit( EXIT_FAILURE );
        }
        (*F)->h.nBlock = 0;
        (*F)->h.nIns = 0;
        (*F)->h.nDel = 0;
        fwrite( &((*F)->h), sizeof(idx_hdr), 1, (*F)->f );
    }
}

void idx_TOF_close( idx_TOF *F ) {
    fseek(F->f, 0L, SEEK_SET);
    fwrite( &F->h, sizeof(idx_hdr), 1, F->f );
    fclose(F->f);
    free( F );
}

void idx_TOF_readBlock( idx_TOF *F, long i, idx_blk *buf ) {
    fseek(F->f, sizeof(idx_hdr) + (i-1)*sizeof(idx_blk), SEEK_SET);
    fread( buf, sizeof(idx_blk), 1, F->f );
}

void idx_TOF_writeBlock( idx_TOF *F, long i, idx_blk *buf ) {
    fseek(F->f, sizeof(idx_hdr) + (i-1)*sizeof(idx_blk), SEEK_SET);
    fwrite( buf, sizeof(idx_blk), 1, F->f );
}

void idx_TOF_setHeader( idx_TOF *F , char *hname , long val ) {
    if ( strcmp( hname , "nBlock" ) == 0 ) { F->h.nBlock = val; return; }
    if ( strcmp( hname , "nIns" ) == 0 ) { F->h.nIns = val; return; }
    if ( strcmp( hname , "nDel" ) == 0 ) { F->h.nDel = val; return; }
    fprintf(stderr, "setHeader : Unknown headerName: \"%s\"\n", hname);
}

long idx_TOF_getHeader( idx_TOF *F , char * hname ) {
    if ( strcmp( hname , "nBlock" ) == 0 ) return F->h.nBlock;
    if ( strcmp( hname , "nIns" ) == 0 ) return F->h.nIns;
    if ( strcmp( hname , "nDel" ) == 0 ) return F->h.nDel;
    fprintf(stderr, "getHeader : Unknown headerName: \"%s\"\n", hname);
    return -1;
}

/**** ****************************************** ****/
/**** The bitmap abstract machines               ****/
/**** ****************************************** ****/

void bit_TnOF_open( bit_TnOF **T, char *fname, char mode ) {
    *T = malloc( sizeof( bit_TnOF ) );
    if ( mode == 'E' || mode == 'e' ) {
        (*T)->f = fopen( fname, "rb+" );
        if ( (*T)->f == NULL ) {
            perror( "bit_TnOF_open" );
            exit( EXIT_FAILURE );
        }
        fread( &((*T)->h), sizeof(bit_hdr), 1, (*T)->f );
    }
    else {
        (*T)->f = fopen( fname, "wb+" );
        if ( (*T)->f == NULL ) {
            perror( "bit_TnOF_open" );
            exit( EXIT_FAILURE );
        }
        (*T)->h.num_bytes=0;
        (*T)->h.num_students=0;
        fwrite( &((*T)->h), sizeof(bit_hdr), 1, (*T)->f );
    }
}

void bit_TnOF_close( bit_TnOF *T ) {
    fseek( T->f, 0, SEEK_SET );
    fwrite(&T->h, sizeof(bit_hdr), 1, T->f );
    fclose( T->f );
    free( T );
}

void bit_TnOF_readBlock( bit_TnOF *T, long i, bit_blk *buf ) {
    fseek( T->f, sizeof(bit_hdr)+ (i-1)*sizeof(bit_blk), SEEK_SET );
    fread( buf, sizeof(bit_blk), 1, T->f );
}

void bit_TnOF_writeBlock( bit_TnOF *T, long i, bit_blk *buf ) {
    fseek( T->f, sizeof(bit_hdr) + (i-1)*sizeof(bit_blk), SEEK_SET );
    fwrite( buf, sizeof(bit_blk), 1, T->f );
}

void bit_TnOF_setHeader( bit_TnOF *T,char* hname, long val ) {
    if ( strcmp( hname , "num_students" ) == 0 ) {
        T->h.num_students = val;
        return;
    }
    if ( strcmp( hname , "num_bytes" ) == 0 ) {
        T->h.num_bytes = val;
        return;
    }
    fprintf(stderr, "setHeader : Unknown headerName: \"%s\"\n", hname);
}

long bit_TnOF_getHeader( bit_TnOF *T, char *hname ) {
    if ( strcmp( hname , "num_students" ) == 0 ) {
        return T->h.num_students;
    }
    if ( strcmp( hname , "num_bytes" ) == 0 ) {
        return T->h.num_bytes;
    }
    fprintf(stderr, "getHeader : Unknown headerName: \"%s\"\n", hname);
    return -1;
}


/**** ****************************************** ****/
/**** The basc bitmap operations               ****/
/**** ****************************************** ****/

Bitmap createBitmap(int num_students) {
    Bitmap bm;
    bm.num_students = num_students;
    bm.num_bytes = (num_students + 7) / 8;
    bm.data = (unsigned char *)calloc(bm.num_bytes, sizeof(unsigned char));
    if (bm.data == NULL) {
        printf("ERROR: Memory allocation failed for bitmap!\n");
        exit(1);
    }
    return bm;
}

void setBit(Bitmap *bm, int position) {
    if (position < 0 || position >= bm->num_students) return;
    int byte_index = position / 8;
    int bit_offset = position % 8;
    bm->data[byte_index] |= (1 << (7 - bit_offset));
}

void clearBit(Bitmap *bm, int position) {
    if (position < 0 || position >= bm->num_students) return;
    int byte_index = position / 8;
    int bit_offset = position % 8;
    bm->data[byte_index] &= ~(1 << (7 - bit_offset));
}

int getBit(Bitmap *bm, int position) {
    if (position < 0 || position >= bm->num_students) return 0;
    int byte_index = position / 8;
    int bit_offset = position % 8;
    return (bm->data[byte_index] >> (7 - bit_offset)) & 1;
}


Bitmap bitmapAND(Bitmap *bm1, Bitmap *bm2) {
    if (!bm1 || !bm2) {
        printf("ERROR: Bitmap pointer is NULL!\n");
        exit(1);
    }
    if (bm1->num_students != bm2->num_students) {
        printf("ERROR: Bitmaps must have same size for AND operation!\n");
        exit(1);
    }
    Bitmap result = createBitmap(bm1->num_students);
    for (int i = 0; i < bm1->num_bytes; i++) {
        result.data[i] = bm1->data[i] & bm2->data[i];
    }
    return result;
}


Bitmap bitmapOR(Bitmap *bm1, Bitmap *bm2) {
    if (!bm1 || !bm2) {
        printf("ERROR: Bitmap pointer is NULL!\n");
        exit(1);
    }
    if (bm1->num_students != bm2->num_students) {
        printf("ERROR: Bitmaps must have same size for OR operation!\n");
        exit(1);
    }
    Bitmap result = createBitmap(bm1->num_students);
    for (int i = 0; i < bm1->num_bytes; i++) {
        result.data[i] = bm1->data[i] | bm2->data[i];
    }
    return result;
}


Bitmap bitmapNOT(Bitmap *bm) {
    if (!bm) {
        printf("ERROR: Bitmap pointer is NULL!\n");
        exit(1);
    }
    Bitmap result = createBitmap(bm->num_students);

    for (int i = 0; i < bm->num_bytes; i++) {
        result.data[i] = ~(bm->data[i]);
    }
    /* Mask unused bits in the last byte (important!) */
    int extra_bits = bm->num_bytes * 8 - bm->num_students;
    if (extra_bits > 0) {
        unsigned char mask = 0xFF >> extra_bits;
        result.data[bm->num_bytes - 1] &= mask;
    }
    return result;
}


void freeBitmap(Bitmap *bm) {
    if (bm->data != NULL) {
        free(bm->data);
        bm->data = NULL;
    }
}

Bitmap bitmapClone(const Bitmap *bm1) {
    if (!bm1 || !bm1->data) {
        Bitmap invalid = { NULL, 0, 0 };
        return invalid;
    }
    Bitmap result = createBitmap(bm1->num_students);
    memcpy(result.data, bm1->data, bm1->num_bytes);
    return result;
}

void growBitmap(Bitmap *bm) {
    int old_b= bm->num_bytes; // we get the number of bytes before adding the student number
    bm->num_students += 1;
    int new_b = (bm->num_students + 7) / 8;
    if (new_b != old_b) {
        unsigned char *p = realloc(bm->data, new_b);
        if (!p) { printf("ERROR: realloc failed\n"); exit(1); }
        bm->data = p;
        for (int k = old_b; k < new_b; k++) bm->data[k] = 0;// we set the new added byte to zero
        bm->num_bytes = new_b;
    }
}

void shrinkBitmap(Bitmap *bm) {
    if (bm->num_students <= 0) return;
    // We assume the bit for the last student was already cleared
    bm->num_students -= 1;
    int old_bytes = bm->num_bytes;
    int new_bytes = (bm->num_students + 7) / 8;
    if (new_bytes < old_bytes) {
        if (new_bytes > 0) {
            unsigned char *p = (unsigned char *)realloc(bm->data, new_bytes);
            if (!p) { fprintf(stderr, "ERROR: realloc failed\n"); exit(1); }
            bm->data = p;
        } else {
            free(bm->data);
            bm->data = NULL;
        }
        bm->num_bytes = new_bytes;
    }
}





/**** ****************************************** ****/
/**** The bitmap get-index functions                ****/
/**** ****************************************** ****/
int getBloodTypeIndex(const char *blood_type) {
    char tmp[8];
    strncpy(tmp, blood_type, sizeof(tmp) - 1);
    tmp[sizeof(tmp) - 1] = '\0';
    str_to_lower(tmp);

    for (int i = 1; i <= 8; i++) {  // blood_types_1[1..8]
        if (strcmp(tmp, blood_types_1[i]) == 0) {
            return i - 1;  // matches BloodTypeIndex.bitmaps[0..7]
        }
    }
    return -1;
}



int getYearStudyIndex(const char *year_study) {
    char tmp[16];
    strncpy(tmp, year_study, sizeof(tmp) - 1);
    tmp[sizeof(tmp) - 1] = '\0';
    str_to_lower(tmp);

    for (int i = 1; i <= 5; i++) {  // study_years[1..5]
        if (strcmp(tmp, study_years[i]) == 0) {
            return i - 1;  // matches YearStudyIndex.bitmaps[0..4]
        }
    }
    return -1;
}


int getSpecialityIndex(const char *speciality) {
    char tmp[50];
    strncpy(tmp, speciality, sizeof(tmp) - 1);
    tmp[sizeof(tmp) - 1] = '\0';
    // Fixed specialities: ipc + pc -> bitmap 0, cc -> bitmap 1
    for (int i = 1; i <= 3; i++) {
        if (strcmp(tmp, fixed_speciality[i]) == 0) {
            if (i == 1 || i == 2) return 0;  // ipc or pc
            if (i == 3) return 1;            // cc
        }
    }

    // CS specialities: bitmap 2..5
    for (int i = 1; i <= 4; i++) {
        if (strcmp(tmp, cs_speciality[i]) == 0)
            return i + 1;  // bitmap 2..5
    }
    return -1;
}
int getSpeciality_input(const char *speciality) {
    char tmp[32];
    strncpy(tmp, speciality, sizeof(tmp) - 1);
    tmp[sizeof(tmp) - 1] = '\0';
    str_to_lower(tmp);
    // Fixed specialities: ipc + pc -> bitmap 0, cc -> bitmap 1
    for (int i = 1; i <= 3; i++) {
        if (strcmp(tmp, fixed_speciality_1[i]) == 0) {
            if (i == 1 || i == 2) return 0;  // ipc or pc
            if (i == 3) return 1;            // cc
        }
    }
    // CS specialities: bitmap 2..5
    for (int i = 1; i <= 4; i++) {
        if (strcmp(tmp, cs_speciality_1[i]) == 0)
            return i + 1;  // bitmap 2..5
    }
    return -1;
}

int getBirthYearIndex(int year) {
    if (year >= 2003 && year <= 2008)
        return year - 2003;  // bitmap 0..5
    return -1;
}

int extractYearFromDate(const char *date) {
    if (!date || strlen(date) < 4) return -1;
    char year_str[5];
    strncpy(year_str, date, 4);
    year_str[4] = '\0';
    int y = atoi(year_str);
    if (y < 2000) return -1;  // safety check
    return y;
}



/**** ****************************************** ****/
/**** init-ing or freeing bitmaps               ****/
/**** ****************************************** ****/

void init_bitmaps(BloodTypeIndex *bt_idx, ResidentIndex *res_idx,
                  GenderIndex *gen_idx, YearStudyIndex *ys_idx,
                  SpecialityIndex *spec_idx, BirthYearIndex *by_idx,
                  int num_students) {
    // Blood Type: 8 bitmaps
    for (int i = 0; i < 8; i++) {
        bt_idx->bitmaps[i] = createBitmap(num_students);
    }

    // Resident: 1 bitmap (OPTIMIZED)
    res_idx->resident = createBitmap(num_students);

    // Gender: 1 bitmap (OPTIMIZED)
    gen_idx->male = createBitmap(num_students);

    // Year Study: 5 bitmaps
    for (int i = 0; i < 5; i++) {
        ys_idx->bitmaps[i] = createBitmap(num_students);
    }

    // Speciality: 6 bitmaps
    for (int i = 0; i < 6; i++) {
        spec_idx->bitmaps[i] = createBitmap(num_students);
    }

    // Birth Year: 6 bitmaps
    for (int i = 0; i < 6; i++) {
        by_idx->bitmaps[i] = createBitmap(num_students);
    }
}



void free_bitmaps(BloodTypeIndex *bt_idx, ResidentIndex *res_idx,
                  GenderIndex *gen_idx, YearStudyIndex *ys_idx,
                  SpecialityIndex *spec_idx, BirthYearIndex *by_idx) {
    for (int i = 0; i < 8; i++) {
        freeBitmap(&(bt_idx->bitmaps[i]));
    }
    freeBitmap(&(res_idx->resident));
    freeBitmap(&(gen_idx->male));
    for (int i = 0; i < 5; i++) {
        freeBitmap(&(ys_idx->bitmaps[i]));
    }
    for (int i = 0; i < 6; i++) {
        freeBitmap(&(spec_idx->bitmaps[i]));
    }
    for (int i = 0; i < 6; i++) {
        freeBitmap(&(by_idx->bitmaps[i]));
    }
}


/**** ****************************************** ****/
/**** update and set/clear bitmaps               ****/
/**** ****************************************** ****/

void update_bitmaps_student(BloodTypeIndex *bt_idx, ResidentIndex *res_idx,
                            GenderIndex *gen_idx, YearStudyIndex *ys_idx,
                            SpecialityIndex *spec_idx, BirthYearIndex *by_idx,
                            student *s, int position) {
    // Blood Type
    int bt_index = getBloodTypeIndex(s->blood_type);
    if (bt_index != -1) {
        setBit(&(bt_idx->bitmaps[bt_index]), position);
    }

    // Resident (OPTIMIZED: only set if true, leave as 0 if false)
    if (s->resident_uc) {
        setBit(&(res_idx->resident), position);
    }

    // Gender (OPTIMIZED: only set if male=1, leave as 0 if female=2)
    if (s->gender == 1) {
        setBit(&(gen_idx->male), position);
    }

    // Year Study
    int ys_index = getYearStudyIndex(s->year_study);
    if (ys_index != -1) {
        setBit(&(ys_idx->bitmaps[ys_index]), position);
    }

    // Speciality
    int spec_index = getSpecialityIndex(s->speciality);
    if (spec_index != -1) {
        setBit(&(spec_idx->bitmaps[spec_index]), position);
    }

    // Birth Year
    int year = extractYearFromDate(s->date_birth);
    int by_index = getBirthYearIndex(year);
    if (by_index != -1) {
        setBit(&(by_idx->bitmaps[by_index]), position);
    }
}

void clear_bitmaps_student(BloodTypeIndex *bt_idx, ResidentIndex *res_idx,
                           GenderIndex *gen_idx, YearStudyIndex *ys_idx,
                           SpecialityIndex *spec_idx, BirthYearIndex *by_idx,
                           student *s, int position) {
    int bt_index = getBloodTypeIndex(s->blood_type);
    if (bt_index != -1) {
        clearBit(&(bt_idx->bitmaps[bt_index]), position);
    }

    // Clear resident bit (works for both true and false)
    clearBit(&(res_idx->resident), position);

    // Clear gender bit (works for both male and female)
    clearBit(&(gen_idx->male), position);

    int ys_index = getYearStudyIndex(s->year_study);
    if (ys_index != -1) {
        clearBit(&(ys_idx->bitmaps[ys_index]), position);
    }

    int spec_index = getSpecialityIndex(s->speciality);
    if (spec_index != -1) {
        clearBit(&(spec_idx->bitmaps[spec_index]), position);
    }

    int year = extractYearFromDate(s->date_birth);
    int by_index = getBirthYearIndex(year);
    if (by_index != -1) {
        clearBit(&(by_idx->bitmaps[by_index]), position);
    }
}

void grow_bitmaps_student(void) {    // for all the bitmaps
    for (int i = 0; i < 8; i++) growBitmap(&g_blood_type_idx.bitmaps[i]);
    growBitmap(&g_resident_idx.resident);
    growBitmap(&g_gender_idx.male);
    for (int i = 0; i < 5; i++) growBitmap(&g_year_study_idx.bitmaps[i]);
    for (int i = 0; i < 6; i++) growBitmap(&g_speciality_idx.bitmaps[i]);
    for (int i = 0; i < 6; i++) growBitmap(&g_birth_year_idx.bitmaps[i]);
}

void insert_bitmaps_student(student *s) {
    grow_bitmaps_student();
    int pos = g_blood_type_idx.bitmaps[0].num_students - 1; // last position
    update_bitmaps_student(&g_blood_type_idx, &g_resident_idx, &g_gender_idx,
                           &g_year_study_idx, &g_speciality_idx, &g_birth_year_idx,
                           s, pos);
}


void shrink_bitmaps_student(void) {
    for (int i = 0; i < 8; i++) shrinkBitmap(&g_blood_type_idx.bitmaps[i]);
    shrinkBitmap(&g_resident_idx.resident);
    shrinkBitmap(&g_gender_idx.male);
    for (int i = 0; i < 5; i++) shrinkBitmap(&g_year_study_idx.bitmaps[i]);
    for (int i = 0; i < 6; i++) shrinkBitmap(&g_speciality_idx.bitmaps[i]);
    for (int i = 0; i < 6; i++) shrinkBitmap(&g_birth_year_idx.bitmaps[i]);
}

/**** ****************************************** ****/
/**** saving bitmaps to files               ****/
/**** ****************************************** ****/

long save_bitmaps_to_files(BloodTypeIndex *bt_idx, ResidentIndex *res_idx, GenderIndex *gen_idx,
                           YearStudyIndex *ys_idx, SpecialityIndex *spec_idx,
                           BirthYearIndex *by_idx) {
    long cost = 0;
    bit_TnOF *T;
    bit_blk buf;

    // Save Blood Type bitmaps (8 bitmaps)
    bit_TnOF_open(&T, "BLOOD_TYPE.idx", 'N');
    bit_TnOF_setHeader(T, "num_students", bt_idx->bitmaps[0].num_students);
    bit_TnOF_setHeader(T, "num_bytes", bt_idx->bitmaps[0].num_bytes);

    long block_num = 1;
    for (int i = 0; i < 8; i++) {
        int bytes_written = 0;
        while (bytes_written < bt_idx->bitmaps[i].num_bytes) {
            int bytes_to_copy = (bt_idx->bitmaps[i].num_bytes - bytes_written < MAXN) ?
                                (bt_idx->bitmaps[i].num_bytes - bytes_written) : MAXN;
            memcpy(buf.tab, bt_idx->bitmaps[i].data + bytes_written, bytes_to_copy);
            bit_TnOF_writeBlock(T, block_num, &buf);
            cost++;
            block_num++;
            bytes_written += bytes_to_copy;
        }
    }
    bit_TnOF_close(T);
    // printf("Blood Type index saved to BLOOD_TYPE.idx\n");

    // Save Resident bitmaps (2 bitmaps)
    bit_TnOF_open(&T, "RESIDENT.idx", 'N');
    bit_TnOF_setHeader(T, "num_students", res_idx->resident.num_students);
    bit_TnOF_setHeader(T, "num_bytes", res_idx->resident.num_bytes);

    block_num = 1;
    // Save resident
    int bytes_written = 0;
    while (bytes_written < res_idx->resident.num_bytes) {
        int bytes_to_copy = (res_idx->resident.num_bytes - bytes_written < MAXN) ?
                            (res_idx->resident.num_bytes - bytes_written) : MAXN;
        memcpy(buf.tab, res_idx->resident.data + bytes_written, bytes_to_copy);
        bit_TnOF_writeBlock(T, block_num, &buf);
        cost++;
        block_num++;
        bytes_written += bytes_to_copy;
    }

    // Save Gender (1 bitmap - OPTIMIZED)
    bit_TnOF_open(&T, "GENDER.idx", 'N');
    bit_TnOF_setHeader(T, "num_students", gen_idx->male.num_students);
    bit_TnOF_setHeader(T, "num_bytes", gen_idx->male.num_bytes);
    block_num = 1;
    bytes_written = 0;
    while (bytes_written < gen_idx->male.num_bytes) {
        int bytes_to_copy = (gen_idx->male.num_bytes - bytes_written < MAXN) ?
                            (gen_idx->male.num_bytes - bytes_written) : MAXN;
        memcpy(buf.tab, gen_idx->male.data + bytes_written, bytes_to_copy);
        bit_TnOF_writeBlock(T, block_num, &buf);
        cost++;
        block_num++;
        bytes_written += bytes_to_copy;
    }
    bit_TnOF_close(T);

    // Save Year Study bitmaps (5 bitmaps)
    bit_TnOF_open(&T, "YEAR_STUDY.idx", 'N');
    bit_TnOF_setHeader(T, "num_students", ys_idx->bitmaps[0].num_students);
    bit_TnOF_setHeader(T, "num_bytes", ys_idx->bitmaps[0].num_bytes);

    block_num = 1;
    for (int i = 0; i < 5; i++) {
        bytes_written = 0;
        while (bytes_written < ys_idx->bitmaps[i].num_bytes) {
            int bytes_to_copy = (ys_idx->bitmaps[i].num_bytes - bytes_written < MAXN) ?
                                (ys_idx->bitmaps[i].num_bytes - bytes_written) : MAXN;
            memcpy(buf.tab, ys_idx->bitmaps[i].data + bytes_written, bytes_to_copy);
            bit_TnOF_writeBlock(T, block_num, &buf);
            cost++;
            block_num++;
            bytes_written += bytes_to_copy;
        }
    }
    bit_TnOF_close(T);
    // printf("Year Study index saved to YEAR_STUDY.idx\n");

    // Save Speciality bitmaps (6 bitmaps)
    bit_TnOF_open(&T, "SPECIALITY.idx", 'N');
    bit_TnOF_setHeader(T, "num_students", spec_idx->bitmaps[0].num_students);
    bit_TnOF_setHeader(T, "num_bytes", spec_idx->bitmaps[0].num_bytes);

    block_num = 1;
    for (int i = 0; i < 6; i++) {
        bytes_written = 0;
        while (bytes_written < spec_idx->bitmaps[i].num_bytes) {
            int bytes_to_copy = (spec_idx->bitmaps[i].num_bytes - bytes_written < MAXN) ?
                                (spec_idx->bitmaps[i].num_bytes - bytes_written) : MAXN;
            memcpy(buf.tab, spec_idx->bitmaps[i].data + bytes_written, bytes_to_copy);
            bit_TnOF_writeBlock(T, block_num, &buf);
            cost++;
            block_num++;
            bytes_written += bytes_to_copy;
        }
    }
    bit_TnOF_close(T);
    // printf("Speciality index saved to SPECIALITY.idx\n");

    // Save Birth Year bitmaps (6 bitmaps)
    bit_TnOF_open(&T, "BIRTH_YEAR.idx", 'N');
    bit_TnOF_setHeader(T, "num_students", by_idx->bitmaps[0].num_students);
    bit_TnOF_setHeader(T, "num_bytes", by_idx->bitmaps[0].num_bytes);

    block_num = 1;
    for (int i = 0; i < 6; i++) {
        bytes_written = 0;
        while (bytes_written < by_idx->bitmaps[i].num_bytes) {
            int bytes_to_copy = (by_idx->bitmaps[i].num_bytes - bytes_written < MAXN) ?
                                (by_idx->bitmaps[i].num_bytes - bytes_written) : MAXN;
            memcpy(buf.tab, by_idx->bitmaps[i].data + bytes_written, bytes_to_copy);
            bit_TnOF_writeBlock(T, block_num, &buf);
            cost++;
            block_num++;
            bytes_written += bytes_to_copy;
        }
    }
    bit_TnOF_close(T);
    // printf("Birth Year index saved to BIRTH_YEAR.idx\n");

    // printf("All bitmap indexes saved! Cost: %ld writes\n", cost);
    return cost;
}

/**** ****************************************** ****/
/**** loading birmaps from files               ****/
/**** ****************************************** ****/



long load_bitmaps_from_files(BloodTypeIndex *bt_idx, ResidentIndex *res_idx, GenderIndex * gen_idx,
                             YearStudyIndex *ys_idx, SpecialityIndex *spec_idx,
                             BirthYearIndex *by_idx) {
    long c = 0;
    bit_TnOF *T;
    bit_blk buf;

    // Load Blood Type bitmaps (8 bitmaps)
    bit_TnOF_open(&T, "BLOOD_TYPE.idx", 'E');
    int num_students = bit_TnOF_getHeader(T, "num_students");
    int num_bytes = bit_TnOF_getHeader(T, "num_bytes");

    long block_num = 1;
    for (int i = 0; i < 8; i++) {
        bt_idx->bitmaps[i].num_students = num_students;
        bt_idx->bitmaps[i].num_bytes = num_bytes;
        bt_idx->bitmaps[i].data = malloc(num_bytes);

        int bytes_read = 0;
        while (bytes_read < num_bytes) {
            bit_TnOF_readBlock(T, block_num, &buf);
            c++;
            int bytes_to_copy = (num_bytes - bytes_read < MAXN) ?
                                (num_bytes - bytes_read) : MAXN;
            memcpy(bt_idx->bitmaps[i].data + bytes_read, buf.tab, bytes_to_copy);
            block_num++;
            bytes_read += bytes_to_copy;
        }
    }
    bit_TnOF_close(T);
    // printf("Blood Type index loaded from BLOOD_TYPE.idx\n");

    // Load Resident bitmap
    bit_TnOF_open(&T, "RESIDENT.idx", 'E');
    num_students = bit_TnOF_getHeader(T, "num_students");
    num_bytes = bit_TnOF_getHeader(T, "num_bytes");

    block_num = 1;
    // Load resident
    res_idx->resident.num_students = num_students;
    res_idx->resident.num_bytes = num_bytes;
    res_idx->resident.data = malloc(num_bytes);

    int bytes_read = 0;
    while (bytes_read < num_bytes) {
        bit_TnOF_readBlock(T, block_num, &buf);
        c++;
        int bytes_to_copy = (num_bytes - bytes_read < MAXN) ?
                            (num_bytes - bytes_read) : MAXN;
        memcpy(res_idx->resident.data + bytes_read, buf.tab, bytes_to_copy);
        block_num++;
        bytes_read += bytes_to_copy;
    }

    // printf("Resident index loaded from RESIDENT.idx\n");
    bit_TnOF_close(T);

    //Load gender bitmap (1 optimzied)
    bit_TnOF_open(&T, "GENDER.idx", 'E');
    num_students = bit_TnOF_getHeader(T, "num_students");
    num_bytes = bit_TnOF_getHeader(T, "num_bytes");
    block_num = 1;
    gen_idx->male.num_students = num_students;
    gen_idx->male.num_bytes = num_bytes;
    gen_idx->male.data = malloc(num_bytes);

    bytes_read = 0;
    while (bytes_read < num_bytes) {
        bit_TnOF_readBlock(T, block_num, &buf);
        c++;
        int bytes_to_copy = (num_bytes - bytes_read < MAXN) ?
                            (num_bytes - bytes_read ) : MAXN;
        memcpy(gen_idx->male.data + bytes_read, buf.tab, bytes_to_copy);
        block_num++;
        bytes_read += bytes_to_copy;
    }
    bit_TnOF_close(T);
    //printf("Gender idx succefully laoded");


    // Load Year Study bitmaps (5 bitmaps)
    bit_TnOF_open(&T, "YEAR_STUDY.idx", 'E');
    num_students = bit_TnOF_getHeader(T, "num_students");
    num_bytes = bit_TnOF_getHeader(T, "num_bytes");

    block_num = 1;
    for (int i = 0; i < 5; i++) {
        ys_idx->bitmaps[i].num_students = num_students;
        ys_idx->bitmaps[i].num_bytes = num_bytes;
        ys_idx->bitmaps[i].data = malloc(num_bytes);

        bytes_read = 0;
        while (bytes_read < num_bytes) {
            bit_TnOF_readBlock(T, block_num, &buf);
            c++;
            int bytes_to_copy = (num_bytes - bytes_read < MAXN) ?
                                (num_bytes - bytes_read) : MAXN;
            memcpy(ys_idx->bitmaps[i].data + bytes_read, buf.tab, bytes_to_copy);
            block_num++;
            bytes_read += bytes_to_copy;
        }
    }
    bit_TnOF_close(T);
    // printf("Year Study index loaded from YEAR_STUDY.idx\n");

    // Load Speciality bitmaps (6 bitmaps)
    bit_TnOF_open(&T, "SPECIALITY.idx", 'E');
    num_students = bit_TnOF_getHeader(T, "num_students");
    num_bytes = bit_TnOF_getHeader(T, "num_bytes");

    block_num = 1;
    for (int i = 0; i < 6; i++) {
        spec_idx->bitmaps[i].num_students = num_students;
        spec_idx->bitmaps[i].num_bytes = num_bytes;
        spec_idx->bitmaps[i].data = malloc(num_bytes);

        bytes_read = 0;
        while (bytes_read < num_bytes) {
            bit_TnOF_readBlock(T, block_num, &buf);
            c++;
            int bytes_to_copy = (num_bytes - bytes_read < MAXN) ?
                                (num_bytes - bytes_read) : MAXN;
            memcpy(spec_idx->bitmaps[i].data + bytes_read, buf.tab, bytes_to_copy);
            block_num++;
            bytes_read += bytes_to_copy;
        }
    }
    bit_TnOF_close(T);
    // printf("Speciality index loaded from SPECIALITY.idx\n");

    // Load Birth Year bitmaps (6 bitmaps)
    bit_TnOF_open(&T, "BIRTH_YEAR.idx", 'E');
    num_students = bit_TnOF_getHeader(T, "num_students");
    num_bytes = bit_TnOF_getHeader(T, "num_bytes");

    block_num = 1;
    for (int i = 0; i < 6; i++) {
        by_idx->bitmaps[i].num_students = num_students;
        by_idx->bitmaps[i].num_bytes = num_bytes;
        by_idx->bitmaps[i].data = malloc(num_bytes);

        bytes_read = 0;
        while (bytes_read < num_bytes) {
            bit_TnOF_readBlock(T, block_num, &buf);
            c++;
            int bytes_to_copy = (num_bytes - bytes_read < MAXN) ?
                                (num_bytes - bytes_read) : MAXN;
            memcpy(by_idx->bitmaps[i].data + bytes_read, buf.tab, bytes_to_copy);
            block_num++;
            bytes_read += bytes_to_copy;
        }
    }
    bit_TnOF_close(T);
    // printf("Birth Year index loaded from BIRTH_YEAR.idx\n");

    // printf("All bitmap indexes loaded! Cost: %ld reads\n", cost);
    return c;
}



/**** ******************************************  ****/
/**** The intermediate functions and declarations ****/
/**** ******************************************  ****/

int rand_between(int n, int m) {
    return n + rand() % (m - n + 1);
}


void create_name(student *A, int type) {
    int n = rand_between(4, 12);
    char *target;

    if (type == 1) target = A->family_name;
    else target = A->first_name;

    target[0] = rand_between('A', 'Z');
    for (int i = 1; i < n; i++) {
        target[i] = rand_between('a', 'z');
    }
    target[n] = '\0';
}

int days_in_month(int m, int y) {
    switch (m) {
        case 2:  return (y % 400 == 0) || (y % 4 == 0 && y % 100 != 0) ? 29 : 28;
        case 4: case 6: case 9: case 11: return 30;
        default: return 31;
    }
}

void create_date(student *A) {
    int yr  = rand_between(2003, 2008);
    int mn  = rand_between(1, 12);
    int day = rand_between(1, days_in_month(mn, yr));
    // Directly write into fixed-size string in the struct
    snprintf(A->date_birth, sizeof(A->date_birth), "%04d-%02d-%02d", yr, mn, day);
}


/**** styling and print functions ****/

void LnOF_print_block(LnOF_std *F, long block_num) {
    LnOF_blk buf;

    if (block_num <= getHeader(F, "tail")) {
        LnOF_readBlock(F, block_num, &buf);

        printf("\n");
        printf("******************** BLOCK %ld *************************\n", block_num);
        printf("* Number of records inserted   = %-3d                  *\n", buf.nb);
        printf("* Number of Next Block (link) = %-3ld                  *\n", buf.next);
        printf("*******************************************************\n\n");

        printf("=====================================================================================================================\n");
        printf("| %-3s | %-6s | %-12s | %-12s | %-19s | %-4s | %-35s | %-3s |\n",
               "off", "ID", "LastName", "FirstName", "Wilaya", "Year", "Spec", "Res");
        printf("======================================================================================================================\n");

        for (int i = 0; i < buf.nb; i++) {
            student s = buf.tab[i];

            printf("| %-3d | %-6d | %-12.12s | %-12.12s | %-18.18s | %-4.4s | %-35.35s | %-3d |\n",
                   i,
                   s.student_id,
                   s.family_name,
                   s.first_name,
                   s.wilaya_birth,
                   s.year_study,
                   s.speciality,
                   s.resident_uc);
        }

        printf("======================================================================================================================\n\n");
        printf("********************** END OF BLOCK %ld **********************\n", block_num);
    }
}


void print_student_table_header(void) {
    printf("===============================================================================================================\n");
    printf("| %-3s | %-3s | %-5s | %-10s | %-10s | %-10s | %-10s | %-3s | %-3s | %-3s | %-20s | %-3s |\n",
           "Blk", "Pos", "ID", "LastName", "FirstName", "BirthDate",
           "Wilaya", "G", "BT", "Yr", "Speciality", "Res");
    printf("===============================================================================================================\n");
}

void display_student(student s, long block_num, long pos) {
    printf("| %-3ld | %-3ld | %-5d | %-10.10s | %-10.10s | %-10.10s | %-10.10s | %-3s | %-3.3s | %-3.3s | %-20.20s | %-3s |\n",
           block_num,                 // block number
           pos,                       // position in block
           s.student_id,
           s.family_name,
           s.first_name,
           s.date_birth,
           s.wilaya_birth,
           (s.gender == 1 ? "M" : "F"),
           s.blood_type,
           s.year_study,
           s.speciality,
           (s.resident_uc ? "Yes" : "No"));
}



/**** ****************************************** ****/
/**** The LOF abstract machines               ****/
/**** ****************************************** ****/

void Lof_open(Lof_std **F, const char *fname, char mode) {
    *F = malloc(sizeof(Lof_std));
    if (mode == 'E' || mode == 'e') {
        (*F)->f = fopen(fname, "rb+");
        if ((*F)->f == NULL) {
            perror("Lof_open");
            exit(EXIT_FAILURE);
        }
        fread(&((*F)->h), sizeof(lof_hdr), 1, (*F)->f);
    } else { // 'N' -> new file
        (*F)->f = fopen(fname, "wb+");
        if ((*F)->f == NULL) {
            perror("Lof_open");
            exit(EXIT_FAILURE);
        }
        (*F)->h.nblk = 0;
        fwrite(&((*F)->h), sizeof(lof_hdr), 1, (*F)->f);
    }
}

void Lof_close(Lof_std *F) {
    fseek(F->f, 0L, SEEK_SET);
    fwrite(&(F->h), sizeof(lof_hdr), 1, F->f);
    fclose(F->f);
    free(F);
}

void Lof_readBlock(Lof_std *F, long i, lof_blk *buf) {
    fseek(F->f, sizeof(lof_hdr) + (i - 1) * sizeof(lof_blk), SEEK_SET);
    fread(buf, sizeof(lof_blk), 1, F->f);
}

void Lof_writeBlock(Lof_std *F, long i, lof_blk *buf) {
    fseek(F->f, sizeof(lof_hdr) + (i - 1) * sizeof(lof_blk), SEEK_SET);
    fwrite(buf, sizeof(lof_blk), 1, F->f);
}

long Lof_allocBlock(Lof_std *F) {
    long i = F->h.nblk + 1;
    F->h.nblk++;
    return i;
}


void printBitmap(const Bitmap *bm, const char *name) {
    if (!bm || !bm->data) return;
    printf("Bitmap: %s (num_students=%d, num_bytes=%d)\n", name, bm->num_students, bm->num_bytes);
    for (int i = 0; i < bm->num_bytes; i++) {
        for (int bit = 0; bit < 8; bit++) {
            int pos = i * 8 + bit;
            if (pos >= bm->num_students) break;
            printf("%d", getBit(bm, pos));
        }
        printf(" ");  // space between bytes
    }
    printf("\n\n");
}



void Lof_print_block(Lof_std *F, long block_num) {
    lof_blk buf;
    Lof_readBlock(F, block_num, &buf);
    printf("\n--- LOF Block %ld (nb=%ld) ---\n", block_num, buf.nb);
    print_student_table_header();
    for (long i = 0; i < buf.nb; i++) {
        display_student(buf.tab[i], block_num, i);
    }
}
/**** ****************************************** ****/
/**** For ID generation                          ****/
/**** ****************************************** ****/

/* Call once before generating students */
void init_id_generator(void) {
    for (int i = 0; i < ID_COUNT; i++)
        id_pool[i] = ID_MIN + i;

    srand((unsigned)time(NULL));

    /* Fisher–Yates shuffle */
    for (int i = ID_COUNT - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int tmp = id_pool[i];
        id_pool[i] = id_pool[j];
        id_pool[j] = tmp;
    }

    id_pos = 0;
    id_initialized = 1;
}

/* Returns a unique random ID, or -1 if exhausted */
int get_random_unique_id(void) {
    if (!id_initialized)
        init_id_generator();

    if (id_pos >= ID_COUNT)
        return -1;  // no IDs left

    return id_pool[id_pos++];
}