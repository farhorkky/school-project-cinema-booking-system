/* Admin utilities (readers, validation, file IO) */
#include "admin.h"
#include "io.h"
#include"hashtable.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include<time.h>
#include<windows.h>


static void trim_newline(char *s) {
    size_t n = strlen(s);
    if (n > 0 && s[n - 1] == '\n')
    s[n - 1] = '\0';
}

int find_admin_index(admin* admins, stack* s, const char* username) {
    if (s->front == -1) return -1;
    for (int i = s->front; i <= s->top; ++i) {
    if (strcmp(admins[i].username, username) == 0)
    return i;
}
return -1;
}

static bool read_username_for_top(admin* admins, stack* s) {
    do{
    printf("Enter your username: ");
    char buf[MAX_USER_NAME + 1];
    if (!fgets(buf, sizeof(buf), stdin)) return false;
    trim_newline(buf);
    if (strcmp(buf, "0") == 0) { s->top--; return false; }
    strncpy(admins[s->top].username, buf, sizeof(admins[s->top].username)-1);
    admins[s->top].username[sizeof(admins[s->top].username)-1] = '\0';
    }while(validation&&!validUserName(admins, s)); return true;
}

static bool read_password_for_top(stack* s, hash **H) {
    char password[MAX_PASSWORD];
    do{
    printf("Create your password: ");
    char buf[sizeof(password)];
    if (!fgets(buf, sizeof(buf), stdin)) return false;
    trim_newline(buf);
    if (strcmp(buf, "0") == 0) { s->top--; return false; }
    strncpy(password, buf, sizeof(password)-1);
    password[sizeof(password)-1] = '\0';
    }while (validation&&!validPassword(password));
    (*H)->hash[s->top]=newpassword(password);
    return true;
}

// Print movie schedule
void menu() {
    printf("    --------------------------------------------------------------------\n");
    printf("    |                        A. 7:00 AM                                |\n");
    printf("    |     -- adult movies --          -- under 18 movies --            |\n");
    printf("     | 1. F1: The Movie        | 1. The Lion King                     |\n");
    printf("     | 2. Superman             | 2. Paddington                        |\n");
    printf("     | 3. Caught Stealing      | 3. Moana                             |\n");
    printf("     | 4. Train Dreams         |                                      |\n");
    printf("     | 5. Ballerina            |                                      |\n");
    printf("    --------------------------------------------------------------------\n");
    printf("    |                        B. 3:00 PM                                |\n");
    printf("    |     -- adult movies --          -- under 18 movies --            |\n");
    printf("     | 1. Inception            | 1. The Mitchells vs. The Machines    |\n");
    printf("     | 2. The Dark Knight      | 2. How to Train Your Dragon          |\n");
    printf("     | 3. Interstellar         | 3. My Neighbor Totoro                |\n");
    printf("     | 4. Parasite             |                                      |\n");
    printf("     | 5. The Godfather        |                                      |\n");
    printf("    --------------------------------------------------------------------\n");
    printf("    |                        C. 7:00 PM                                |\n");
    printf("    |     -- adult movies --          -- under 18 movies --            |\n");
    printf("     | 1. Spirited Away        | 1. The Lego Movie                    |\n");
    printf("     | 2. La La Land           | 2. Zootopia                          |\n");
    printf("     | 3. The Matrix           | 3. Spider-Man: Into the Spider-Verse |\n");
    printf("     | 4. Coco                 |                                      |\n");
    printf("     | 5. Titanic              |                                      |\n");
    printf("     ------------------------------------------------------------------\n");
} 

// Print customer services menu
void customermenu(node *temp, int idn, int idx) {
    printf("\n---Customer Services for %s---\n", temp->id);
    printf("1. Your info.\n");
    printf("2. Add Food Order.\n");
    if(!temp->rated)
    printf("3. Rate the movie.\n");
    else
    printf("3. Update your rating.\n");
    printf("4. "ORANGE"%s"normal" info.\n", movies[idn][idx]);
    printf("5. Add Comment.\n");
    if( temp->root != NULL)
    printf("6. Delete Comment.\n");
    printf("0. Return to Main Menu.\n");
} 

// Print main menu options
void mainmenu(stack* s) {
    printf("1.display the movie menu\n2.Display Customers\n3.Add new customer\n4.Delete\n5.Customer services\n");
    if (s->front != -1)
    printf("6.admin services\n");
    else
    printf(YELLOW"6.create an admin\n"normal);
    printf(GREY"0.exit\n"normal);
}

// Check admin username validity
bool validUserName(admin* admin, stack* s) {
    if (strlen(admin[s->top].username) < 5 || strlen(admin[s->top].username) > MAX_USER_NAME) {
    printf(YELLOW"username should be between 5-%d characters\n"normal, MAX_USER_NAME);
    printf("please try again, ");
    return false;
    }
    for (int i = s->front; i < s->top; i++) {
    if (strcmp(admin[i].username, admin[s->top].username) == 0) {
        printf(YELLOW"this username has been used\n"normal);
        printf("please try again, ");
        return false;
    }
    }
    return true;
}

// Check admin password format
bool validPassword(char password[]) {
    if (strlen(password) < 7 || strlen(password) > MAX_PASSWORD) {
    printf(YELLOW"password should be between 7-%d characters\n"normal, MAX_PASSWORD);
    printf("please try again, ");
    return false;
    }
    return true;
}

// Create a new admin account
void creatadmin(admin* admin, stack* s, hash *H) {
    if (s->top == MAX_ADMIN - 1) {
    printf(RED "the list is full\n" normal);
    return;
    }
    s->top++; 
    printf("Enter 0 to cancel.\n");
    if (!read_username_for_top(admin, s)) return;
    printf("Checking"); animations(); ani_helper("Checking...");
    if (!read_password_for_top(s, &H)) return;
    admin[s->top].tries=admin[s->top].wait=0;
    clear();
    printf(GREEN"--WELCOME %s--\n"normal, admin[s->top].username);
    if (s->front == -1) s->front = 0;
} 

// Confirm admin credentials
int conformation(admin* admins, stack* s, hash *H) {
    if (s->front == -1) {
        clear();
    printf(RED "No admins available. Create one first.\n"normal);
    return -1;
    }
    char uname[MAX_USER_NAME + 1];
    char pwd[MAX_PASSWORD + 1];
    printf("Enter your username (or 0 to cancel): ");
    if (!fgets(uname, sizeof(uname), stdin)) return -1;
    uname[strcspn(uname, "\n")] = '\0';
    if (strcmp(uname, "0") == 0) return -1;
    int idx = find_admin_index(admins, s, uname);
    printf("Checking"); animations(); ani_helper("Checking...");
    if (idx == -1) {
        clear();
    printf(RED "User not found.\n"normal);
    return -1;
    }
    struct tm* tim=NULL;
    time_t nowt = 0;
    time(&nowt);
    tim = localtime(&nowt);
    size_t sec=tim->tm_sec,min=tim->tm_min,hour=tim->tm_hour,day=tim->tm_mday, month=tim->tm_mon+1,year=tim->tm_year+1900,add=month==2?28:month%2==0?31:30;
    size_t totalmin = (sec + (min * 60) + (hour * 3600) + (day * 24 * 3600) + (month * add * 24 * 3600) + (year * 12 * add * 24 * 3600))/60;
    if(admins[idx].wait>totalmin){
        clear();
        printf(YELLOW"Wait for %0lld mins\n"normal, admins[idx].wait-totalmin);
        return -1;
    }
    else if(admins[idx].wait) admins[idx].tries--;
    if(admins[idx].tries>2)
    printf("you only have %d more attemps, ", 6-admins[idx].tries);
    printf("Enter your password: ");
    if (!fgets(pwd, sizeof(pwd), stdin)) return -1;
    pwd[strcspn(pwd, "\n")] = '\0';
    unsigned int h=hashcode(pwd);
    En *ted=H->hash[idx];
    while(ted){
    if (h==ted->Ent) {
        clear();
    printf(GREEN"--WELCOME BACK %s--\n"normal, admins[idx].username);
    admins[idx].wait=admins[idx].tries=0;
    return idx;
    }
    ted=ted->next;
}
    clear();
    admins[idx].tries++;
    printf(RED "Invalid password.\n"normal);
        if(admins[idx].tries>5){
            admins[idx].wait=totalmin+5;
        printf("too many failed wait 5 mins\n");
    }
    return -1;
} 
void addbackup(hash **H, int idx){
        char password[MAX_PASSWORD];
    do{
    printf("Create your new password: ");
    char buf[sizeof(password)];
    if (!fgets(buf, sizeof(buf), stdin)) return;
    trim_newline(buf);
    if (strcmp(buf, "0") == 0) return;
    strncpy(password, buf, sizeof(password)-1);
    password[sizeof(password)-1] = '\0';
    }while (validation&&!validPassword(password));
    En*np=newpassword(password);
    En*nd=(*H)->hash[idx];
    while(nd){
        if(nd->Ent==np->Ent){
            free(np);
            clear();
            printf(YELLOW"This password is already used\n"normal);
            return;
        }
        nd=nd->next;
    }
    np->next=(*H)->hash[idx];
    (*H)->hash[idx]=np;
    printf(GREEN"New password saved\n"normal);
}
// Print admin services menu
void adminmenu(void) {
    printf("1. View Admins\n");
    printf("2. Create Admin\n");
    printf("3. Delete Admin\n");
    printf("4. Add backup password\n");
    printf("5. View Login/Logout/Ban Records\n");
    printf("6. View Comments and Food Orders Records\n");
    printf("7. Ban an Email/ID\n");
    printf("8. Add Bad Words to the System\n");
    printf("9. View Ratings Statistics\n");
    printf("0. Return to Main Menu\n");
} 

// Print list of admin accounts
void printadmins(admin* admins, stack* s) {
    if (s->front == -1) {
    printf(RED "No admins available.\n"normal);
    return;
    }
    printf("Admins list:\n");
    for (int i = s->front; i <= s->top; ++i) {
    printf("%d. %s\n", i - s->front + 1, admins[i].username);
    }
} 

// Remove an admin account by username
void deleteAdmin(admin* admins, stack* s, hash* H) {
    if (s->front == -1) {
    printf(RED "No admin to delete.\n"normal);
    return;
    }
    freethepasswords(&H,s->top);
    admins[s->top].tries=admins[s->top].wait=0;
    s->top--;
    if(s->front>s->top){s->front=s->top=-1;printf(YELLOW"NO Admin member left\n"normal);}
    printf(GREEN"%s has been deleted\n"normal, admins[s->top+1].username);
}
