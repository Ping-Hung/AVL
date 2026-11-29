#ifndef __HBT_H__
#define __HBT_H__

#include <stdlib.h>
#include <ctype.h>

typedef struct _Tnode {
    int key:29;         
    int balance:3;  /* balance = height(left) - height(right) by DEFINITION */
    struct _Tnode *left;
    struct _Tnode *right;
} Tnode;
#define HBT_MAX ((1U << 28) - 1)  /* preserve the MSB for signedness: so use 2^28 - 1.
                                   * Equates to 0x0fffffff*/
#define HBT_MIN -MAX_KEY

/* create */

/* insertion */
int avl_insert(Tnode *root, int key);

/* deletion */
int avl_delete(Tnode *root, int key);


#endif
