//
// Created by Musne on 12/29/2025.
//

#include "file_structures.h"

BloodTypeIndex g_blood_type_idx;
ResidentIndex g_resident_idx;
YearStudyIndex g_year_study_idx;
SpecialityIndex g_speciality_idx;
BirthYearIndex g_birth_year_idx;


const char *wilayas[59] = {
    "", // index 0 unused
    "Adrar", "Chlef", "Laghouat", "Oum El Bouaghi",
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

const char *study_years[6] = { "", "1CP", "2CP", "1CS", "2CS", "3CS" };// study year

const char *fixed_speciality[4] = {
    "",
    "Integrated Preparatory Classes",  // 1CP
    "Integrated Preparatory Classes",  // 2CP
    "Common Core"                      // 1CS
}; //1cp, 2cp and 1cs

const char *cs_speciality[5] = {
    "",
    "Information Systems and Technologies (SIT)",
    "Computer Systems (SIQ)",
    "Software and Computer Systems (SIL)",
    "Intelligent Systems and Data (SID)",
};//2cs and 3cs

const char *blood_types[9] = {
    "",     // index 0 unused
    "O+","A+","B+","O-","A-","AB+","B-","AB-"
};

/**** ****************************************** ****/
/**** The LnOF abstract machines                 ****/
/**** ****************************************** ****/

void LnOF_open(LnOF_std **F, const char *fname, char mode)
{
    *F = malloc( sizeof( LnOF_std) );
    if ( mode == 'E' || mode == 'e' ) {
        // opening an existing LnOF file ...
        (*F)->f = fopen( fname, "rb+" );
        if ( (*F)->f == NULL ) {
            perror( "LnOF_open" );
            exit( EXIT_FAILURE );
        }
        // loading header part in main memory (in (*F)->h)
        fread( &((*F)->h), sizeof(LnOF_hdr), 1, (*F)->f );
    }
    else { // mode == 'N' || mode == 'n'
        // creating a new LnOF file ...
        (*F)->f = fopen( fname, "wb+" );
        if ( (*F)->f == NULL ) {
            perror( "LnOF_open" );
            exit( EXIT_FAILURE );
        }
        // initializing the header part in main memory (in (*)->h)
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

void LnOF_readBlock(LnOF_std *F, long i, LnOF_blk *buf)
{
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
}

long LnOF_allocBlock(LnOF_std *F){
long i;
       i=F->h.nblk+1;
       F->h.nblk++;
   return i;
}
void LnOF_freeBlock(LnOF_std *F, long i){ //remark we always free from last node, so this abstract machine is custom
    LnOF_blk buf;
    if (i>1) {
        LnOF_readBlock(F,i-1,&buf);
        buf.next=-1;
        LnOF_writeBlock(F,i,&buf);
        setHeader(F,"tail",i-1);
        setHeader(F,"nblk",i-1);
    }
    else { //means were deleting the entire file
        setHeader(F,"head",0);   //must treat setting the number of records to 0 in the delete function
        setHeader(F,"tail",0);
        setHeader(F,"nblk",0);
    }
}


/**** ****************************************** ****/
/**** The primary index abstract machines        ****/
/**** ****************************************** ****/

void idx_TOF_open( idx_TOF **F, char *fname, char mode )
{
   *F = malloc( sizeof( idx_TOF) );
   if ( mode == 'E' || mode == 'e' ) {
        // opening an existing TOF file ...
	(*F)->f = fopen( fname, "rb+" );
	if ( (*F)->f == NULL ) {
           perror( "idx_TOF_open" );
           exit( EXIT_FAILURE );
        }
        // loading header part in main memory (in (*F)->h)
	fread( &((*F)->h), sizeof(idx_hdr), 1, (*F)->f );
   }
   else { // mode == 'N' || mode == 'n'
        // creating a new TOF file ...
	(*F)->f = fopen( fname, "wb+" );
	if ( (*F)->f == NULL ) {
           perror( "idx_TOF_open" );
           exit( EXIT_FAILURE );
        }
        // initializing the header part in main memory (in (*F)->h)
	(*F)->h.nBlock = 0;
	(*F)->h.nIns = 0;
	(*F)->h.nDel = 0;
	fwrite( &((*F)->h), sizeof(idx_hdr), 1, (*F)->f );
   }
}


// close a TOF file :
// the header is first saved at the beginning of the file and the idx_TOF variable is freed
void idx_TOF_close( idx_TOF *F )
{
   // saving header part in secondary memory (at the beginning of the stream F->f)
   fseek(F->f, 0L, SEEK_SET);
   fwrite( &F->h, sizeof(idx_hdr), 1, F->f );
   fclose(F->f);
   free( F );
}


// reading data block number i into variable buf
void idx_TOF_readBlock( idx_TOF *F, long i, idx_blk *buf )
{
   fseek(F->f, sizeof(idx_hdr) + (i-1)*sizeof(idx_blk), SEEK_SET);
   fread( buf, sizeof(idx_blk), 1, F->f );
}


// writing the contents of the variable buf in data block number i
void idx_TOF_writeBlock( idx_TOF *F, long i, idx_blk *buf )
{
   fseek(F->f, sizeof(idx_hdr) + (i-1)*sizeof(idx_blk), SEEK_SET);
   fwrite( buf, sizeof(idx_blk), 1, F->f );
}


// header modification
void idx_TOF_setHeader( idx_TOF *F , char *hname , long val )
{
   if ( strcmp( hname , "nBlock" ) == 0 ) { F->h.nBlock = val; return; }
   if ( strcmp( hname , "nIns" ) == 0 ) { F->h.nIns = val; return; }
   if ( strcmp( hname , "nDel" ) == 0 ) { F->h.nDel = val; return; }
   fprintf(stderr, "setHeader : Unknown headerName: \"%s\"\n", hname);
}


// header value
long idx_TOF_getHeader( idx_TOF *F , char * hname )
{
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
         //loading header part in main memory
        fread( &((*T)->h), sizeof(bit_hdr), 1, (*T)->f );
    }
    else {
        (*T)->f = fopen( fname, "wb+" );
        if ( (*T)->f == NULL ) {
            perror( "bit_TnOF_open" );
            exit( EXIT_FAILURE );
        }
        //initializing header in main memory
        (*T)->h.num_bytes=0;
        (*T)->h.num_students=0;
        fwrite( &((*T)->h), sizeof(bit_hdr), 1, (*T)->f );
    }
};
void bit_TnOF_close( bit_TnOF *T ) {
    fseek( T->f, 0, SEEK_SET );
    fwrite(&T->h, sizeof(bit_hdr), 1, T->f );
    fclose( T->f );
    free( T );
};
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



// ============================================================================
// BASIC BITMAP OPERATIONS - IMPLEMENTATION
// ============================================================================

Bitmap createBitmap(int num_students) {
    Bitmap bm;
    bm.num_students = num_students;
    bm.num_bytes = (num_students + 7) / 8;  // Round up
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

void freeBitmap(Bitmap *bm) {
    if (bm->data != NULL) {
        free(bm->data);
        bm->data = NULL;
    }
}

// ============================================================================
// HELPER FUNCTIONS TO MAP VALUES TO BITMAP INDICES - IMPLEMENTATION
// ============================================================================

int getBloodTypeIndex(const char *blood_type) {
    // blood_types[1] = "O+", blood_types[2] = "A+", ..., blood_types[8] = "AB-"
    // We need to return 0-7 for bitmap indices
    for (int i = 1; i <= 8; i++) {
        if (strcmp(blood_type, blood_types[i]) == 0) {
            return i - 1;  // Return 0-7
        }
    }
    return -1;
}

int getYearStudyIndex(const char *year_study) {
    // study_years[1] = "1CP", study_years[2] = "2CP", ..., study_years[5] = "3CS"
    // We need to return 0-4 for bitmap indices
    for (int i = 1; i <= 5; i++) {
        if (strcmp(year_study, study_years[i]) == 0) {
            return i - 1;  // Return 0-4
        }
    }
    return -1;
}

int getSpecialityIndex(const char *speciality) {
    // Check fixed_speciality first (indices 1-3)
    for (int i = 1; i <= 3; i++) {
        if (strcmp(speciality, fixed_speciality[i]) == 0) {
            // fixed_speciality[1] = "IPC" -> bitmap index 0
            // fixed_speciality[2] = "IPC" -> bitmap index 0
            // fixed_speciality[3] = "Common Core" -> bitmap index 1
            if (i == 1 || i == 2) return 0;  // Integrated Preparatory Classes
            if (i == 3) return 1;             // Common Core
        }
    }

    // Check cs_speciality (indices 1-4)
    for (int i = 1; i <= 4; i++) {
        if (strcmp(speciality, cs_speciality[i]) == 0) {
            // cs_speciality[1] = "SIT" -> bitmap index 2
            // cs_speciality[2] = "SIQ" -> bitmap index 3
            // cs_speciality[3] = "SIL" -> bitmap index 4
            // cs_speciality[4] = "SID" -> bitmap index 5
            return i + 1;  // Return 2-5
        }
    }

    return -1;
}

int getBirthYearIndex(int year) {
    if (year >= 2003 && year <= 2008) {
        return year - 2003;
    }
    return -1;
}

int extractYearFromDate(const char *date) {
    if (date == NULL || strlen(date) < 4) return -1;

    char year_str[5];
    strncpy(year_str, date, 4);
    year_str[4] = '\0';
    return atoi(year_str);
}

// ============================================================================
// INITIALIZE AND FREE ALL BITMAP INDEXES - IMPLEMENTATION
// ============================================================================

void initializeAllBitmaps(BloodTypeIndex *bt_idx, ResidentIndex *res_idx,
                          YearStudyIndex *ys_idx, SpecialityIndex *spec_idx,
                          BirthYearIndex *by_idx, int num_students) {
    // Blood Type: 8 bitmaps
    for (int i = 0; i < 8; i++) {
        bt_idx->bitmaps[i] = createBitmap(num_students);
    }

    // Resident: 2 bitmaps
    res_idx->resident_yes = createBitmap(num_students);
    res_idx->resident_no = createBitmap(num_students);

    // Year Study: 5 bitmaps
    for (int i = 0; i < 5; i++) {
        ys_idx->bitmaps[i] = createBitmap(num_students);
    }

    // Speciality: 6 bitmaps
    for (int i = 0; i < 6; i++) {
        spec_idx->bitmaps[i] = createBitmap(num_students);
    }

    // Birth Year: 6 bitmaps (2003-2008)
    for (int i = 0; i < 6; i++) {
        by_idx->bitmaps[i] = createBitmap(num_students);
    }
}

void freeAllBitmaps(BloodTypeIndex *bt_idx, ResidentIndex *res_idx,
                    YearStudyIndex *ys_idx, SpecialityIndex *spec_idx,
                    BirthYearIndex *by_idx) {
    // Free Blood Type bitmaps
    for (int i = 0; i < 8; i++) {
        freeBitmap(&(bt_idx->bitmaps[i]));
    }

    // Free Resident bitmaps
    freeBitmap(&(res_idx->resident_yes));
    freeBitmap(&(res_idx->resident_no));

    // Free Year Study bitmaps
    for (int i = 0; i < 5; i++) {
        freeBitmap(&(ys_idx->bitmaps[i]));
    }

    // Free Speciality bitmaps
    for (int i = 0; i < 6; i++) {
        freeBitmap(&(spec_idx->bitmaps[i]));
    }

    // Free Birth Year bitmaps
    for (int i = 0; i < 6; i++) {
        freeBitmap(&(by_idx->bitmaps[i]));
    }
}

// ============================================================================
// UPDATE AND CLEAR BITMAPS FOR STUDENTS - IMPLEMENTATION
// ============================================================================

void updateBitmapsForStudent(BloodTypeIndex *bt_idx, ResidentIndex *res_idx,
                             YearStudyIndex *ys_idx, SpecialityIndex *spec_idx,
                             BirthYearIndex *by_idx, student *s, int position) {
    // Update Blood Type bitmap
    int bt_index = getBloodTypeIndex(s->blood_type);
    if (bt_index != -1) {
        setBit(&(bt_idx->bitmaps[bt_index]), position);
    }

    // Update Resident bitmap
    if (s->resident_uc) {
        setBit(&(res_idx->resident_yes), position);
    } else {
        setBit(&(res_idx->resident_no), position);
    }

    // Update Year Study bitmap
    int ys_index = getYearStudyIndex(s->year_study);
    if (ys_index != -1) {
        setBit(&(ys_idx->bitmaps[ys_index]), position);
    }

    // Update Speciality bitmap
    int spec_index = getSpecialityIndex(s->speciality);
    if (spec_index != -1) {
        setBit(&(spec_idx->bitmaps[spec_index]), position);
    }

    // Update Birth Year bitmap
    int year = extractYearFromDate(s->date_birth);
    int by_index = getBirthYearIndex(year);
    if (by_index != -1) {
        setBit(&(by_idx->bitmaps[by_index]), position);
    }
}

void clearBitmapsForStudent(BloodTypeIndex *bt_idx, ResidentIndex *res_idx,
                            YearStudyIndex *ys_idx, SpecialityIndex *spec_idx,
                            BirthYearIndex *by_idx, student *s, int position) {
    // Clear Blood Type bitmap
    int bt_index = getBloodTypeIndex(s->blood_type);
    if (bt_index != -1) {
        clearBit(&(bt_idx->bitmaps[bt_index]), position);
    }

    // Clear Resident bitmap
    if (s->resident_uc) {
        clearBit(&(res_idx->resident_yes), position);
    } else {
        clearBit(&(res_idx->resident_no), position);
    }

    // Clear Year Study bitmap
    int ys_index = getYearStudyIndex(s->year_study);
    if (ys_index != -1) {
        clearBit(&(ys_idx->bitmaps[ys_index]), position);
    }

    // Clear Speciality bitmap
    int spec_index = getSpecialityIndex(s->speciality);
    if (spec_index != -1) {
        clearBit(&(spec_idx->bitmaps[spec_index]), position);
    }

    // Clear Birth Year bitmap
    int year = extractYearFromDate(s->date_birth);
    int by_index = getBirthYearIndex(year);
    if (by_index != -1) {
        clearBit(&(by_idx->bitmaps[by_index]), position);
    }
}

// ============================================================================
// SAVE BITMAP INDEXES TO FILES - IMPLEMENTATION USING ABSTRACT MACHINES
// ============================================================================

long saveBitmapIndexesToFiles(BloodTypeIndex *bt_idx, ResidentIndex *res_idx,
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
    bit_TnOF_setHeader(T, "num_students", res_idx->resident_yes.num_students);
    bit_TnOF_setHeader(T, "num_bytes", res_idx->resident_yes.num_bytes);

    block_num = 1;
    // Save resident_yes
    int bytes_written = 0;
    while (bytes_written < res_idx->resident_yes.num_bytes) {
        int bytes_to_copy = (res_idx->resident_yes.num_bytes - bytes_written < MAXN) ?
                            (res_idx->resident_yes.num_bytes - bytes_written) : MAXN;
        memcpy(buf.tab, res_idx->resident_yes.data + bytes_written, bytes_to_copy);
        bit_TnOF_writeBlock(T, block_num, &buf);
        cost++;
        block_num++;
        bytes_written += bytes_to_copy;
    }
    // Save resident_no
    bytes_written = 0;
    while (bytes_written < res_idx->resident_no.num_bytes) {
        int bytes_to_copy = (res_idx->resident_no.num_bytes - bytes_written < MAXN) ?
                            (res_idx->resident_no.num_bytes - bytes_written) : MAXN;
        memcpy(buf.tab, res_idx->resident_no.data + bytes_written, bytes_to_copy);
        bit_TnOF_writeBlock(T, block_num, &buf);
        cost++;
        block_num++;
        bytes_written += bytes_to_copy;
    }
    bit_TnOF_close(T);
    // printf("Resident index saved to RESIDENT.idx\n");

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

// ============================================================================
// LOAD BITMAP INDEXES FROM FILES - IMPLEMENTATION USING ABSTRACT MACHINES
// ============================================================================

long loadBitmapIndexesFromFiles(BloodTypeIndex *bt_idx, ResidentIndex *res_idx,
                                 YearStudyIndex *ys_idx, SpecialityIndex *spec_idx,
                                 BirthYearIndex *by_idx) {
    long cost = 0;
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
            cost++;
            int bytes_to_copy = (num_bytes - bytes_read < MAXN) ?
                                (num_bytes - bytes_read) : MAXN;
            memcpy(bt_idx->bitmaps[i].data + bytes_read, buf.tab, bytes_to_copy);
            block_num++;
            bytes_read += bytes_to_copy;
        }
    }
    bit_TnOF_close(T);
    // printf("Blood Type index loaded from BLOOD_TYPE.idx\n");

    // Load Resident bitmaps (2 bitmaps)
    bit_TnOF_open(&T, "RESIDENT.idx", 'E');
    num_students = bit_TnOF_getHeader(T, "num_students");
    num_bytes = bit_TnOF_getHeader(T, "num_bytes");

    block_num = 1;
    // Load resident_yes
    res_idx->resident_yes.num_students = num_students;
    res_idx->resident_yes.num_bytes = num_bytes;
    res_idx->resident_yes.data = malloc(num_bytes);

    int bytes_read = 0;
    while (bytes_read < num_bytes) {
        bit_TnOF_readBlock(T, block_num, &buf);
        cost++;
        int bytes_to_copy = (num_bytes - bytes_read < MAXN) ?
                            (num_bytes - bytes_read) : MAXN;
        memcpy(res_idx->resident_yes.data + bytes_read, buf.tab, bytes_to_copy);
        block_num++;
        bytes_read += bytes_to_copy;
    }

    // Load resident_no
    res_idx->resident_no.num_students = num_students;
    res_idx->resident_no.num_bytes = num_bytes;
    res_idx->resident_no.data = malloc(num_bytes);

    bytes_read = 0;
    while (bytes_read < num_bytes) {
        bit_TnOF_readBlock(T, block_num, &buf);
        cost++;
        int bytes_to_copy = (num_bytes - bytes_read < MAXN) ?
                            (num_bytes - bytes_read) : MAXN;
        memcpy(res_idx->resident_no.data + bytes_read, buf.tab, bytes_to_copy);
        block_num++;
        bytes_read += bytes_to_copy;
    }
    bit_TnOF_close(T);
    // printf("Resident index loaded from RESIDENT.idx\n");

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
            cost++;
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
            cost++;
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
            cost++;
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
    return cost;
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



