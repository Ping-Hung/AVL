#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "include/hbt.h"

static void usage(char *prog_name) 
{
    fprintf(stdout, "usage: %s -[b|e] infile outfile\n", prog_name);
}
static void eval_print_status(int infile_valid, int bst, int hbt) 
{
    fprintf(stdout, "%d,%d,%d\n", infile_valid, bst, hbt);
}

int main(int argc, char *argv[])
{
    FILE *fp;
    int infile_valid = 0;   /* -1: cannot open; 0: can open but wrong format; 1: no problem */
    int is_bst = -1, is_height_balanced = -1; /* -1 is sentinel value, they can only be 0: false; or 1: true */
    Tnode *root = NULL;
    if (argc != 3 && argc != 4) {
        usage(argv[0]);
        return EXIT_FAILURE;
    } 

    if (strcmp(argv[1], "-b") == 0) {
        /* 1. open infile: binary file; <key><build_instruction> on each line
         * 2. build BST according to infile instructions
         * 3. print BST constructed to outfile (binary file): pre-order traversal
         */
        fp = fopen(argv[2], "rb");
        switch (avl_create(fp, &root)) {
        case -1:
            return EXIT_FAILURE;
        case 0:
            log_err(__func__, "abnormal tree-build");
            break;
        default:
            break;
        }
        fclose(fp);

        fp = fopen(argv[3], "wb");
        avl_print(root, fp);
        fclose(fp);
        avl_destroy(&root);
    } else if (strcmp(argv[1], "-e") == 0) {
        fp = fopen(argv[2], "rb");
        if (fp) {
            infile_valid = 1;
            is_bst = evaluate_BST(root);
            is_height_balanced = evaluate_height_balance(root);
        } else {
            infile_valid = 0;
            log_err(__func__, "cannot open infile");
            fprintf(stderr, "infile = %s\n", argv[2]);
            eval_print_status(infile_valid, is_bst, is_height_balanced);
            return EXIT_FAILURE;
        }
        fclose(fp);
        eval_print_status(infile_valid, is_bst, is_height_balanced);
    } else {
        /* wrong usage format */
        usage(argv[0]);
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
