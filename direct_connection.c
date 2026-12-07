#include <stdio.h>
#include <stdlib.h>
#include "utils.h"

#include <stdio.h>
#include <stdlib.h>
#include "utils.h"

OBJ* sort_direct_connection(OBJ* top) {
    OBJ* sort = NULL;
    while (top) {
        int x = top->data;
        top = pop(top); 
        OBJ* time = NULL;
        while (sort && sort->data < x) {
            time = push(time, sort->data);
            sort = pop(sort);
        }
        sort = push(sort, x);
        while (time) {
            sort = push(sort, time->data);
            time = pop(time);
        }
    }
    return sort;
}