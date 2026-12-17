# Repository Guidelines

## Project Structure

`pa4.c` parses command-line arguments and handles binary files. Implement AVL operations and preorder serialization in `src/hbt.c`. Keep the public API and `Tnode` definition in `include/hbt.h`. Tree evaluation belongs in `src/evaluate.c` and `include/evaluate.h`.

The Makefile compiles every `src/*.c` file into `pa4`. Keep standalone programs such as `write_example.c` outside `src/` to avoid linking multiple `main` functions.

## Build and Development

- Run `make` to build `pa4` with GCC, C99, debug symbols, and warnings treated as errors.
- Run `make -B` after header edits. The Makefile tracks only C source dependencies.
- Run `make clean` to remove the executable.

## Coding Style

Follow `.editorconfig` with four spaces, UTF-8, and LF endings. Align `case` labels with `switch` and indent their bodies. Put function opening braces on a new line and control-flow braces on the same line. Use snake_case for functions and variables, the `avl_` prefix for public tree operations, and uppercase names for macros. Keep private helpers `static`.

Preserve the balance convention in `include/hbt.h`. Subtract the right subtree height from the left subtree height. After rebalancing, each node’s balance must be −1, 0, or 1.

## Testing

There is no automated test target or coverage threshold. Use the binary fixtures in `examples/` and their matching `.txt` files for manual checks.

- `./pa4 -b examples/ops0.b /tmp/avl-tree.b` currently prints operations and exits before writing the tree because `pa4.c` defines `DEBUG`.
- `./pa4 -e examples/tree0.b` currently prints placeholder values. Repeat with `examples/invalidtree0.b` when implementing validation.

For rotation changes, test all four insertion patterns and check both key ordering and node balances. Add regression fixtures as matching `opsN` and `treeN` pairs using an unused number.

## Commits and Pull Requests

Recent commits use short, informal summaries and often flag unfinished work. Name the operation changed and mention known limitations. In pull requests, describe the behavior change, link relevant issues, and include the commands run with expected and observed results.
