#ifndef RATE_H
#define RATE_H
#include "types.h"
#include "io.h"
extern char fback[5][5][100];
// Creats the node that contains the main heads for rating
Mhead* Creat_heads();
/* Print totals with representative feedback */
void display_ratings(Mhead* RT);
void movierate(Mhead *RT, node *temp);
/* Find the ratings list head for the time slot in `temp` */
ratings* search_by_time(node *temp, Mhead* RT);

/* Within a time-block ratings list, find the first node for a movie */
ratings *search_by_movie_num(ratings *te, node* temp);

/* Recompute totals for a movie head */
total *update_total_counts(ratings *start);

/* Interactive add rating (prompts stdin) */
ratings* add_rating(node* temp, Mhead* RT);

/* Non-interactive create helper (used by tests) */
ratings* create_rating_node_with_values(node* temp,total* t, int rate, int feed);

/* Find a rating node by ticket */
ratings* find_rating_for_node(node *temp, Mhead* RT);

/* Interactive change rating (prompts stdin) */
ratings* change_rating_for_node(node* temp, Mhead* RT);

/* Free all ratings and totals */
void free_all_ratings(Mhead* RT);
#endif