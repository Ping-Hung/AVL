#include "../include/hbt.h"

static void _avl_write_preorder(Tnode *root, FILE *fp);
static Tnode *_alloc_node();

/* main APIs */
/* @brief:
 *      create a tree from given file pointer, returns build status code
 *      1: no problem, successful tree construction
 *      0: error was encountered while building the tree
 *     -1: infile is invalid that connot be opened.
 * @precondition:
 *      a_root is a valid Tnode ** 
 * @postcondition:
 *      A tree build as specified by the file pointed to by fp, which is pointed to by *a_root
 */
int avl_create(FILE *fp, Tnode **a_root)
{
    int ret = 1;
    if (!fp) {
        log_err(__func__, "invalid fp, exiting");
        ret = -1;
        goto build_err;
    }
    struct line_entry { int key; char instr; } line = { 0 };
    do {
        fread(&(line.key), sizeof(line.key), 1, fp);
        fread(&(line.instr), sizeof(line.instr), 1, fp);
        switch (line.instr) {
        case 'i':
            /* insert to the tree */
            ret = avl_insert(a_root, line.key);
            if (ret == 0) {
                goto build_err;
            }
            break;
        case 'd':
            /* delete from the tree */
            break;
        default:
            log_err(__func__, "invalid instruction");
            fprintf(stderr, "instr = %c\n", line.instr);
            ret = 0;
            goto build_err;
        }
    } while (!feof(fp));
build_err:
    fclose(fp);
    return ret;
}

/* @brief: 
 *      Search and insert key to tree referred to by *a_root. Rotations are performed as needed to
 *      balance the tree. If there are duplicate nodes, put them to the left subtree of existing
 *      node.
 * @precondition: 
 *      balanced tree with n nodes
 * @postcondition: 
 *      balanced tree with a node containing *key* inserted, total nodes = n + 1.
 */
int avl_insert(Tnode **a_root, int key)
{
    assert(a_root && "parameter a_root needs to be non-NULL");
    /* search for a spot to insert, this spot should be a NULL node */
    Tnode **loc = a_root;
    while (*loc) {
        if (key <= (*loc)->key) {
            loc = &(*loc)->left;
        } else {
            loc = &(*loc)->right;
        }
    } 
    /* *loc is NULL now for an insertion */
    *loc = _alloc_node();
    if (!*loc) {
        /* at this stage the tree config is still unchanged, so no need to do any rotation */
        log_err(__func__, "aborting");
        return 0;
    }
    **loc = (Tnode) {.key = key, .balance = 0 /* no child node */, .left = NULL, .right = NULL};
    /* check balance from the bottom up, find the youngest ancester (ya) to perform rotation */
    return 1;
}

int avl_delete(Tnode **a_root, int key)
{
    return 0;
}


int avl_print(Tnode *root, FILE *fp)
{
    if (!fp) {
        log_err(__func__, "invalid fp, exiting");
        return -1;
    }
    _avl_write_preorder(root, fp);
    return 0;
}

/*
 *  print BST constructed to outfile (binary file): pre-order traversal
 *  each non-NULL node has <key><child_status> := <int><char ∈ [0,3]>
 *    - 0: no child node ⇔  a leaf node
 *    - 1: has right child
 *    - 2: has left child
 *    - 3: has left and right children
 */
static void _avl_write_preorder(Tnode *root, FILE *fp)
{
    if (!root) {
        return;
    }
    /* sentinel values that are invalid by definition */
    int key = 0xffffffff;
    char status = 0xff; 
    key = root->key;
    status = (char)root->balance;
    if (key < HBT_MIN || key > HBT_MAX) {
        log_err(__func__, "\tinvalid key");
        fprintf(stderr, "key = %d\n", key);
        return;
    }
    if (status < 0 || status > 3) {
        log_err(__func__, "invalid status");
        fprintf(stderr, "\tstatus = %d\n", status);
        return;
    }
    fwrite(&key, sizeof(key), 1, fp);
    fwrite(&status, sizeof(status), 1, fp);
    _avl_write_preorder(root->left, fp);
    _avl_write_preorder(root->right, fp);
}
static Tnode *_alloc_node()
{
    Tnode *node = malloc(sizeof(*node));
    if (!node) {
        log_err(__func__, "malloc failed.");
        return NULL;
    }
    return node;
}
