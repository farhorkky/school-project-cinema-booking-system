/* I/O and helper utilities (clearing screen, file/folder checks) */
#include "io.h"
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#define Animation_speed 70
void clear(){
  #ifdef _WIN32
    system("cls");
  #else
    system("clear");
  #endif
}
static bool file_exists(const char *path) {
#ifdef _WIN32
    DWORD attrs = GetFileAttributesA(path);
    return (attrs != INVALID_FILE_ATTRIBUTES && !(attrs & FILE_ATTRIBUTE_DIRECTORY));
#else
    struct stat st;
    if (stat(path, &st) != 0) {
        return false;
    }
    return S_ISREG(st.st_mode);
#endif
}

static bool folder_exists(const char *path) {
#ifdef _WIN32
    DWORD attrs = GetFileAttributesA(path);
    if (attrs == INVALID_FILE_ATTRIBUTES) {
        return false;
    }
    return (attrs & FILE_ATTRIBUTE_DIRECTORY) != 0;
#else
    struct stat st;
    if (stat(path, &st) != 0) {
        return false;
    }
    return S_ISDIR(st.st_mode);
#endif
}

char movies[3][8][40] = {
  {"F1: The Movie", "Superman", "Caught Stealing", "Train Dreams", "Ballerina", "The Lion King", "Paddington", "Moana"},
  {"Inception", "The Dark Knight", "Interstellar", "Parasite", "The Godfather", "The Mitchells vs. The Machines", "How to Train Your Dragon", "My Neighbor Totoro"},
  {"Spirited Away", "La La Land", "The Matrix", "Coco", "Titanic", "The Lego Movie", "Zootopia", "Spider-Man: Into the Spider-Verse"}};
// Sleep for milliseconds
void crossSleep(int ms) {
#ifdef _WIN32
  Sleep(ms);
#else
  usleep(ms * 1000);
#endif
}
void ani_helper(char ty[]){
for(int j=0;j<(int)strlen(ty);j++){
  crossSleep(0.5);
    printf("\b \b");
  }
}
void animations() {
  int ms=Animation_speed;
  static int func_count = 0;
  func_count++;
  for (int i = 0; i < 3; i++) {
    crossSleep(ms);
    printf(".");
  }
  if(func_count>=3)
  return;
  ani_helper("...");
  if(func_count<3)
  animations();
  func_count=0;
}

struct tm* currenttime(struct tm* t) {
  time_t nowt = 0;
  time(&nowt);
  t = localtime(&nowt);
  return t;
}

void adminfile_LOgins() {
  if(folder_exists("data")){
  if(folder_exists("data/customers")){
    if(file_exists("data/customers/Login&out&bans.txt")){
  FILE* fp = fopen("data/customers/Login&out&bans.txt", "r");
  if (!fp) {
    printf(YELLOW"Could not open log file. Trying again\n"normal);
    animations();
    printf("\n");
    fp = fopen("data/customers/Login&out&bans.txt", "r");
    if (!fp) {
      perror("Error opening file");
      exit(EXIT_FAILURE);
    }
  } else {
    char ch;
    while ((ch = fgetc(fp)) != EOF) {
      putchar(ch);
    }
  }
  fclose(fp);
  return;
}
}
}
    printf(YELLOW"No login/logout/bans records found.\n"normal);
}

void adminfile_comentsandfoods() {
  if(folder_exists("data")){
    if(folder_exists("data/customers")){
    if(file_exists("data//customers/Customer_Activities.txt")){
  FILE* fp = fopen("data/customers/Customer_Activities.txt", "r");
  if (!fp) {
    printf(YELLOW"Could not open log file. Trying again\n"normal);
    animations();
    printf("\n");
    fp = fopen("data/customers/Customer_Activities.txt", "r");
    if (!fp) {
      perror("Error opening file");
      exit(EXIT_FAILURE);
    }
  } else {
    char ch;
    while ((ch = fgetc(fp)) != EOF) {
      putchar(ch);
    }
  }
  fclose(fp);
  return;
}
    }
  }
  printf(YELLOW"No comments/food records found.\n"normal);
}

void file(node* temp) {
  if(!folder_exists("data"))
  MKDIR("data");
  if(!folder_exists("data/customers"))
  MKDIR("data/customers");
  FILE* fp = fopen("data/customers/Login&out&bans.txt", "a");
  if (!fp) {
    printf(YELLOW"Could not open log file. Trying again\n"normal);
    animations();
    printf("\n");
    fp = fopen("data/customers/Login&out&bans.txt", "a");
    if (!fp) {
      perror("Error opening file");
      exit(EXIT_FAILURE);
    }
  } else {
    struct tm* t = NULL;
    t = currenttime(t);
    int timeIndex = ((temp->movie_info->time_slot == 'A') ? 0 : (temp->movie_info->time_slot == 'B') ? 1: 2);
    int movieIndex = temp->movie_info->movie_number - 1;
    fprintf(fp, "%-10s    %d/%d/%d(%02d:%02d:%02d)\n", (temp->statue == 1) ? "adding..." :(temp->statue==-1) ? "deleting..." : "banning...", t->tm_mon + 1, t->tm_mday, t->tm_year + 1900, t->tm_hour, t->tm_min, t->tm_sec);
    fprintf(fp, "%-9s: %s\n","ID", temp->id);
    fprintf(fp, "%-9s: %s\n","Movie", movies[timeIndex][movieIndex]);
    fprintf(fp, "%-9s: %d\n","Age", temp->age);
    fprintf(fp, "%-9s: %s\n","Email", temp->mail);
    fprintf(fp, "%-9s: %d %s\n","Room", temp->movie_info->room, temp->movie_info->time_str);
    int seatNum = 1;
    temp->current_seat = temp->seatq.head;
    while (temp->current_seat) {
      fprintf(fp, "  Seat#%-2d: %s %s\n", seatNum++, temp->current_seat->seat_id, temp->current_seat->status);
      temp->current_seat = temp->current_seat->next;
    }
    fprintf(fp, "---------------------------\n");
  }
  fclose(fp);
}
void totals(int total){
  if(!folder_exists("data"))
  MKDIR("data");
  if(!folder_exists("data/Ratings&total"))
  MKDIR("data/Ratings&total");
  FILE* fp = fopen("data/Ratings&total/total.txt", "a");
  if (!fp) {
    printf(YELLOW"Could not open log file. Trying again" normal);
    animations();
    printf("\n");
    fp = fopen("data/Ratings&total/total.txt", "a");
    if (!fp) {
      perror("Error opening file");
      exit(EXIT_FAILURE);
    }
  } else {
    struct tm* t = NULL;
    t = currenttime(t);
    fprintf(fp, "%d/%d/%d ->  %d $\n",t->tm_mon + 1, t->tm_mday, t->tm_year + 1900, total);
    }
  fclose(fp);
}
void ratingfile(Mhead* RT){
  if(!folder_exists("data"))
  MKDIR("data");
  if(!folder_exists("data/Ratings&total"))
  MKDIR("data/Ratings&total");
  FILE* fp = fopen("data/Ratings&total/ratingfile.txt", "a");
  if (fp == NULL) {
    printf("Could not open log file. Trying again" );
    animations();
    printf("\n");
    fp = fopen("data/Ratings&total/ratingfile.txt", "a");
    if (fp) {
      perror("Error opening file");
      exit(EXIT_FAILURE);
    }
  } else {
    struct tm* ti = NULL;
    ti = currenttime(ti);
    fprintf(fp, "%d/%d/%d\n",ti->tm_mon + 1, ti->tm_mday, ti->tm_year + 1900);
        if(!RT->total_head){
        fprintf(fp, "No ratings to display.\n");
        return;
    }
    total *t= RT->total_head;
    float overall=0;
    int counting=0;
    while(t){
        counting++;
        int score = t->score_avg;
        overall+=score;
        fprintf(fp, "| %s |\n", t->movie);
        fprintf(fp, "%d reviews\n", t->count);
        fprintf(fp, "Average rate: %d\n", score);
        int sidx = t->feed_scrarg - 1;
        int fidx = t->feed_avg - 1;
        if (sidx >= 0 && sidx < 5 && fidx >= 0 && fidx < 5)
            fprintf(fp, "Representative feedback: %s\n", fback[sidx][fidx]);
        else
            fprintf(fp, "Representative feedback: N/A\n");
        t = t->next;
    }
    overall/=counting;
    fprintf(fp, "----------------\n");
    fprintf(fp, "  OverAll: %.2f\n", overall);
    }
  fclose(fp);
}
void cffile(node* temp, char usrcoment[], Mhead* RT) {
  if(!folder_exists("data"))
  MKDIR("data");
  if(!folder_exists("data/customers"))
  MKDIR("data/customers");
  FILE* fp = fopen("data/customers/Customer_Activities.txt", "a");
  if (!fp) {
    printf(YELLOW"Could not open log file. Trying again" normal);
    animations();
    printf("\n");
    fp = fopen("data/customers/Customer_Activities.txt", "a");
    if (!fp) {
      perror("Error opening file");
      exit(EXIT_FAILURE);
    }
  } else {
    struct tm* t = NULL;
    t = currenttime(t);
    if (temp->statue == 2) {
      fprintf(fp, "%s    %d/%d/%d(%02d:%02d:%02d)\n commented: %s\n", temp->id, t->tm_mon + 1, t->tm_mday, t->tm_year + 1900, t->tm_hour, t->tm_min, t->tm_sec, usrcoment);
    } else if (temp->statue == -2)
      fprintf(fp, "%s    %d/%d/%d(%02d:%02d:%02d)\n bought: %s $%d\n", temp->id, t->tm_mon + 1, t->tm_mday, t->tm_year + 1900, t->tm_hour, t->tm_min, t->tm_sec, temp->food_list->reats->food, temp->food_list->reats->itsprice);
  else if(temp->statue==-3 ||temp->statue==3)
  {
    ratings* r = find_rating_for_node(temp, RT);
    if (r) fprintf(fp, "%s    %d/%d/%d(%02d:%02d:%02d) |%s|\n %s: %d '%s'\n", temp->id, t->tm_mon + 1, t->tm_mday, t->tm_year + 1900, t->tm_hour, t->tm_min, t->tm_sec,r->t->movie, temp->statue==3?"Updated his rating to":"rated", r->score,fback[r->score-1][r->feedback_count-1] );
  }
    }
  fclose(fp);
}
