#include "../include/hbt.h"

static Tnode *_alloc_node();
static void _avl_write_preorder(Tnode *root, FILE *fp);
static inline void _update_balance_along(Tnode *start, Tnode *end);
static inline void CR(Tnode **node, Tnode **child);
static inline void CCR(Tnode **node, Tnode **child);

/* main APIs */
/**
 * @brief:
 *      create a tree from given file pointer, returns build status code
 *      1: no problem, successful tree construction
 *      0: error was encountered while building the tree
 *     -1: infile is invalid that connot be opened.
 * @precondition:
 *      a_root is a valid Tnode **, referring to an address holding NULL (ideally)
 * @postcondition:
 *      A tree build as specified by the file pointed to by fp, which is pointed to by *a_root. This
 *      tree shall
 *      1. follows the BST property.
 *      2. be height balanced.
 */
int avl_create(FILE *fp, Tnode **a_root)
{
    int ret = 1;
    if (!fp) {
        log_err(__func__, "invalid fp, exiting");
        return -1;
    }
    struct line_entry { int key; char instr; } line = { 0 };
    while (fread(&(line.key), sizeof(line.key), 1, fp) == 1 &&
           fread(&(line.instr), sizeof(line.instr), 1, fp) == 1) {
        switch (line.instr) {
        case 'i':
            /* insert to the tree */
            ret = avl_insert(a_root, line.key);
            if (ret == 0) {
                goto exit;
            }
            break;
        case 'd':
            /* delete from the tree */
            break;
        default:
            log_err(__func__, "invalid instruction");
            fprintf(stderr, "instr = %c\n", line.instr);
            ret = 0;
            goto exit;
        }
    }
exit:
    return ret;
}

/**
 * @brief: 
 *      Search and insert key to tree referred to by *a_root. Rotations are performed as needed to
 *      balance the tree. If there are duplicate nodes, put them to the left subtree of existing
 *      node.
 * @precondition: 
 *      - balanced BST with n nodes
 *      - BST property maintained
 * @postcondition: 
 *      - balanced BST with a node containing *key* inserted
 *      - total nodes = n + 1. 
 *      - BST property maintained.
 */
int avl_insert(Tnode **a_root, int key)
{
    // TODO: remember to update *a_root after a change in tree config!!
    assert(a_root && "parameter a_root needs to be non-NULL");

    Tnode *ya = NULL;       /* youngest ancestor: a node with balance = ±1 is a plausible
                               candidate */
    Tnode *parent = NULL;   /* "containter" of new (i.e. parent->left == *new or 
                               parent->right == *new is the invariant) */
    Tnode **new = a_root;
    /* search for a spot to insert, this spot should be a NULL node */
    /* might have to consider when *a_root is NULL, ya and parent are both NULL in that case */
    while (*new) {
        if ((*new)->balance == 1 || (*new)->balance == -1) {
            ya = *new;
        }
        parent = *new;
        if (key <= (*new)->key) {
            new = &(*new)->left;
        } else {
            new = &(*new)->right;
        }
    }  
    *new = _alloc_node();
    if (*new == NULL) {
        log_err(__func__, "aborting");
        goto insert_error;
    }
    **new = (Tnode) {.key = key, .balance = 0, .left = NULL, .right = NULL};
    if (!parent && !ya) { /* inserting to an empty tree */
        fprintf(stderr, "inserting to empty tree\n");
        goto insert_success;
    }
    /* update parent's balance, to decide if the tree grows taller */
    if (key <= parent->key) {
        parent->balance++;
    } else {
        parent->balance--;
    }
    if (!ya) {  
        fprintf(stderr, "inserting to a tree with a single node\n");
        goto insert_success;
    }
    /*  update balance from ya to *new (parent's child) (depending on how parent->balance) */
    if (parent->balance == 0) {
        /* overall height of tree rooted at ya stays unchanged, insertion completed without the need
         * of rotation*/
        goto insert_success;
    }
    /* parent->balance can only be -1 or 1 now (i.e. taller on one side) */
    /* update the balances of the subtree rooted at ya: top-down */
    _update_balance_along(ya, parent);

    /* Perform rotation on youngest ancestor (ya) as neccessary */
    if (ya->balance < 2 && ya->balance > -2) { 
        /* no height change after insertion (ya->balance = -1, 0, or 1) */
        goto insert_success;
    } 

    /* at this point, *new is the newly inserted node; parent is its parent; ya is the youngest
     * ancestor */
    Tnode *B = (key <= ya->key) ? ya->left : ya->right; // may also consider using ya->balance to
                                                        // decide which child to take on
    Tnode *C = NULL;
    switch (ya->balance) {
    case -2: {
                 if (B->balance == -1) {
                     /**
                      * case 1: ya and B have same polarity (both taller on the right)
                      *  - one rotation only 
                      *  - CCR rotation: B becomes parent of ya
                      */
                     CCR(&ya, &B);
                     ya->balance = 0;
                     B->balance = 0;
                     *a_root = ya;  // tentative solution, might only for this case only
                 } 
                 if (B->balance == 1) {
                     /**
                      * case 2: ya and B different polarity
                      *  => ya taller on the left; B taller on the right
                      *  - B->left ⇔  C                                    
                      *  - 2 rotations
                      *  - three sub-cases 
                      */
                     C = B->left;
                     if (C == *new) { /* Case C: C is the leaf node inserted, B is its parent */
                         CR(&B, new);
                         CCR(&ya, &B);
                         /* preventional asserts */
                         assert(ya->left == B);
                         assert(ya->right == *new);
                         assert(B->key <= ya->key);
                         assert(ya->key <= (*new)->key);

                         ya->balance = 0;
                         B->balance = 0;
                         (*new)->balance = 0;
                     } else if (key <= C->key ) { /* case A: C has subtrees, and *new
                                                    resides on the left */
                        CR(&B, &C);
                        CCR(&ya, &B);
                        ya->balance = 0;
                        B->balance = 0;
                        C->balance = -1;
                    } else { /* case B: C has subtrees, and *new resides on the right */
                        CR(&B, &C);
                        CCR(&ya, &B);
                        ya->balance = 0;
                        B->balance = 1;
                        C->balance = 0;
                    }

                 }

             } break;
    case 2: {
                if (B->balance == 1) {
                    /**
                     * case 1: ya and B have same polarity (both taller on the left)
                     *  - one rotation only 
                     *  - CR rotation: B becomes the parent of ya
                     */
                    CR(&ya, &B);
                    ya->balance = 0;
                    B->balance = 0;

                    *a_root = ya;   // I think this is a tentative solution for this case only
                }
                if (B->balance == -1) {
                    /**
                     * case 2: ya and B have different polarity 
                     *      => ya taller on the left; B taller on the right
                     *  - B->right ⇔  C
                     *  - 2 rotations
                     *  - three sub-cases 
                     */
                    C = B->right;
                    if (C == *new) { /* case C: LR rotation and C has no subtrees */
                        CCR(&B, new);
                        /* now old_new is above old_B */
                        CR(&ya, &B);
                        /* now old_new is the parent of ya and B */
                        assert(ya->left == B);
                        assert(ya->right == *new);
                        assert(B->key <= ya->key);
                        assert(ya->key <= (*new)->key);
                        ya->balance = 0;
                        B->balance = 0;
                        (*new)->balance = 0;
                    } else if (key <= C->key ) { /* case A: C has subtrees, and *new
                                                    resides on the left */
                        CR(&B, &C);
                        CCR(&ya, &B);
                        assert(ya->left == C);
                        assert(ya->right == B);
                        ya->balance = 0;
                        B->balance = 0;
                        C->balance = -1;
                    } else { /* case B: C has subtrees, and *new resides on the right */
                        CCR(&B, &C);
                        CR(&ya, &B);
                        assert(ya->left == C);
                        assert(ya->right == B);
                        ya->balance = 0;
                        B->balance = 1;
                        C->balance = 0;
                    }
                } 
            } break;
    default:
            log_err(__func__, "youngest ancestor has weird balance after balance update");
            fprintf(stderr, "[%s], ya->balance = %d\n", __func__, ya->balance);
            goto insert_error;
    }

insert_success:
    return 1;
insert_error:
    return 0;
}

int avl_delete(Tnode **a_root, int key)
{
    return 0;
}

void avl_destroy(Tnode **a_root)
{
    assert(a_root && "parameter a_root needs to be a valid Tnode **");
    if (!*a_root)
        return;
    avl_destroy(&(*a_root)->left);
    avl_destroy(&(*a_root)->right);
    free(*a_root);
    *a_root = NULL;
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

static Tnode *_alloc_node()
{
    Tnode *node = malloc(sizeof(*node));
    if (!node) {
        log_err(__func__, "malloc failed.");
        return NULL;
    }
    return node;
}

/**
 *  print BST constructed to outfile (binary file): pre-order traversal
 *  each non-NULL node has <key><child_config> := <int><char ∈ [0,3]>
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
    int key = root->key;
    char config = (char)root->balance;
    if (key  < INT_MIN || key > INT_MAX) { /* already "cast" 29-bit key into 31-bit, so use 31-bit value to check */
        log_err(__func__, "\tinvalid key");
        fprintf(stderr, "key = %d = %x\n", key, key);
        fprintf(stderr, "%x\n", HBT_MIN);
        return;
    }
    if (config < 0 || config > 3) {
        log_err(__func__, "invalid config");
        fprintf(stderr, "\tconfig = %d\n", config);
        return;
    }
    fwrite(&key, sizeof(key), 1, fp);
    fwrite(&config, sizeof(config), 1, fp);
    _avl_write_preorder(root->left, fp);
    _avl_write_preorder(root->right, fp);
}

/**
 * @brief: update the balance field of every node on path [start, end). Note that end->balance is
 * not updated. i.e. end is not part of the path, the last node whose balance is updated is the
 * *parent* of end.
 * @precondition: 
 *      - start = ya, end = parent of newly inserted node; both cannot be NULL
 *      - BST property has to be maintained
 *      - height balance is not updated
 * @postcondition: 
 *      - start = ya, end = newly inserted node; both cannot be NULL
 *      - BST property has to be maintained
 *      - height balance is UPDATED
 *      - NOTHING ELSE IS CHANGED
 */
static inline void _update_balance_along(Tnode *start, Tnode *end)
{
    /* only consider the case which parent of the newly inserted node has balance of 1, -1 */
    if (!start) {
        log_err( __func__, "expected start == ya (youngest ancestor) to be non-NULL");
        return;
    }
    if (!end) {
        log_err(__func__, "expected end == parent of newly inserted node to be non-NULL");
        return;
    }
    while (start != end) {
        if (end->key > start->key) {
            start->balance--;
            start = start->right;
        } else {
            start->balance++;
            start = start->left;
        }
    }
}

/**
 * @brief: clock wise rotation 
 * @precondition: 
 *  - (*node)->left == child
 *  - BST property maintained
 * @postcondition:
 *  - BST property maintained
 *  - (*node)->right == child (*node gets updated to old child, which is now above old *node. Old
 *  *node gets "pushed down" to the right of old *child)
 *               _____
 *              |    |
 *              v   |
 */
static inline void CR(Tnode **node, Tnode **child)
{
    assert(node && child);
    assert((*node)->left == *child);
    Tnode *tmp = *node;
    (*node)->left = (*child)->right;
    (*child)->right = *node;
    *node = *child;
    *child = tmp;
}

/**
 * @brief: counter-clock wise rotation 
 * @precondition: 
 *  - (*node)->right == child
 *  - BST property maintained
 * @postcondition:
 *  - BST property maintained
 *  - (*node)->left == child (*node gets updated to old child, which is now above old *node. Old
 *  *node gets "pushed down" to the left of old *child)
 *           _______
 *          |      |
 *         |       v
 */
static inline void CCR(Tnode **node, Tnode **child)
{
    assert(node && child);
    assert((*node)->right == *child);
    Tnode *tmp = *node;
    (*node)->right = (*child)->left;
    (*child)->left = *node;
    *node = *child;
    *child = tmp;
}

