/* Comments: BST-based storage and helpers (simple) */
#include "comments.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Create comment node
comments* create_comment(const char usrcoment[]) {
  comments* com = calloc(1, sizeof(*com));
  if (!com) {
    perror("calloc");
    exit(EXIT_FAILURE);
  }
  strncpy(com->comment, usrcoment, sizeof(com->comment) - 1);
  com->comment[sizeof(com->comment) - 1] = '\0';
  com->x = 0;
  com->left = NULL;
  com->right = NULL;
  return com;
}

// Insert comment into BST
comments* bst(comments* root, char usrcoment[]) {
  if (!root)
    return create_comment(usrcoment);
  else if (strcmp(usrcoment, root->comment) < 0)
    root->left = bst(root->left, usrcoment);
  else if (strcmp(usrcoment, root->comment) > 0)
    root->right = bst(root->right, usrcoment);
  return root;
}
// Print comments in-order
void inorderprint(comments* root, int *counting) {
  if (!root)
    return;
  inorderprint(root->left, counting);
  if (root) {
    (*counting)++;
    root->x = *counting;
    printf("   %d->%s\n", root->x, root->comment);
  }
  inorderprint(root->right, counting);
}

// Delete comment by index
comments* delete(comments* root, int c) {
  if (!root||!c)
    return NULL;
  root->left = delete(root->left, c);
  root->right = delete(root->right, c);
  if (root->x == c) {
    if (!root->left && !root->right) {
      free(root);
      return NULL;
    } else if (!root->right) {
      comments* tempo = root->left;
      free(root);
      return tempo;
    } else if (!root->left) {
      comments* tempo = root->right;
      free(root);
      return tempo;
    } else {
      comments* tempo = root->right;
      while (tempo->left) {
        tempo = tempo->left;
      }
      root->x = tempo->x;
      strcpy(root->comment, tempo->comment);
      root->right = delete(root->right, root->x);
    }
  }
  return root;
}

// Free comment tree
void freetree(comments* root) {
  if (!root)
    return;
  freetree(root->left);
  freetree(root->right);
  free(root);
}
