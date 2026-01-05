//
// Created by Musne on 12/29/2025.
//

#ifndef FILE_STRUCTURES_H
#define FILE_STRUCTURES_H

#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "stdbool.h"
#include "time.h"
#include "ctype.h"

extern long tails_LnOF[200];

/**** ****************************************** ****/
/**** For ID generation                          ****/
/**** ****************************************** ****/
#define ID_MIN 1000
#define ID_MAX 9000
#define ID_COUNT (ID_MAX - ID_MIN + 1)

static int id_pool[ID_COUNT];
static int id_pos = 0;
static int id_initialized = 0;

/* Initializes the unique random ID generator */
void init_id_generator(void);

/* Returns a unique random student ID
   Returns -1 if all IDs are exhausted */
int get_random_unique_id(void);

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
}LnOF_blk;

typedef struct hdr{
    long head;
    long tail;
    long nblk;
}LnOF_hdr;

typedef struct LnOF_ {
    FILE *f;
    LnOF_hdr h;
}LnOF_std;

/**** The functions of the abstract machine      ****/

void LnOF_open(LnOF_std **F, const char *fname, char mode);
void LnOF_close(LnOF_std *F);
void LnOF_readBlock(LnOF_std *F, long i, LnOF_blk *buf);
void LnOF_writeBlock(LnOF_std *F, long i, LnOF_blk *buf);
void setHeader(LnOF_std *F, char *hname, long val);
long getHeader(LnOF_std *F, char *hname);
long LnOF_allocBlock(LnOF_std *F);
void LnOF_freeBlock(LnOF_std *F, long i);

/**** ****************************************** ****/
/**** The primary index structures               ****/
/**** ****************************************** ****/

typedef struct idx__{
    int key;
    long block,offset;
}idx;

typedef struct idx_ {
    idx *tab;
    int sz;
}idx_table;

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
void idx_TOF_close( idx_TOF *F );
void idx_TOF_readBlock( idx_TOF *F, long i, idx_blk *buf );
void idx_TOF_writeBlock( idx_TOF *F, long i, idx_blk *buf );
void idx_TOF_setHeader( idx_TOF *F , char *hname , long val );
long idx_TOF_getHeader( idx_TOF *F , char * hname );

/**** ****************************************** ****/
/**** The bitmap structures and operations       ****/
/**** ****************************************** ****/

typedef struct {
    unsigned char *data;
    int num_students;
    int num_bytes;
} Bitmap;

// Blood Type Index (8 bitmaps)
typedef struct {
    Bitmap bitmaps[8];
} BloodTypeIndex;

// Resident Index (1 bitmap - OPTIMIZED)
// bit=1 means resident, bit=0 means not resident
typedef struct {
    Bitmap resident;  // Single bitmap instead of two
} ResidentIndex;

// Gender Index (1 bitmap - OPTIMIZED)
// bit=1 means male (gender=1), bit=0 means female (gender=2), need a fucking getGenderIndex funcion later fuck tss
// Use bitmapNOT() to get retards i mean females
typedef struct {
    Bitmap male;  // Single bitmap: 1=male, 0=female
} GenderIndex;

// Year Study Index (5 bitmaps)
typedef struct {
    Bitmap bitmaps[5];
} YearStudyIndex;

// Speciality Index (6 bitmaps)
typedef struct {
    Bitmap bitmaps[6];
} SpecialityIndex;

// Birth Year Index (6 bitmaps for years 2003-2008)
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

/**** ****************************************** ****/
/**** The bitmap sbasic ops       ****/
/**** ****************************************** ****/

Bitmap createBitmap(int num_students);
void setBit(Bitmap *bm, int position);
void clearBit(Bitmap *bm, int position);
int getBit(Bitmap *bm, int position);
Bitmap bitmapAND(Bitmap *bm1, Bitmap *bm2);
Bitmap bitmapOR(Bitmap *bm1, Bitmap *bm2);
Bitmap bitmapNOT(Bitmap *bm);
void freeBitmap(Bitmap *bm);
Bitmap bitmapClone(const Bitmap *bm1);
void growBitmap(Bitmap *bm);
void shrinkBitmap(Bitmap *bm);

/**** ****************************************** ****/
/**** The bitmap helpers       ****/
/**** ****************************************** ****/

int getBloodTypeIndex(const char *blood_type);
int getYearStudyIndex(const char *year_study);
int getSpecialityIndex(const char *speciality);
int getSpeciality_input(const char *speciality);
int getBirthYearIndex(int year);
int extractYearFromDate(const char *date);


/**** ****************************************** ****/
/**** bitmap inits and freeing                   ****/
/**** ****************************************** ****/

void init_bitmaps(BloodTypeIndex *bt_idx, ResidentIndex *res_idx,
                  GenderIndex *gen_idx, YearStudyIndex *ys_idx,
                  SpecialityIndex *spec_idx, BirthYearIndex *by_idx,
                  int num_students);

void free_bitmaps(BloodTypeIndex *bt_idx, ResidentIndex *res_idx,
                  GenderIndex *gen_idx, YearStudyIndex *ys_idx,
                  SpecialityIndex *spec_idx, BirthYearIndex *by_idx);


/**** ****************************************** ****/
/**** bitmap update and clear/set      ****/
/**** ****************************************** ****/

void update_bitmaps_student(BloodTypeIndex *bt_idx, ResidentIndex *res_idx,
                            GenderIndex *gen_idx, YearStudyIndex *ys_idx,
                            SpecialityIndex *spec_idx, BirthYearIndex *by_idx,
                            student *s, int position);

void clear_bitmaps_student(BloodTypeIndex *bt_idx, ResidentIndex *res_idx,
                           GenderIndex *gen_idx, YearStudyIndex *ys_idx,
                           SpecialityIndex *spec_idx, BirthYearIndex *by_idx,
                           student *s, int position);

void grow_bitmaps_student(void);
void insert_bitmaps_student(student *s);
void shrink_bitmaps_student(void);

/**** ****************************************** ****/
/**** save/load bitmaps       ****/
/**** ****************************************** ****/

long save_bitmaps_to_files(BloodTypeIndex *bt_idx, ResidentIndex *res_idx,
                           GenderIndex *gen_idx, YearStudyIndex *ys_idx,
                           SpecialityIndex *spec_idx, BirthYearIndex *by_idx);

long load_bitmaps_from_files(BloodTypeIndex *bt_idx, ResidentIndex *res_idx,
                             GenderIndex *gen_idx, YearStudyIndex *ys_idx,
                             SpecialityIndex *spec_idx, BirthYearIndex *by_idx);

/**** The bitmap global indexess       ****/
extern BloodTypeIndex g_blood_type_idx;
extern ResidentIndex g_resident_idx;
extern GenderIndex g_gender_idx;
extern YearStudyIndex g_year_study_idx;
extern SpecialityIndex g_speciality_idx;
extern BirthYearIndex g_birth_year_idx;

/**** ******************************************  ****/
/**** The intermediate functions and declarations ****/
/**** ******************************************  ****/

extern const char *wilayas[59];
extern const char *study_years[6];
extern const char *fixed_speciality[4];
extern const char *fixed_speciality_1[4];
extern const char *cs_speciality[5];
extern const char *cs_speciality_1[5];
extern const char *blood_types[9];
extern const char *blood_types_1[9];

int rand_between(int n, int m);
void create_name(student *A, int type);
int days_in_month(int m, int y);
void create_date(student *A);

/**** ******************************************  ****/
/**** Print and style functions                   ****/
/**** ******************************************  ****/

void LnOF_print_block(LnOF_std *F, long block_num);
void display_student(student s, long block_num, long pos);
void print_student_table_header(void); 
void str_to_lower(char *s);
int is_valid_date_yyyy_mm_dd(const char *d);
void printBitmap(const Bitmap *bm,const char *name);

/**** ****************************************** ****/
/**** The LOF (sorted) file structures        ****/
/**** ****************************************** ****/

typedef struct lof_blk_ {
    student tab[MAXTAB];
    long nb;      // number of records in this block
} lof_blk;

typedef struct lof_hdr_ {
    long nblk;    // number of blocks in file
} lof_hdr;

typedef struct Lof_ {
    FILE *f;
    lof_hdr h;
} Lof_std;

/****   LOF abstract machine   ****/
void Lof_open(Lof_std **F, const char *fname, char mode);
void Lof_close(Lof_std *F);
void Lof_readBlock(Lof_std *F, long i, lof_blk *buf);
void Lof_writeBlock(Lof_std *F, long i, lof_blk *buf);
long Lof_allocBlock(Lof_std *F);
void Lof_print_block(Lof_std *F, long block_num);

#endif //FILE_STRUCTURES_H