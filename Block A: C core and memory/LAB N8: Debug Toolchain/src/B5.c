#include <stdlib.h>

struct Node {
    struct Node *next;
    int val;
};

void create_leaks(void) {
    // 1. Allocate the head node (will become the DIRECT / "definitely lost" leak)
    struct Node *first = malloc(sizeof(struct Node));
    if (!first) return;
    first->val = 10;

    // 2. Allocate the second node and attach it (will become the INDIRECT / "indirectly lost" leak)
    first->next = malloc(sizeof(struct Node));
    if (!first->next) {
        free(first);
        return;
    }
    first->next->val = 20;
    first->next->next = NULL;

    // 3. Overwrite the only root pointer without freeing either node
    first = NULL; 
}

int main(void) {
    create_leaks();
    return 0;
}
