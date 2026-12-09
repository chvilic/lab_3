#include <stdio.h>
#include <stdlib.h>
#include "utils.h"

#include <stdio.h>
#include <stdlib.h>
#include "utils.h"

OBJ* sort_direct_connection(OBJ* top) {
    OBJ* sort = NULL;
    while (top) {
        int x = pop(&top);
        OBJ* time = NULL;
        while (sort && sort->data < x) {
            time = push(time, pop(&sort));
        }
        sort = push(sort, x);
        while (time) {
            sort = push(sort, pop(&time));
        }
    }
    return sort;
}
