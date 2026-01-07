#ifndef COMMENTS_H
#define COMMENTS_H

#include "types.h"

// Create a comment node from string
comments* create_comment(const char usrcoment[]);
// Insert into BST (by order)
comments* bst(comments* root, char usrcoment[]);
// Print comments in-order
void inorderprint(comments* root, int *counting);
// Delete comment by index
comments* delete(comments* root, int c);
// Free the comment BST
void freetree(comments* root);

#endif
