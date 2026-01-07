#include "rate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

/* Simple rating module
 * - Add/display/update movie ratings
 * - Keeps a totals list for summary display
 * Comments kept short and easy to follow.
 */
char fback[5][5][100]={
    {"I didn't like the movie", "The seats were uncomfortable", "The staff was rude", "The food quality was poor", "The sound system was bad"},
    {"I had some issues", "The movie started late", "The screen was dirty", "The ticketing process was slow", "The restroom was unclean"},
    {"It was average", "The movie was okay", "The seating arrangement was fine", "The staff was decent", "The food was acceptable"},
    {"It could be better", "The movie was good but not great", "The seats were comfortable", "The staff was friendly", "The food was tasty"},
    {"I really liked the services - Excellent", "The movie exceeded my expectations", "The seating was perfect", "The staff went above and beyond", "The food was delicious"}
};
Mhead* Creat_heads(){
Mhead *RT=malloc(sizeof(*RT));
RT->ratings_head = NULL;
RT->total_head = NULL;
return RT;
}
/* Create and initialize a `total` for the given movie node */
static total* create_total(node *temp){
    total* t = malloc(sizeof(*t));
    if(!t) exit(EXIT_FAILURE);
    char M = temp->movie_info->time_slot;
    int idx_movie = temp->movie_info->movie_number - 1;
    int idx_time = (M == 'A') ? 0 : (M == 'B') ? 1 : 2;
    strncpy(t->movie, movies[idx_time][idx_movie], sizeof(t->movie)-1);
    t->movie[sizeof(t->movie)-1] = '\0';
    t->count = 0;
    t->feed_avg = 0;
    t->score_avg = 0;
    t->next = NULL;
    return t;
}

/* Print totals and a representative feedback for each movie */
void display_ratings(Mhead* RT){
    if(!RT||!RT->total_head){
        printf(YELLOW"No ratings to display.\n"normal);
        return;
    }
    total *t = RT->total_head;
    float overall=0;
    int counting=0;
    while(t){
        counting++;
        int score = t->score_avg;
        overall+=score;
        const char *color = (score > 3) ? GREEN : (score == 3) ? YELLOW : RED;
        printf("| %s |\n", t->movie);
        printf("%d reviews\n", t->count);
        printf("Average rate: %s%d%s\n", color, score, normal);
        int sidx = t->feed_scrarg - 1;
        int fidx = t->feed_avg - 1;
        if (sidx >= 0 && sidx < 5 && fidx >= 0 && fidx < 5)
            printf("Representative feedback: %s\n", fback[sidx][fidx]);
        else
            printf("Representative feedback: N/A\n");
        t = t->next;
    }
    overall/=counting;
    printf("----------------\n");
    printf("OverAll: "BLUE"%.2f\n"normal, overall);
}

/* Find the ratings list head for the time slot in `temp` */
ratings* search_by_time(node *temp, Mhead* RT){
    ratings *r = RT->ratings_head;
    while(r){
        if(r->movie_time == temp->movie_info->time_slot) return r;
        r = r->r;
    }
    return NULL;
}

/* Within a time-block ratings list, find the first node for movie number */
ratings *search_by_movie_num(ratings *r, node* temp){
    while(r){
        if(r->movie_num == temp->movie_info->movie_number) return r;
        r = r->l;
    }
    return NULL;
}
/* Interactive: prompt stdin for rate and feedback and return a new ratings node */
static ratings *create_rating_node(node *temp, total *t){
    int rate = 1;
    do{
        if(!rate) return NULL;
        else if(rate > 5 || rate < 1) printf(YELLOW"Invalid input\n"normal);
        printf("Enter your rate(1-5)(0 to cancel): ");
        if(scanf("%d", &rate) != 1) return NULL;
    } while(rate > 5 || rate < 1);
    for (int i = 0; i < 5; i++) printf("%d.%s\n", i+1, fback[rate-1][i]);
    int feed = 1;
    do{
        if(!feed) return NULL;
        else if(feed > 5 || feed < 1) printf(YELLOW"Invalid input\n"normal);
        printf("Enter your feedback(1-5): ");
        if(scanf("%d", &feed) != 1) return NULL;
    } while(feed > 5 || feed < 1);
    ratings* R = create_rating_node_with_values(temp, t, rate, feed);
    return R;
}
static ratings* find_movie_fornode(Mhead* RT, node *temp){
ratings *r=search_by_time(temp, RT);
r=search_by_movie_num(r, temp);
return r;
}
void movierate(Mhead *RT, node *temp){
if(!RT||!RT->ratings_head||!RT->total_head){printf("No one have rated yet\n");return;}
ratings *r=find_movie_fornode(RT, temp);
if(r==NULL){{printf("No one have rated yet\n");return;}}
const char *color = (r->t->score_avg > 3) ? GREEN : (r->t->score_avg == 3) ? YELLOW : RED;
printf("Average rate: %s%d\n"normal,color, r->t->score_avg);
}
ratings* create_rating_node_with_values(node *temp, total *t, int rate, int feed){
    if(rate < 1 || rate > 5 || feed < 1 || feed > 5) return NULL;
    ratings* R = malloc(sizeof(*R));
    if(!R) exit(EXIT_FAILURE);
    R->score = rate;
    R->feedback_count = feed;
    R->Id = temp->ticket_code;
    R->movie_num = temp->movie_info->movie_number;
    R->movie_time = temp->movie_info->time_slot;
    R->l = NULL;
    R->r = NULL;
    R->z = NULL; 
    R->t = t;
    return R;
}
static ratings* get_last_user(ratings* start){
    if(!start) return start;
    ratings* ptr = start;
    while(ptr->z) ptr = ptr->z;
    return ptr;
}
static ratings* get_last_movie(ratings* start){
    if(!start) return start;
    ratings* ptr = start;
    while(ptr->l) ptr = ptr->l;
    return ptr;
}
static ratings* get_last_time(ratings* start){
    if(!start) return start;
    ratings* ptr = start;
    while(ptr->r) ptr = ptr->r;
    return ptr;
}
static void split_total_list(total* source, total** frontRef, total** backRef){
    total* slow = source;
    total* fast = source->next;
    while(fast){
        fast = fast->next;
        if(fast){ slow = slow->next; fast = fast->next; }
    }
    *frontRef = source;
    *backRef = slow->next;
    slow->next = NULL;
}
static total* merge_total_lists(total *a, total *b){
    total *result = NULL;
    if(!a) return b;
    else if(!b) return a;
    if(a->count>b->count||((a->count==b->count)&&(a->score_avg >= b->score_avg))){ 
    result = a; result->next = merge_total_lists(a->next, b); }
    else { result = b; result->next = merge_total_lists(a, b->next); }
    return result;
}
static void sort_total_list(total **headRef){
    total* head = *headRef;
    if(!head || !head->next) return;
    total *a = NULL, *b = NULL;
    split_total_list(head, &a, &b);
    sort_total_list(&a);
    sort_total_list(&b);
    *headRef = merge_total_lists(a, b);
}
static void add_total_to_list(total* t, Mhead* RT){
    if(!t) return;
    if(!RT||!RT->total_head){ RT->total_head = t; t->next = NULL; }
    else { total *ptr = RT->total_head; while(ptr->next) ptr = ptr->next; ptr->next = t; t->next = NULL; }
}
ratings* add_rating(node *temp, Mhead* RT){
    if(!RT)return NULL;
    ratings *start = RT->ratings_head;
    ratings *ptr = NULL;
    total *t = NULL;
    if(start){
        ptr = start = search_by_time(temp, RT);
        if(start){
            // Find movie head for this movie/time
            ratings *movie_head = search_by_movie_num(start, temp);
            if(movie_head){
                ptr = get_last_user(movie_head);
                t = ptr->t;
                ratings *newnode = ptr->z = create_rating_node(temp, t);
                start = newnode;
                if(newnode) {
                    // Update total counts using the movie head
                    newnode->t = update_total_counts(movie_head);
                }
            } else {
                ptr = get_last_movie(ptr);
                t = create_total(temp);
                start = ptr->l = create_rating_node(temp, t);
                if(start){ add_total_to_list(t, RT); 
                start->t = update_total_counts(start);}else free(t);
            }
        } else {
            ptr = get_last_time(RT->ratings_head);
            t = create_total(temp);
            start = ptr->r = create_rating_node(temp, t);
            if(start){ add_total_to_list(t, RT); 
            start->t = update_total_counts(start);
            }else free(t);
        }
    } else {
        t = create_total(temp);
        start = RT->ratings_head = create_rating_node(temp, t);
        if(start){ RT->total_head = t;
        start->t = update_total_counts(start);}else free(t);
    }
    if(start)
        sort_total_list(&RT->total_head);
    return start;
}

/* Recompute totals for the given movie head: count, rounded average score, and representative feedback */
total *update_total_counts(ratings *start){
    if(!start) return NULL;
    total *t = start->t;
    int scsum = 0, fsum[5][5][3]={0}, cnt = 0;
    ratings *r = start;
    while(r){ scsum += r->score;
        fsum[r->score-1][r->feedback_count-1][0]++;
        fsum[r->score-1][r->feedback_count-1][1]=r->score;//y-cordination
        fsum[r->score-1][r->feedback_count-1][2]=r->feedback_count;//x-cordination
        cnt++; r = r->z; }
        int tp[3];
        // For each score, sort its feedback counts in descending order
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 4; j++) {
                for (int z = 0; z < 4 - j; z++) {
                    if (fsum[i][z][0] < fsum[i][z+1][0]) {
                        for (int d = 0; d < 3; d++) {
                            tp[d] = fsum[i][z][d];
                            fsum[i][z][d] = fsum[i][z+1][d];
                            fsum[i][z+1][d] = tp[d];}}}}}
        // Sort score groups by top feedback count; tie-break by higher score
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4 - i; j++) {
                if (fsum[j][0][0] < fsum[j+1][0][0] ||
                    (fsum[j][0][0] == fsum[j+1][0][0] && fsum[j][0][1] < fsum[j+1][0][1])) {
                    for (int d = 0; d < 3; d++) {
                        tp[d] = fsum[j][0][d];
                        fsum[j][0][d] = fsum[j+1][0][d];
                        fsum[j+1][0][d] = tp[d];}}}}
    if(cnt){
        t->count = cnt;
        t->score_avg = (int)floor((double)scsum / cnt + 0.5);
        t->feed_avg=fsum[0][0][2];
        t->feed_scrarg=fsum[0][0][1];}
    return t;
}

/* Find a rating node corresponding to `temp` (by ticket code) */
ratings* find_rating_for_node(node* temp, Mhead* RT){
    ratings *start = search_by_time(temp, RT);
    start = search_by_movie_num(start, temp);
    while(start){ if(start->Id == temp->ticket_code) return start; start = start->z; }
    return NULL;
}

/* Interactive: change an existing rating by prompting the user */
ratings* change_rating_for_node(node* temp, Mhead* RT){
    ratings *r = find_rating_for_node(temp, RT);
    if(!r) return NULL;
    int rate = 1;
    do{ if(!rate) return NULL; else if(rate > 5 || rate < 1) printf(YELLOW"Invalid input\n"normal);
        printf("Enter your new rate(1-5)(0 to cancel): "); if(scanf("%d", &rate) != 1) return NULL; } while(rate > 5 || rate < 1);
    for (int i = 0; i < 5; i++) printf("%d.%s\n", i+1, fback[rate-1][i]);
    int feed = 1;
    do{ if(!feed) return NULL; else if(feed > 5 || feed < 1) printf(YELLOW"Invalid input\n"normal);
        printf("Enter your new feedback(1-5): "); if(scanf("%d", &feed) != 1) return NULL; } while(feed > 5 || feed < 1);
    r->score = rate;
    r->feedback_count = feed;
    // Recompute totals for this movie and re-sort totals list
    ratings *movie_head = search_by_time(temp, RT);
    movie_head = search_by_movie_num(movie_head, temp);
    if(movie_head) { movie_head->t = update_total_counts(movie_head); sort_total_list(&RT->total_head); }
    return r;
}
// 3D freeing
static void free_ratings_recursive(ratings *r)
{ if(!r) return;
    free_ratings_recursive(r->r); 
    free_ratings_recursive(r->l);
    free_ratings_recursive(r->z);
    free(r); }
static void free_total_recursive(total *t)
{ if(!t) return; 
    free_total_recursive(t->next);
    free(t); }
void free_all_ratings(Mhead* RT){ 
    free_ratings_recursive(RT->ratings_head);
    free_total_recursive(RT->total_head); 
    RT->ratings_head = NULL; 
    RT->total_head = NULL;
    free(RT);}

/* Free all ratings and totals (cleanup for tests) */