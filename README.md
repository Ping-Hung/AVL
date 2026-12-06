# AVL
Height Balanced Binary Search Tree which ensures (almost) identical height of the left and right
subtree. This ensures average (amortized?) searching/insertion/deletion cost (time complexity) of
$O(\log n)$

# Task List: do them top to bottom sequentially
- [x] main function, interpret the flag options
- [ ] evaluate tree config (`-e`): all
- [ ] build tree (`-b`): insertion
- [ ] dedicated tear-down function (optional)

# Side Notes:
* examples/ops[\d+].b are binary files: they are stored in **little endian order** (least
  significant byte first) on my computer (X86)
* python will convert a hex string into **unsigned** representation in base 10.
    * to convert this to ***signed*** values, just do $h - 2^{\text{width}}$, where $h$ is the hex
      string.

# Options
## Building Height-Balanced BST: `-b`
* input: binary infile: `<key><operation>` := `sizeof(int)+sizeof(char)`
* output: HBT living on the heap

## Evaluating Built BST: `-e`
* input: binary infile: `<key><operation>` := `sizeof(int)+sizeof(char)`
* output: HBT living on the heap

# Inspiration
Purdue ECE36800: PA4
