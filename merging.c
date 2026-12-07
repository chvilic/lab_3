#include <stdio.h>
#include <stdlib.h>
#include "utils.h"

OBJ* reverse_stack(OBJ* top) {
    OBJ* res = NULL;
    while (top) {
        res = push(res, top->data);
        top = pop(top);
    }
    return res;
}

OBJ* merge(OBJ* one, OBJ* two) {
    OBJ* res = NULL;
    while (one && two) {
        if (one->data <= two->data) {
            res = push(res, one->data);
            one = pop(one);
        } else {
            res = push(res, two->data);
            two = pop(two);
        }
    }
    while (one) {
        res = push(res, one->data);
        one = pop(one);
    }
    while (two) {
        res = push(res, two->data);
        two = pop(two);
    }
    return reverse_stack(res);
}

OBJ* split_and_merge(OBJ* top) {
    int n = stack_len(&top);
    if (n <= 1) return top;

    int N = n / 2;
    OBJ* A = NULL;
    OBJ* B = NULL;

    for (int i = 0; i < n; i++) {
        if (top == NULL) break;

        if (i < N) 
            A = push(A, top->data);
        else 
            B = push(B, top->data);
            
        top = pop(top);
    }

    A = split_and_merge(A);
    B = split_and_merge(B);
    
    return merge(A, B);
}