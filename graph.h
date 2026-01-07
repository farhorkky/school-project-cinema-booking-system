#ifndef GRAPH_H
#define GRAPH_H
#include "types.h"

// Create an empty graph
graph *creatgraph(void);
// Find vertex by email
vertex *graph_find_by_email(graph *g, const char *email);
// Find vertex by id
vertex *graph_find_by_id(graph *g, int id);
// Add a user vertex
vertex *graph_add_user(graph *g, int id, const char *email);
// Add a bad-word vertex
vertex *graph_add_badword(graph *g, const char *word);
// Add directed edge between vertices
bool graph_add_edge(vertex *from, vertex *to);
// Free graph memory
void graph_free(graph *g);
// Add edges for banned words
void addedgebw(graph *g);
#endif
