//
// Created by Musne on 12/29/2025.
//

#ifndef FILE_STRUCTURES_H
#define FILE_STRUCTURES_H

#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "stdbool.h"




/**** ****************************************** ****/
/**** The file structure used (LnOF)             ****/
/**** ****************************************** ****/

#define MAXTAB 40 //max number of records in one block
#define MAXN 1024 //max number of bytes in bitmaps

typedef struct {
    int student_id;
    char family_name[31];
    char first_name[31];
    char date_birth[11];      // Format: YYYY-MM-DD
    char wilaya_birth[31];
    int gender;               // 1: male, 2: female
    char blood_type[4];       // O+, A+, B+, etc.
    char year_study[4];       // 1CP, 2CP, 1CS, 2CS, 3CS
    char speciality[50];
    bool resident_uc;
} student;


typedef struct blk{
    student tab[MAXTAB];
    long next;
    long nb;
}LnOF_blk;   //struct for a block of students


typedef struct hdr{
    long head;
    long tail;//is NB
    long nblk;
}LnOF_hdr;

typedef struct LnOF_ {
    FILE *f;
    LnOF_hdr h;
}LnOF_std;

/**** The functions of the abstract machine      ****/

void LnOF_open(LnOF_std **F, const char *fname, char mode);
//open a LnOF file depending on the mode
void LnOF_close(LnOF_std *F); // closing the file
void LnOF_readBlock(LnOF_std *F, long i, LnOF_blk *buf);
void LnOF_writeBlock(LnOF_std *F, long i, LnOF_blk *buf);
void setHeader(LnOF_std *F, char *hname, long val);
long getHeader(LnOF_std *F, char *hname);
long LnOF_allocBlock(LnOF_std *F);
void LnOF_freeBlock(LnOF_std *F, long i);


/**** ****************************************** ****/
/**** The primary index structures               ****/
/**** ****************************************** ****/

/*** in main memory ***/
typedef struct idx__{
    int key;//which is student id;
    long block,offset;//adress of the key;
}idx;

typedef struct idx_ {
    idx *tab;
    int sz;//represnts size
}idx_table;

/*** in secondary memory (backup files) ***/

#define uaf 0.75
typedef struct blk_idx {
    idx tab[MAXTAB];
    long nb;
}idx_blk;

typedef struct hdr_idx {
    long nBlock;
    long nIns;
    long nDel;
} idx_hdr;

typedef struct idx_TOFidx {
    FILE *f;
    idx_hdr h;
}idx_TOF;

/**** The functions of the abstract machine      ****/

void idx_TOF_open( idx_TOF **F, char *fname, char mode );

// close a TOF file :
// the header is first saved at the beginning of the file and the idx_TOF variable is freed
void idx_TOF_close( idx_TOF *F );

// reading data block number i into variable buf
void idx_TOF_readBlock( idx_TOF *F, long i, idx_blk *buf );

// writing the contents of the variable buf in data block number i
void idx_TOF_writeBlock( idx_TOF *F, long i, idx_blk *buf );

// header modification
void idx_TOF_setHeader( idx_TOF *F , char *hname , long val );

// header value
long idx_TOF_getHeader( idx_TOF *F , char * hname );


/**** ****************************************** ****/
/**** The bitmap structures and operations       ****/
/**** ****************************************** ****/

typedef struct {
    unsigned char *data;  // Dynamic array of bytes
    int num_students;     // Total number of students
    int num_bytes;        // Number of bytes (num_students / 8, rounded up)
} Bitmap;

// ============================================================================
// BITMAP INDEX STRUCTURES FOR EACH FIELD
// ============================================================================

// Blood Type Index (8 bitmaps for 8 blood types)
// Indices: 0:O+, 1:A+, 2:B+, 3:O-, 4:A-, 5:AB+, 6:B-, 7:AB-
typedef struct {
    Bitmap bitmaps[8];
} BloodTypeIndex;

// Resident Index (2 bitmaps)
typedef struct {
    Bitmap resident_yes;
    Bitmap resident_no;
} ResidentIndex;

// Year Study Index (5 bitmaps)
// Indices: 0:1CP, 1:2CP, 2:1CS, 3:2CS, 4:3CS
typedef struct {
    Bitmap bitmaps[5];
} YearStudyIndex;

// Speciality Index (6 bitmaps)
// Indices: 0:IPC, 1:Common Core, 2:SIT, 3:SIQ, 4:SIL, 5:SID
typedef struct {
    Bitmap bitmaps[6];
} SpecialityIndex;

// Birth Year Index (6 bitmaps for years 2003-2008)
// Indices: 0:2003, 1:2004, 2:2005, 3:2006, 4:2007, 5:2008
typedef struct {
    Bitmap bitmaps[6];
} BirthYearIndex;

/**** bitmap file structures (TnOF) ***/

typedef struct blk_bit {
    unsigned char tab[MAXN];
}bit_blk;

typedef struct hdr_bit {
    int num_students;
    int num_bytes;
}bit_hdr;

typedef struct bitSTR {
    FILE *f;
    bit_hdr h;
}bit_TnOF;

/**** bitmap abstract machines similar to (TnOF) ***/

void bit_TnOF_open( bit_TnOF **T, char *fname, char mode );
void bit_TnOF_close( bit_TnOF *T );
void bit_TnOF_readBlock( bit_TnOF *T, long i, bit_blk *buf );
void bit_TnOF_writeBlock( bit_TnOF *T, long i, bit_blk *buf );
void bit_TnOF_setHeader( bit_TnOF *T,char* hname, long val );
long bit_TnOF_getHeader( bit_TnOF *T, char *hname );



// ============================================================================
// BASIC BITMAP OPERATIONS
// ============================================================================

/**
 * Create and initialize a bitmap for num_students
 * @param num_students: Total number of students
 * @return: Initialized bitmap structure
 */
Bitmap createBitmap(int num_students);

/**
 * Set bit at position to 1
 * @param bm: Pointer to bitmap
 * @param position: Position of the bit (0-indexed)
 */
void setBit(Bitmap *bm, int position);

/**
 * Clear bit at position (set to 0)
 * @param bm: Pointer to bitmap
 * @param position: Position of the bit (0-indexed)
 */
void clearBit(Bitmap *bm, int position);

/**
 * Get bit value at position
 * @param bm: Pointer to bitmap
 * @param position: Position of the bit (0-indexed)
 * @return: 1 if bit is set, 0 otherwise
 */
int getBit(Bitmap *bm, int position);

/**
 * Perform AND operation between two bitmaps
 * @param bm1: First bitmap
 * @param bm2: Second bitmap
 * @return: New bitmap containing result of AND operation
 */
Bitmap bitmapAND(Bitmap *bm1, Bitmap *bm2);

/**
 * Perform OR operation between two bitmaps
 * @param bm1: First bitmap
 * @param bm2: Second bitmap
 * @return: New bitmap containing result of OR operation
 */
Bitmap bitmapOR(Bitmap *bm1, Bitmap *bm2);

/**
 * Free bitmap memory
 * @param bm: Pointer to bitmap to free
 */
void freeBitmap(Bitmap *bm);

// ============================================================================
// HELPER FUNCTIONS TO MAP VALUES TO BITMAP INDICES
// ============================================================================

/**
 * Map blood type string to index (0-7)
 * @param blood_type: Blood type string (e.g., "O+", "A-")
 * @return: Index (0-7) or -1 if invalid
 */
int getBloodTypeIndex(const char *blood_type);

/**
 * Map year study string to index (0-4)
 * @param year_study: Year study string (e.g., "1CP", "2CS")
 * @return: Index (0-4) or -1 if invalid
 */
int getYearStudyIndex(const char *year_study);

/**
 * Map speciality string to index (0-5)
 * @param speciality: Speciality string
 * @return: Index (0-5) or -1 if invalid
 */
int getSpecialityIndex(const char *speciality);

/**
 * Map birth year to index (0-5 for years 2003-2008)
 * @param year: Birth year (2003-2008)
 * @return: Index (0-5) or -1 if invalid
 */
int getBirthYearIndex(int year);

/**
 * Extract year from date string "YYYY-MM-DD"
 * @param date: Date string in format YYYY-MM-DD
 * @return: Year as integer
 */
int extractYearFromDate(const char *date);

// ============================================================================
// INITIALIZE AND FREE ALL BITMAP INDEXES
// ============================================================================

/**
 * Initialize all bitmap indexes for a given number of students
 * @param bt_idx: Pointer to blood type index
 * @param res_idx: Pointer to resident index
 * @param ys_idx: Pointer to year study index
 * @param spec_idx: Pointer to speciality index
 * @param by_idx: Pointer to birth year index
 * @param num_students: Total number of students
 */
void initializeAllBitmaps(BloodTypeIndex *bt_idx, ResidentIndex *res_idx,
                          YearStudyIndex *ys_idx, SpecialityIndex *spec_idx,
                          BirthYearIndex *by_idx, int num_students);

/**
 * Free all bitmap indexes
 * @param bt_idx: Pointer to blood type index
 * @param res_idx: Pointer to resident index
 * @param ys_idx: Pointer to year study index
 * @param spec_idx: Pointer to speciality index
 * @param by_idx: Pointer to birth year index
 */
void freeAllBitmaps(BloodTypeIndex *bt_idx, ResidentIndex *res_idx,
                    YearStudyIndex *ys_idx, SpecialityIndex *spec_idx,
                    BirthYearIndex *by_idx);

// ============================================================================
// UPDATE AND CLEAR BITMAPS FOR STUDENTS
// ============================================================================

/**
 * Update all bitmap indexes for a single student
 * @param bt_idx: Pointer to blood type index
 * @param res_idx: Pointer to resident index
 * @param ys_idx: Pointer to year study index
 * @param spec_idx: Pointer to speciality index
 * @param by_idx: Pointer to birth year index
 * @param s: Pointer to student structure
 * @param position: Position of student in file (0-indexed)
 */
void updateBitmapsForStudent(BloodTypeIndex *bt_idx, ResidentIndex *res_idx,
                             YearStudyIndex *ys_idx, SpecialityIndex *spec_idx,
                             BirthYearIndex *by_idx, student *s, int position);

/**
 * Clear all bitmap indexes for a single student (used during deletion)
 * @param bt_idx: Pointer to blood type index
 * @param res_idx: Pointer to resident index
 * @param ys_idx: Pointer to year study index
 * @param spec_idx: Pointer to speciality index
 * @param by_idx: Pointer to birth year index
 * @param s: Pointer to student structure
 * @param position: Position of student in file (0-indexed)
 */
void clearBitmapsForStudent(BloodTypeIndex *bt_idx, ResidentIndex *res_idx,
                            YearStudyIndex *ys_idx, SpecialityIndex *spec_idx,
                            BirthYearIndex *by_idx, student *s, int position);

// ============================================================================
// SAVE AND LOAD BITMAP INDEXES TO/FROM FILES
// ============================================================================

/**
 * Save all bitmap indexes to files
 * @param bt_idx: Pointer to blood type index
 * @param res_idx: Pointer to resident index
 * @param ys_idx: Pointer to year study index
 * @param spec_idx: Pointer to speciality index
 * @param by_idx: Pointer to birth year index
 * @return: Cost (number of write operations)
 */
long saveBitmapIndexesToFiles(BloodTypeIndex *bt_idx, ResidentIndex *res_idx,
                               YearStudyIndex *ys_idx, SpecialityIndex *spec_idx,
                               BirthYearIndex *by_idx);

/**
 * Load all bitmap indexes from files
 * @param bt_idx: Pointer to blood type index
 * @param res_idx: Pointer to resident index
 * @param ys_idx: Pointer to year study index
 * @param spec_idx: Pointer to speciality index
 * @param by_idx: Pointer to birth year index
 * @return: Cost (number of read operations)
 */
long loadBitmapIndexesFromFiles(BloodTypeIndex *bt_idx, ResidentIndex *res_idx,
                                 YearStudyIndex *ys_idx, SpecialityIndex *spec_idx,
                                 BirthYearIndex *by_idx);


extern BloodTypeIndex g_blood_type_idx;
extern ResidentIndex g_resident_idx;
extern YearStudyIndex g_year_study_idx;
extern SpecialityIndex g_speciality_idx;
extern BirthYearIndex g_birth_year_idx;

/**** ******************************************  ****/
/**** The intermediate functions and declarations ****/
/**** ******************************************  ****/
extern const char *wilayas[59];
extern const char *study_years[6];
extern const char *fixed_speciality[4];
extern const char *cs_speciality[5];
extern const char *blood_types[9];
int rand_between(int n, int m);//randomizer
void create_name(student *A, int type);
int days_in_month(int m, int y);
void create_date(student *A);



/**** ******************************************  ****/
/**** Print and style functions                   ****/
/**** ******************************************  ****/
void LnOF_print_block(LnOF_std *F, long block_num);








#endif //FILE_STRUCTURES_H
