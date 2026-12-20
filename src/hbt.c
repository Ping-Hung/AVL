#include "../include/hbt.h"

static Tnode *_alloc_node();
static void _avl_write_preorder(Tnode *root, FILE *fp);
static inline void _update_balance_along(Tnode *start, Tnode *end);
static inline void _rebalance(Tnode **subtree, Tnode **new_node); /* "multiplex" subtree to CR or CCR */
static inline void  CR(Tnode **subtree);
static inline void CCR(Tnode **subtree);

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
 * @brief: Search and insert key to tree referred to by *a_root.
 * @precondition: 
 *      - balanced BST with n nodes pointed by *a_root
 *      - BST property maintained
 * @postcondition: 
 *      - balanced BST with a node containing *key* inserted
 *      - total nodes = n + 1. 
 *      - BST property maintained.
 * @outline
 *      1. Search and insert key to tree referred to by *a_root.
 *      2. Perform rotations to balance the tree
 * [note]: duplicate nodes are put to the **left**
 */
int avl_insert(Tnode **a_root, int key)
{
    assert(a_root && "parameter a_root needs to be non-NULL");
    Tnode **ya = a_root;  /* youngest ancestor */
    Tnode *parent = NULL;/* "containter" of new (i.e. new is parent's left or right field) */
    Tnode **new = a_root;
    /* search for a spot to insert, this spot should be a NULL node */
    while (*new) {
        if ((*new)->balance == 1 || (*new)->balance == -1) {
            /* any node with balance = ±1 can be the yangest ancestor */
            ya = new;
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
        return 0;
    }
    **new = (Tnode) {.key = key, .balance = 0, .left = NULL, .right = NULL};
    if (*ya == *new) {
        fprintf(stderr, "inserting to empty tree\n");
        return 1;
    }
    /* update parent's balance to decide if the tree grows taller */
    if (key <= parent->key) {
        parent->balance++;
    } else {
        parent->balance--;
    }

    if (ya == a_root && parent == *a_root) {  
        fprintf(stderr, "inserting to a tree with a single node\n");
        return 1;
    }
    /*  update balance from ya to *new (parent's child) */
    if (parent->balance == 0) {
        /* overall height of tree rooted at ya stays unchanged, insertion completed without the need
         * of rotation*/
        return 1;
    }

    /* parent->balance can only be -1 or 1 now (i.e. taller on one side) */
    /* update the balances of the subtree rooted at ya: top-down */
    _update_balance_along(*ya, parent);

    /* Perform rotation on youngest ancestor (ya) as neccessary */
    if ((*ya)->balance < 2 && (*ya)->balance > -2) { 
        /* no height change after insertion ((*ya)->balance = -1, 0, or 1) */
        return 1;
    } 
    _rebalance(ya, new);
    return 1;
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
    /* this is supposed to be a 2-bit value */
    char config = ((root->left != NULL) << 1) | (root->right != NULL);
    assert(config >= 0 && config <= 3);
    if (key  < INT_MIN || key > INT_MAX) { /* already "cast" 29-bit key into 31-bit, so use 31-bit value to check */
        log_err(__func__, "\tinvalid key");
        fprintf(stderr, "key = %d = %x\n", key, key);
        fprintf(stderr, "%x\n", HBT_MIN);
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
 *  - subtree != NULL and *subtree != NULL
 *  - subtree is the root of the subtree being rotated
 *  - (*subtree)->left == child
 *  - BST property maintained
 * @postcondition:
 *  - *subtree remains the root of the rotated tree
 *  - BST property maintained
 *  - Children of *subtree are still attached to subtree, but in different topology
 */
static inline void  CR(Tnode **subtree)
{
    assert(subtree && "parameter subtree needs to be non-NULL");
    assert(*subtree && "cannot rotate an empty tree");
    Tnode *child = (*subtree)->left;
    (*subtree)->left = child->right;
    child->right = *subtree;
    *subtree = child;
}

/**
 * @brief: counter-clock wise rotation 
 * @precondition: 
 *  - subtree and *subtree both non-NULL
 *  - (*subtree)->right == child
 *  - BST property maintained
 * @postcondition:
 *  - *subtree remains the root of the rotated tree
 *  - BST property maintained
 *  - Children of *subtree are still attached to subtree, but in different topology
 */
static inline void CCR(Tnode **subtree)
{
    assert(subtree && "parameter subtree needs to be non-NULL");
    assert(*subtree && "cannot rotate an empty tree");
    Tnode *child = (*subtree)->right;
    (*subtree)->right = child->left;
    child->left = *subtree;
    *subtree = child;
}

/**
 * @brief: decides how many/which type of rotation needs to performed to restore height, then
 * rotates the tree to restore height-balanceness
 * @precondition:
 *  - (*subtree)->balance is ±2
 *  - *subtree is not a leaf node or NULL
 * @postcondition:
 *  - The subtree is height balanced (each tree node has balance of 0 or ±1)
 *  - Total number of nodes remain unchanged
 *  - BST property is maintained
 */
static inline void _rebalance(Tnode **subtree, Tnode **new_node)
{
    assert(subtree && *subtree);
    /* at this point, *new_node is the new_nodely inserted node; parent is its parent; (*ya) is the youngest
     * ancestor */
    Tnode *B = NULL;
    switch ((*subtree)->balance) {
    case -2: {
                 B = (*subtree)->right;
                 if (B->balance == -1) {
                     /**
                      * case 1: (*subtree) and B have same polarity (both taller on the right)
                      *  - one rotation only 
                      *  - CCR rotation: B becomes parent of (*subtree)
                      * subtree →  [R]                                     subtree →    B
                      *           /  \       Counter-Clock-Wise Rotation              /   \ 
                      *          T1  B  ← B             ⇒                           [R]   T3
                      *             / \                                            /  \
                      *           T2  T3                                          T1  T2 
                      */
                     CCR(subtree);
                     assert(B == *subtree && "CCR should promote the right child into the new root");
                    (*subtree)->balance = 0;
                    (*subtree)->left->balance = 0; 
                 } 
                 if (B->balance == 1) {
                     /**
                      * case 2: (*subtree) and B have different polarities
                      *      ⇒  (*subtree) taller on the left; B taller on the right
                      *  - B->left ⇔  C                                    
                      *  - 2 rotations
                      *  - three sub-cases 
                      */
                     Tnode *C = B->left;
                     if (B->left == *new_node) { /* Case C: C is the leaf node inserted, B is its parent */
                         CR(&B);
                         CCR(subtree);
                         /* preventional asserts */
                         assert((*subtree)->left == B);
                         assert((*subtree)->right == *new_node);
                         assert(B->key <= (*subtree)->key);
                         assert((*subtree)->key <= (*new_node)->key);

                         (*subtree)->balance = 0;
                         B->balance = 0;
                         (*new_node)->balance = 0;
                     } else if ((*new_node)->key <= B->left->key ) { /* case A: C has subtrees, and
                                                                      *new_node resides on the left
                                                                      */
                         CR(&B);
                         CCR(subtree);
                         (*subtree)->balance = 0;
                         B->balance = 0;
                         C->balance = -1;
                     } else { /* case B: C has subtrees, and *new_node resides on the right */
                         CR(&B);
                         CCR(subtree);
                         (*subtree)->balance = 0;
                         B->balance = 1;
                         C->balance = 0;
                     }

                 }

             } break;
    case 2: {
                B = (*subtree)->left;
                if (B->balance == 1) {
                    /**
                     * case 1: (*subtree) and B have same polarity (both taller on the left)
                     *  - one rotation only 
                     *  - CR rotation: B becomes the parent of (*subtree)
                     */
                    CR(subtree);
                    /* only (?) old subtree and subtree needs to update balances */
                    (*subtree)->balance = 0;
                    (*subtree)->right->balance = 0; 
                }
                if (B->balance == -1) {
                    /**
                     * case 2: (*subtree) and B have different polarity 
                     *      => (*subtree) taller on the left; B taller on the right
                     *  - B->right ⇔  C
                     *  - 2 rotations
                     *  - three sub-cases 
                     */
                    Tnode *C = B->right;
                    if (C == *new_node) { /* case C: LR rotation and C has no subtrees */
                        CCR(&B);
                        /* now old_new_node is above old_B */
                        CR(subtree);
                        /* now old_new_node is the parent of (*subtree) and B */
                        assert((*subtree)->left == B);
                        assert((*subtree)->right == *new_node);
                        assert(B->key <= (*subtree)->key);
                        assert((*subtree)->key <= (*new_node)->key);
                        (*subtree)->balance = 0;
                        B->balance = 0;
                        (*new_node)->balance = 0;
                    } else if ((*new_node)->key <= C->key ) { /* case A: C has subtrees, and
                                                               *new_node resides on the left */
                        CR(&B);
                        CCR(subtree);
                        assert((*subtree)->left == C);
                        assert((*subtree)->right == B);
                        (*subtree)->balance = 0;
                        B->balance = 0;
                        C->balance = -1;
                    } else { /* case B: C has subtrees, and *new_node resides on the right */
                        CCR(&B);
                        CR(subtree);
                        assert((*subtree)->left == C);
                        assert((*subtree)->right == B);
                        (*subtree)->balance = 0;
                        B->balance = 1;
                        C->balance = 0;
                    }
                } 
            } break;
    default:
            log_err(__func__, "youngest ancestor has abnormal balance value");
            fprintf(stderr, "[%s], (*subtree)->balance = %d\n", __func__, (*subtree)->balance);
            return;
    }
}
