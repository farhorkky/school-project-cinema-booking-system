#ifndef ADMIN_H
#define ADMIN_H

#include "types.h"
// Show admin menu
void menu(void);
// Customer operations menu
void customermenu(node *temp, int idn, int idx);
// Main control menu
void mainmenu(stack* s);
// Validate admin username
bool validUserName(admin* admin, stack* s);
// Validate admin password
bool validPassword(char password[]);
// Create a new admin
void creatadmin(admin* admin, stack* s, hash *H);
void addbackup(hash **H, int idx);
// Find admin by username
int find_admin_index(admin* admins, stack* s, const char* username);
// Print admin accounts
void printadmins(admin* admin, stack* s);
// Confirm credentials
int conformation(admin* admin, stack* s, hash *H);
// Admin UI menu
void adminmenu(void);
// Remove an admin account
void deleteAdmin(admin* admin, stack* s, hash *H);
#endif
