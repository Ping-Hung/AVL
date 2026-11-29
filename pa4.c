#include <stdio.h>
#include <stdlib.h>
#include "include/hbt.h"

int main(void)
{
    printf("0x%x\n", (1U << 29) - 1);
    printf("0x%x\n", (1 << 29) - 1);
    printf("Tnode size: %ld\n", sizeof(Tnode));

    return EXIT_SUCCESS;
}

