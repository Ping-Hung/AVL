#include "../include/evaluate.h"


static int _validate_bst(Tnode *root, int min, int max)
{
    if (!root) { /* an empty tree is a valid bst */
        return 1;
    }
    if (root->key < min || root->key > max) {   /* root->key falls outside of permitted range, so
                                                   it's not a valid bst */ 
        return 0;
    }
    return _validate_bst(root->left, min, root->key) && 
           _validate_bst(root->right, root->key, max);
}

/* main/public APIs */
/**
 * input: binary tree rooted at root
 * output: 0 or 1 ⇔  not BST or is BST
 * criteria: 
 *  - NULL/empty tree is a valid bst
 *  - valid bst has valid right subtree and valid left subtree
 *  - root->right->key > root->key ≥ root->left->key
 */
int evaluate_BST(Tnode *root)
{
    return _validate_bst(root, INT_MIN, INT_MAX);
}

/**
 * input: binary tree rooted at root
 * output: 0 or 1 ⇔  not height-balanced or is height-balanced
 * criteria: 
 *  - NULL/empty tree is height balanced
 *  - Tnode *node is height balanced iff node->balance = 0 or ±1
 *  - height-balanced tree has valid children (left and right subtree)
 */
int evaluate_height_balance(Tnode *root)
{
    if (!root) {
        return 1;
    }
    if (evaluate_height_balance(root->left) &&
        evaluate_height_balance(root->right)) {
        return root->balance == -1 || root->balance == 0 || root->balance == 1;
    }
    return 0;
}
