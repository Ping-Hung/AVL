# Codex conversation
## User

how may I refactor avl_insert so it's cleaner/easier to follow? Just give me suggestions

## Assistant

I’ll read `avl_insert` and its helpers, then suggest refactors without changing any files.

## Activity

    $ sed -n '60,260p' src/hbt.c; grep -nE 'static |balance' include/hbt.h src/hbt.c | tail -16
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
    src/hbt.c:235:                        C->balance = 0;
    src/hbt.c:240:            log_err(__func__, "youngest ancestor has weird balance after balance update");
    src/hbt.c:241:            fprintf(stderr, "[%s], ya->balance = %d\n", __func__, ya->balance);
    src/hbt.c:277:static Tnode *_alloc_node()
    src/hbt.c:295:static void _avl_write_preorder(Tnode *root, FILE *fp)
    src/hbt.c:301:    char config = (char)root->balance;
    src/hbt.c:320: * @brief: update the balance field of every node on path [start, end). Note that end->balance is
    src/hbt.c:321: * not updated. i.e. end is not part of the path, the last node whose balance is updated is the
    src/hbt.c:326: *      - height balance is not updated
    src/hbt.c:330: *      - height balance is UPDATED
    src/hbt.c:333:static inline void _update_balance_along(Tnode *start, Tnode *end)
    src/hbt.c:335:    /* only consider the case which parent of the newly inserted node has balance of 1, -1 */
    src/hbt.c:346:            start->balance--;
    src/hbt.c:349:            start->balance++;
    src/hbt.c:368:static inline void CR(Tnode **node, Tnode **child)
    src/hbt.c:392:static inline void CCR(Tnode **node, Tnode **child)
    ✓ • 0ms

## Activity

    $ sed -n '333,410p' src/hbt.c; grep balance include/hbt.h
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
    
    /* balanced tree/node: -1 ≤ node.balance ≤ 1 */
        int balance:3;  /* balance := height(left) - height(right) by DEFINITION */
    ✓ • 0ms

## Assistant

I'd keep your iterative **youngest ancestor (YA)** approach. The main source of complexity in your current `avl_insert()` is that it handles searching, insertion, balance updates, rotations, and pointer management all in one function.

Here are my suggestions, in order of priority.

## 1. Break `avl_insert()` into smaller functions

Ideally, `avl_insert()` should read almost like pseudocode.

```c
int avl_insert(Tnode **a_root, int key)
{
    /* Find insertion position and youngest ancestor */

    /* Allocate and insert the new node */

    /* Update balances along the insertion path */

    /* Rebalance if necessary */

    return 1;
}
```

I'd consider extracting these private helpers:

| Function | Responsibility |
|---|---|
| `find_insert_position()` | Locate insertion position and YA |
| `alloc_node()` | Allocate and initialize a node |
| `update_balance_along()` | Update balances along the insertion path |
| `rebalance()` | Determine which rotation is necessary |
| `rotate_left()` | Perform a counterclockwise rotation |
| `rotate_right()` | Perform a clockwise rotation |

## 2. Make `ya` a `Tnode **`

**This is probably the most important change for your implementation.**

You currently have:

```c
Tnode *ya = NULL;
Tnode **new = a_root;
```

Consider:

```c
Tnode **ya = a_root;
Tnode **slot = a_root;
```

During traversal:

```c
if ((*slot)->balance != 0) {
    ya = slot;
}
```

This way, `ya` remembers the actual pointer connecting the youngest ancestor to the tree.

```text
          [20]
          /  \
        [10] [30]
        /
      [5]
```

If node `10` is your youngest ancestor:

```c
Tnode *ya;     // points to node 10
Tnode **ya;    // points to node 20's left pointer
```

The latter allows you to reconnect the rotated subtree automatically, regardless of whether YA is the root.

This also addresses your tentative solution:

```c
*a_root = ya;
```

That assignment could disconnect the rest of the tree when rotating a non-root subtree, potentially causing memory leaks.

## 3. Simplify your rotation functions

Currently:

```c
CR(Tnode **node, Tnode **child);
CCR(Tnode **node, Tnode **child);
```

The child is already determined by the rotation direction, so passing it explicitly is redundant.

Consider:

```c
static void rotate_left(Tnode **subtree);
static void rotate_right(Tnode **subtree);
```

Then all four rotation cases become straightforward.

| Case | Operations |
|---|---|
| LL | `rotate_right(ya)` |
| RR | `rotate_left(ya)` |
| LR | `rotate_left(&(*ya)->left)` followed by `rotate_right(ya)` |
| RL | `rotate_right(&(*ya)->right)` followed by `rotate_left(ya)` |

This also eliminates the mental overhead of tracking how `ya`, `B`, and `C` exchange identities after each rotation.

## 4. Eliminate the three subcases for double rotations

You currently distinguish between:

```c
if (C == *new) {
    ...
} else if (key <= C->key) {
    ...
} else {
    ...
}
```

Instead, use **the balance of `C` before rotation**.

```c
int old_balance = C->balance;
```

| `C->balance` | Meaning |
|---:|---|
| `1` | Left subtree grew taller |
| `0` | C is the newly inserted leaf in this insertion case |
| `-1` | Right subtree grew taller |

The rotation sequence remains identical across all three subcases. Only the resulting balance assignments differ.

I'd structure it like this:

```c
/* Save original balance */

/* Perform double rotation */

/* Assign balances based on original balance */
```

This would eliminate a considerable amount of duplicated code.

It would also help prevent inconsistencies like your current LR case A, which performs the opposite rotation sequence from the other LR subcases.

## 5. Remove special handling of `parent`

Currently, you update the parent's balance separately:

```c
if (key <= parent->key) {
    parent->balance++;
} else {
    parent->balance--;
}
```

Then update the remaining path:

```c
_update_balance_along(ya, parent);
```

Consider updating the entire path from YA up to, but excluding, the newly inserted node in one operation.

```c
update_balance_along(*ya, *slot);
```

With YA defaulting to the root when no nonzero balance is encountered, you can potentially eliminate:

- The `parent` variable.
- Separate parent balance updates.
- The single-node special case.
- The `parent->balance == 0` early exit.

Your current `if (!ya)` condition also doesn't necessarily mean the tree contains a single node. A perfectly balanced tree containing seven nodes could satisfy that condition.

## 6. Replace unnecessary `goto` statements with early returns

Your current labels:

```c
insert_success:
    return 1;
insert_error:
    return 0;
```

Since neither label performs shared cleanup, you could simply write:

```c
if (*slot == NULL) {
    log_err(__func__, "aborting");
    return 0;
}
```

And:

```c
if (abs((*ya)->balance) < 2) {
    return 1;
}
```

I'd reserve `goto` for situations involving shared resource cleanup.

## 7. Improve variable naming

| Current | Suggested |
|---|---|
| `new` | `slot` or `insert_pos` |
| `ya` | `ya` or `pivot` |
| `B` | `child` |
| `C` | `grandchild` |
| `CR` | `rotate_right` |
| `CCR` | `rotate_left` |

I think `ya` is perfectly reasonable to retain if you're following a textbook algorithm that uses that terminology.

---

**My recommended refactoring order:**

1. Simplify the rotation function signatures.
2. Change `ya` to a pointer-to-pointer.
3. Consolidate balance updates.
4. Extract `rebalance()`.
5. Simplify double rotation subcases.
6. Clean up comments and control flow.

I'd aim for an `avl_insert()` of approximately 25–40 lines while preserving your iterative algorithm, \(O(\log n)\) time complexity, and \(O(1)\) auxiliary space.

No files changed.
