#ifndef IO_H
#define IO_H

#include "types.h"
#include"rate.h"
#ifdef _WIN32
#include <windows.h>
#include <direct.h>
#define MKDIR(dir) _mkdir(dir)
#else
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#define MKDIR(dir) mkdir(dir, 0755)
#endif

// Clear console output
void clear();
// Sleep for given milliseconds
void crossSleep(int ms);
// Animation helpers
void ani_helper(char ty[]);
void animations();
// Return current time struct
struct tm* currenttime(struct tm* t);
// Admin login persistence
void adminfile_LOgins(void);
// Save admin comments and food data
void adminfile_comentsandfoods(void);
// Save node (customer) to file
void file(node* temp);
// Append comment to file
void cffile(node* temp, char usrcoment[], Mhead* RT);
void totals(int total);
void ratingfile(Mhead* RT);
// Movies schedule list
extern char movies[3][8][40];

#endif