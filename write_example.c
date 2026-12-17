#include <stdio.h>
#include <stdlib.h>


int main(void)
{
    int keys[] = {-1, -2, -3};
    char instructions[] = {'i', 'i', 'i'};
    FILE *f = fopen("ops.b", "wb");
    for (int i = 0; i < sizeof(keys) / sizeof(*keys); i++) {
        fwrite(keys + i, sizeof(*keys), 1, f);
        fwrite(instructions + i, sizeof(*instructions), 1, f);
    }
    fclose(f);
    return EXIT_SUCCESS;
}
