#ifndef TYPES_H
#define TYPES_H

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// color escape sequences for terminal output
#define RED     "\x1b[31m"
#define GREEN   "\x1b[32m"
#define YELLOW  "\x1b[33m"
#define normal  "\x1b[0m"
#define ORANGE  "\x1b[38;5;208m"
#define GREY  "\x1b[90m"
#define BLUE   "\x1b[36m"

// Project-wide constants
#define MAX_EMAIL 35
#define MAX_MOVIE_NAME 30
#define MAX_USER_NAME 10
#define MAX_PASSWORD 15
#define MAX_COMMENT 80
#define MAX_ADMIN 5
// To make debuging & testing faster and easier
extern bool validation;
// Core data structures used across modules
// Binary search tree node for storing user comments
typedef struct comments {
  int x;
  char comment[MAX_COMMENT];
  struct comments *left, *right;
} comments;
// Food item linked list node
typedef struct food {
  char food[20];
  int itsprice;
  struct food* link;
} food;
// Pointers to head/tail of a food list
typedef struct foodptr {
  food *feats, *reats;
} foodptr;

// Movie information (number, room, time)
typedef struct movie {
  int movie_number, room;
  char time_str[9], time_slot;
} movie; 

// Customer node stored in the queue
typedef struct node {
  // Root of the customer's comments BST
  comments* root;
  movie* movie_info;
  int price, ticket_code, age, statue;
  char id[15], mail[MAX_EMAIL];
  bool rated;  
  // Seat in the customer's seat list (Nested queue linked list)
  struct seat {
  char seat_id[3], status[10];
  struct seat* next;
};  
  struct seat_queue {
  struct seat *head,*tail;
};
  struct seat_queue seatq;
  struct seat* current_seat;
  foodptr* food_list;
  struct node* link;
} node;
// main queue structure
typedef struct queue {
  node *front, *rear;
} queue;
// Graph-related types
// Type of vertex in graph
typedef enum { VTYPE_USER, VTYPE_BADWORD, VTYPE_GROUP } vtype;
// Edge linking to another vertex
typedef struct edge {
  struct vertex *to;
  struct edge *next;
} edge;
// Vertex in graph with adjacency list
typedef struct vertex {
  vtype type;
  int id;
  char label[MAX_EMAIL];
  edge *edges;
} vertex;
// Graph container holding vertex groups
typedef struct graph {
  vertex **groups;
} graph;

// Ratings aggregation structures
typedef struct total{
  int score_avg, count, feed_avg, feed_scrarg;
  char movie[50];
  struct total *next;
}total;
// 3D linked list *r time *l movies *z customers 
typedef struct ratings {
  struct ratings* r, * l, *z;
  char movie_time;
  int movie_num, score, Id, feedback_count;
// Each chain of customers have there own total(Each movie's total)
  total *t;
} ratings;
typedef struct Mhead{
ratings *ratings_head;
total *total_head;
}Mhead;
/* Admin structure */

// Admin's password
typedef struct En{
  unsigned int Ent;
  struct En *next;
}En;
// Hashtable for security
typedef struct ht{
  En **hash;
  int size;
}hash;
// Admin
typedef struct admin {
  char username[MAX_USER_NAME + 1];
  size_t wait;
  int tries;
} admin;
// Stack structure for admins
typedef struct stack {
  int top, front;
} stack;
#endif
