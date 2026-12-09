#include <stdio.h>
#include <stdlib.h>
#include "utils.h"



OBJ* merge(OBJ* one, OBJ* two) {
    OBJ* res = NULL;
    while (one && two) {
        if (one->data <= two->data) {
            res = push(res, pop(&one));
        } else {
            res = push(res, pop(&two));
        }
    }
    while (one) {
        res = push(res, pop(&one));
    }
    while (two) {
        res = push(res, pop(&two));
    }
    OBJ* res1 = NULL;
    while (res) {
        res1 = push(res1, pop(&res));
    }
    return res1;
}

OBJ* split_and_merge(OBJ* top) {
    if (top == NULL || top->next == NULL) return top;

    OBJ* first = NULL;
    OBJ* second = NULL;
    while (top != NULL) {
        first = push(first, pop(&top));

        if (top == NULL) break;
        second = push(second, pop(&top));
    }

    first = split_and_merge(first);
    second = split_and_merge(second);
    return merge(first, second);
}
