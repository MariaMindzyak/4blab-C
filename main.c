#include <stdio.h>
#include "tree.h"
#include "menu.h"

int main() {
    Tree tree = init_tree();
    import_tree("input.txt", &tree);
    int rc;
    while (rc = dialog(msgs, N)) {
        if (!fptr[rc](&tree)) break;
    }
    show_tree(tree);
    free_tree(&tree);
    return 1;
}
