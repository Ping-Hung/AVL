#ifndef __EVALUATE_H__
#define __EVALUATE_H__
#include "hbt.h"

enum status {
    NORMAL,
    E_NO_TREE,
    /* imbalanced cases */
    E_HEAVY_RIGHT,  
    E_HEAVY_LEFT
};

enum status evaluate_evaluate(Tnode *root);

#endif
