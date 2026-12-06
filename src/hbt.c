#include "../include/hbt.h"

static void _avl_write_preorder(Tnode *root, FILE *fp);
static Tnode *_alloc_node();

/* main APIs */
int avl_create(FILE *fp, Tnode **a_root)
{
    int ret = 1;
    if (!fp) {
        log_err(__func__, "invalid fp, exiting");
        return -1;
    }
    struct line_entry { int key; char instr; } line = { 0 };
    do {
        fread(&line, sizeof(line), 1, fp);
        switch (line.instr) {
        case 'i':
            /* insert to the tree */
            avl_insert(a_root, line.key);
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
    } while (!feof(fp)); /* ideally this should work, but this could be modified based on infile
                            format) */
build_err:
    fclose(fp);
    return ret;
}

/* @brief: Search and insert key to tree referred to by *a_root. Rotations are performed as needed to
 * balance the tree
 * @precondition: balanced tree with n nodes
 * @postcondition: balanced tree with a node containing *key* inserted, total nodes = n + 1.
 */
int avl_insert(Tnode **a_root, int key)
{
    assert(a_root && "parameter a_root needs to be non-NULL");
    if (!*a_root) {
        *a_root = _alloc_node();
        **a_root = (Tnode) {.key = key, .balance = 0, left = NULL, right = NULL};
        return 0;
    }
    return 0;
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
    if (key < HBT_MIN || key > HBT_MAX) {
        return NULL;
    }
    Tnode *node = malloc(sizeof(*node));
    if (!node) {
        log_err(__func__, "malloc failed.");
        return NULL;
    }
    return node;
}
