#ifndef __EVALUATE_H__
#define __EVALUATE_H__
#include "hbt.h"

/* 
 * input: binary tree that may be unbalanced or not following BST property
 * output: printf("%d,%d,%d", op_err, is_bst, is_hbt)
 */

int evaluate_height_balance(Tnode *root);
int evaluate_BST(Tnode *root);

#endif
