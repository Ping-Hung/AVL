# AVL
Height Balanced Binary Search Tree which ensures (almost) identical height of the left and right
subtree. This ensures average (amortized?) searching/insertion/deletion cost (time complexity) of
$O(\log n)$

# Task List: do them top to bottom sequentially
- [x] main function, interpret the flag options
- [ ] evaluate tree config (`-e`): all
- [ ] build tree (`-b`): insertion
- [ ] dedicated tear-down function (optional)

# Options
## Building Height-Balanced BST: `-b`
* input: binary infile: `<key><operation>` := `sizeof(int)+sizeof(char)`
* output: HBT living on the heap

## Evaluating Built BST: `-e`
* input: binary infile: `<key><operation>` := `sizeof(int)+sizeof(char)`
* output: HBT living on the heap

# Inspiration
Purdue ECE36800: PA4
