#ifndef MENU_H
#define MENU_H

#include "file_structures.h"
#include "part2.h"
#include "part3.h"
#include "part4.h"
#include "part5.h"
#include <windows.h>
#include <conio.h>

#define KEY_UP 72
#define KEY_DOWN 80
#define KEY_ENTER 13
#define KEY_ESC 27

void clearScreen(void);
void green(void);
void white(void);
void red(void);
void cyan(void);
void yellow(void);
void gray(void);
void purple(void);
void blue(void);
void dark_gray(void);

int getMenuChoice(void);
void welcome(void);

void displayMainMenu(int highlight);
void displayPart2Menu(int highlight);
void displayPart3Menu(int highlight);
void displayPart4Menu(int highlight);
void displayPart5Menu(int highlight);
void displayUtilityMenu(int highlight);

void handlePart2(LnOF_std **F, idx_table *T1);
void handlePart3(LnOF_std **F, idx_table *T1);
void handlePart4(LnOF_std *F);
void handlePart5(LnOF_std *F);
void handleUtility(LnOF_std *F);

#endif