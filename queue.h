#ifndef QUEUE_H
#define QUEUE_H

#include "types.h"
#include "graph.h"

// Enqueue node; returns new head
node* enqueue(queue* queue, int count, graph *g, int* minor);
// Remove node and return next
node* dequeue(node* ptr);
// Display helpers for printing nodes and queue
void display_helper(node* ptr);
void displayqueue(queue* queue);
// Find a customer in queue by graph lookup
node* find_customer(queue* queue, graph *g);
// Return node if it wants to eat, otherwise NULL
node* want_to_eat(node* temp, Mhead* RT);
// Get or attach a comment to a node
void displaycomments(queue *queue, node *temp);
node* get_comment(node* temp, graph *g, Mhead* RT);
node* clear_seats(node* temp);
node* clear_foods(node* temp);
void freePartialNode(node* n);
void status(struct seat* snew);
// Seat selection menu UI
void seatmenu(node* newnode, queue* queue);
// Collect seat information for a new node; returns updated node.
node* getseats(node* newnode, queue* queue, int ab);
// Read and validate email for node
node* getemail(queue* queue, node* newnode, graph *g);
// Choose movie and showtime for node
node* getmovieandtime(queue* queue, node* newnode, char d[]);


// Count taken seats for the requested show
int count_taken_seats(node* newnode, queue* queue, int reall);
// Return true if given seat is free
bool is_seat_available(node* newnode, queue* queue, struct seat* snew);

// Check uniqueness of ticket/email in queue
bool is_unique_in_queue(queue* queue, node* newnode);
// Validate email format and other checks
bool emailvalidation(node* newnode);
// Ensure ticket is unique across queue and graph
bool is_unique_ticket(queue* queue, node* newnode, graph *g);

// Check if node/email is banned
bool banned(graph *g, node* newnode);
// Return true if the given email id is not banned.
bool is_not_banned(graph *g, char emid[]);
// Build email blacklist from queue and graph
void createmailblacklist(queue* queue, graph *g);

#endif
