#include "graph.h"
#include "io.h"
#include"queue.h"
#include <stdio.h>
#include <stdlib.h>

// Initialize an empty graph
graph *creatgraph(void) {
  graph *g = malloc(sizeof(*g));
  if (!g) exit(EXIT_FAILURE);
  g->groups = calloc(2, sizeof(vertex*));
  if (!g->groups) { free(g); exit(EXIT_FAILURE); }
  for (int i = 0; i < 2; ++i) {
    vertex *head = malloc(sizeof(*head));
    if (!head) exit(EXIT_FAILURE);
    head->type = VTYPE_GROUP;
    head->id = -1;
    head->edges = NULL;
    g->groups[i] = head;
  }
  strncpy(g->groups[0]->label, "USERS_GROUP", sizeof(g->groups[0]->label) - 1);
  g->groups[0]->label[sizeof(g->groups[0]->label) - 1] = '\0';
  strncpy(g->groups[1]->label, "BADWORDS_GROUP", sizeof(g->groups[1]->label) - 1);
  g->groups[1]->label[sizeof(g->groups[1]->label) - 1] = '\0';
  return g;
} 
// Helper to find a vertex by id or email
static vertex *find_user_in_edges(edge *e, const char *email, int id, int use_id) {
  while (e) {
    if (e->to->type == VTYPE_USER) {
      if (use_id) {
        if (e->to->id == id) return e->to;
      } else {
        if (strcmp(e->to->label, email) == 0) return e->to;
      }
    } else if (e->to->type == VTYPE_GROUP) {
      vertex *found = find_user_in_edges(e->to->edges, email, id, use_id);
      if (found) return found;
    }
    e = e->next;
  }
  return NULL;
}

// Find user by email
vertex *graph_find_by_email(graph *g, const char *email) {
  if (!g || !g->groups) return NULL;
    vertex *head = g->groups[0];
    if (!head) return NULL;
    vertex *found = find_user_in_edges(head->edges, email, -1, 0);
    return found;
}

// Find user by id
vertex *graph_find_by_id(graph *g, int id) {
  if (!g || !g->groups) return NULL;
    vertex *head = g->groups[0];
    if (!head) return NULL;
    vertex *found = find_user_in_edges(head->edges, NULL, id, 1);
    return found;
}
// Add user vertex
vertex *graph_add_user(graph *g, int id, const char *email) {
  if (!g) return NULL;
  vertex *v = graph_find_by_id(g, id);
  if (v){ 
    printf(YELLOW"this User already banned.\n"normal);
    return v;
  }
  v = malloc(sizeof(*v));
  if (!v) exit(EXIT_FAILURE);
  v->type = VTYPE_USER;
  v->id = id;
  strncpy(v->label, email, sizeof(v->label) - 1);
  v->label[sizeof(v->label) - 1] = '\0';
  v->edges = NULL;
    return v;
}
// Add bad-word vertex
vertex *graph_add_badword(graph *g, const char *word) {
  if (!g||!g->groups) return NULL;
  vertex *head = g->groups[1];
  edge *e = head ? head->edges : NULL;
  while (e) {
    if (e->to->type == VTYPE_BADWORD && strcmp(e->to->label, word) == 0) return e->to;
    e = e->next;
  }
  vertex *v = malloc(sizeof(*v));
  if (!v) exit(EXIT_FAILURE);
  v->type = VTYPE_BADWORD;
  v->id = -1;
  strncpy(v->label, word, sizeof(v->label) - 1);
  v->label[sizeof(v->label) - 1] = '\0';
  v->edges = NULL;
  return v;
} 

// Add edge
bool graph_add_edge(vertex *from, vertex *to) {
  if (!from || !to) return false;
  for (edge *e = from->edges; e; e = e->next) {
    if (e->to == to) return false;
  }
  edge *e = malloc(sizeof(*e));
  if (!e) exit(EXIT_FAILURE);
  e->to = to;
  e->next = from->edges;
  from->edges = e;
  return true;
}

// Free graph
void graph_free(graph *g) {
  if (!g) return;
  if (!g->groups) { free(g); return; }
  for (int slot = 0; slot < 2; ++slot) {
    vertex *head = g->groups[slot];
    if (!head) continue;
    edge *e = head->edges;
    while (e) {
      vertex *child = e->to;
      edge *ec=child->edges;
      while(ec){
        edge *ee=ec->next;
        free(ec);
        ec=ee;
      }
        child->edges=NULL;
      edge *next_e = e->next;
      free(child);
      free(e);
      e = next_e;
    }
    free(head);
  }
  free(g->groups);
  g->groups = NULL;
  free(g);
}

// Add banned word vertex and connect it to badwords group
void addedgebw(graph *g){
  char word[32];
  printf("enter the word you want to delete: ");
  fgets(word, sizeof(word), stdin);
  word[strcspn(word, "\n")] = 0;
  vertex *w = graph_add_badword(g, word);
  graph_add_edge(g->groups[1], w);
  graph_add_edge(w, g->groups[1]);
  clear();
  printf(RED"'%s'"normal, word);
  printf(" is banned\n");
}
