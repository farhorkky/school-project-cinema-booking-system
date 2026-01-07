#ifndef hashtable_h
#define hashtable_h
#include"types.h"
// Creats the table 
hash *creat_hash_table();
// Transforms string into a code
unsigned int hashcode(const char*str);
// creat newpassword for admins
En *newpassword(const char password[]);
// frees when an admin is deleted
void freethepasswords(hash **H, int idx);
// frees all nodes in the table
void freehashtable(hash *H);
#endif