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
    if (!root) {
        /* NULL is a valid BST */
        return 1;
    }
    int ret = evaluate_BST(root->left);
    if (ret && root->left) {
        ret &= root->left->key <= root->key;
    }
    ret &= evaluate_BST(root->right);
    if (ret && root->right) {
        ret &= root->right->key > root->key;
    }
    return ret;
}
