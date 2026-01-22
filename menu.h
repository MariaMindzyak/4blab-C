#ifndef LAB4B_MENU_H
#define LAB4B_MENU_H

#include <stdio.h>
#include "dialog.h"

const char *msgs[] = {
        "0.Quit",
        "1.Add",
        "2.Find",
        "3.Find special",
        "4.Delete",
        "5.Traversal",
        "6.Show",
        "7.Timing"
};

int (*fptr[])(Tree *) = {
        NULL,
        D_Add,
        D_find,
        D_find_special,
        D_delete,
        D_traversal,
        D_show,
        D_timing
};

int N = sizeof(msgs) / sizeof(msgs[1]);

#endif //LAB4B_MENU_H
