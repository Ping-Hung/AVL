#include "../include/hbt.h"

static void _avl_write_preorder(Tnode *root, FILE *fp);
static Tnode *_alloc_node();

/* main APIs */
/**
 * @brief:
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

/**
 * @brief: 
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
    Tnode *ya; /*  parent of parent */
    Tnode *parent = NULL;
    Tnode **new = a_root;
    /* search for a spot to insert, this spot should be a NULL node */
    while (*new) {
        ya = parent;
        parent = *new; /* old *new ("container of" new) */
        if (key <= (*new)->key) {
            new = &(*new)->left;
        } else {
            new = &(*new)->right;
        }
    }
    *new = _alloc_node();
    if (*new == NULL) {
        log_err(__func__, "aborting");
        return 0;
    }
    **new = (Tnode) {.key = key, .balance = 0, .left = NULL, .right = NULL};
    /* update balance from the bottom up. */ 
    if (*new == parent->left) {
        parent->balance += 1;
        /* if parent's balance becomes non-zero, it's height increased */
        if (parent->balance != 0) {
            ya->balance += 1;
        }
    } else {
        parent->balance -= 1;
        if (parent->balance != 0) {
            ya->balance += 1;
        }
    }
    /* Perform rotation on youngest ancestor (ya) as neccessary */
    if (ya->balance == 2) {

    }
    if (ya->balance == -2) {

    }
    return 1;   /* insert successfully */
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

/**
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
