#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "include/hbt.h"

static void usage(char *prog_name) 
{
    fprintf(stdout, "%s -[b|e] infile outfile\n", prog_name);
}
static void eval_print_status(int op, int bst, int hbt) 
{
    fprintf(stdout, "%d,%d,%d\n", op, bst, hbt);
}

int main(int argc, char *argv[])
{
    FILE *fp;
    int op_err = 0;
    int is_bst = -1, is_height_balanced = -1;
    Tnode *root = NULL;
    if (argc != 3 && argc != 4) {
        usage(argv[0]);
        goto failure;
    } 

    if (strcmp(argv[1], "-b") == 0) {
        /* 1. open infile: binary file; <key><build_instruction> on each line
         * 2. build BST according to infile instructions
         * 3. print BST constructed to outfile (binary file): pre-order traversal
         */
        fp = fopen(argv[2], "rb");
#ifdef DEBUG
        int key;
        char instr;
        while (fread(&key, sizeof(key), 1, fp) == 1 &&
               fread(&instr, sizeof(instr), 1, fp)) {
            fprintf(stdout, "%d %c\n", key, instr);
        } 
        fclose(fp);
        return EXIT_SUCCESS;
#endif
        avl_create(fp, &root);
        fclose(fp);

        fp = fopen(argv[3], "wb");
        avl_print(root, fp);
        fclose(fp);
        avl_destroy(&root);
    } else if (strcmp(argv[1], "-e") == 0) {
        /* 1. open infile: another binary file
         * 2. read and decide if this is a valid BST
         * 3. print status to stdout 
         */

        fp = fopen(argv[2], "rb");

        fclose(fp);
        eval_print_status(op_err, is_bst, is_height_balanced);
    } else {
        /* wrong usage format */
        usage(argv[0]);
        goto failure;
    }

    return EXIT_SUCCESS;
failure:
    return EXIT_FAILURE;
}
