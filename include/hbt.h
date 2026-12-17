#ifndef __HBT_H__
#define __HBT_H__

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <limits.h>

/* balanced tree/node: -1 ≤ node.balance ≤ 1 */
typedef struct _Tnode {
    int key:29;         
    int balance:3;  /* balance := height(left) - height(right) by DEFINITION */
    struct _Tnode *left;
    struct _Tnode *right;
} Tnode; /* this looks like 24 bytes */
#define HBT_MAX ((1U << 28) - 1)  /* preserve the MSB for signedness: so use 2^28 - 1.
                                   * Equates to 0x0fffffff*/
#define HBT_MIN -HBT_MAX - 1

/* helper util (like loggers) */
#define log_err(src, msg) fprintf(stderr, "[%s] %s\n", (src), (msg))

/*
 * input: file specifying how a tree should be built
 * output: a HBT living on the heap
 */

/* create */
int avl_create(FILE *fp, Tnode **a_root);

/* insertion */
int avl_insert(Tnode **a_root, int key);

/* deletion */
int avl_delete(Tnode **a_root, int key);

/* free entire tree */
void avl_destroy(Tnode **root);

/* produce outfile */
int avl_print(Tnode *root, FILE *fp);

#endif
