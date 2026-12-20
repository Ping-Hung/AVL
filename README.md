# AVL
Height Balanced Binary Search Tree which ensures (almost) identical height of the left and right
subtree. This ensures average (amortized?) searching/insertion/deletion cost (time complexity) of
$O(\log n)$

# Task List
- [ ] 2 programs A,B: 
    - A does ops.b ⇔  ops.txt --> can use this to generate more examples/tests
    - B does tree.b ⇔  tree.txt
- [ ] evaluate tree config (`-e`): all
- [x] build tree (`-b`): insertion
    - Still need to debug some edge-cases tho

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
