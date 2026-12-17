#include <stdio.h>
#include <stdlib.h>


int main(void)
{
    int keys[] = {-1, -2, -3};
    char instructions[] = {'i', 'i', 'i'};
    printf("0x%x = %d\n", 0xf0000000, (int)0xf0000000);
    printf("0x%x = %d\n", 0xffffffff, (int)0xffffffff);
    printf("0x%x = %d\n", -(1U << 28) - 1, (int)(-(1U << 28) - 1));
    // FILE *f = fopen("ops.b", "wb");
    // for (int i = 0; i < sizeof(keys) / sizeof(*keys); i++) {
    //     fwrite(keys + i, sizeof(*keys), 1, f);
    //     fwrite(instructions + i, sizeof(*instructions), 1, f);
    // }
    // fclose(f);
    return EXIT_SUCCESS;
}
