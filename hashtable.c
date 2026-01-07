#include "hashtable.h"
#include<stdio.h>
#include<stdlib.h>
hash *creat_hash_table(){
hash*h=malloc(sizeof(*h));
h->hash=calloc(MAX_ADMIN, sizeof(En*));
h->size=MAX_ADMIN;
for(int i=0;i<h->size;i++)
h->hash[i]=NULL;
return h;
}
unsigned int hashcode(const char*str){
    unsigned int hash=82176586u;
    int c;
    while((c=*str++)){
        hash=((hash<<6)+hash)+c;
    }
    return hash;
}
En *newpassword(const char password[]){
En *pass=malloc(sizeof(En));
if(!pass)
exit(EXIT_FAILURE);
pass->Ent=hashcode(password);
pass->next=NULL;
return pass;
}
void freethepasswords(hash **H, int idx){
En *V=(*H)->hash[idx];
if(!V||!(*H))return;
while(V){
    En *v=V->next;
    free(V);
    V=v;
}
(*H)->hash[idx]=NULL;
}
void freehashtable(hash *H){
    for(int i=0;i<H->size;i++){
        freethepasswords(&H, i);
    }
    free(H);
}