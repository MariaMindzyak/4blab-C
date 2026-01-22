#include "dialog.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int getInt(int *a){
    int n;
    do{
        n = scanf("%d", a);
        if(n<0){
            return 0;
        }
        if(n==0){
            printf("%s\n", "Error! Repeat, please");
            scanf("%*[^\n]");
            scanf("%*c");

        }
    }while(n==0);
    return 1;
}

char *getStr(){
    int flag = 1, len = 0;
    char *input = NULL;
    while (flag > 0){
        char *buff = malloc(200 * sizeof(char));
        flag = scanf("%199[^\n]", buff);
        if (flag == EOF) {
            input = NULL;
        } else if (flag == 0) {
            scanf("%*c");
        } else {
            int buffLen = strlen(buff);
            input = realloc(input, (len + buffLen) * sizeof(char));
            for (int i = 0; i < buffLen; i++) {
                input[len + i] = buff[i];
            }
            len += buffLen;
        }
        free(buff);
    }
    if (flag != - 1) {
        input = realloc(input, (len + 1) * sizeof(char));
        input[len] = '\0';
    }
    return input;
}

int dialog(const char *msgs[], int N) {
    char *errmsg = "";
    int rc;
    int i, n;
    do {
        puts(errmsg);
        errmsg = "You're wrong. Repeat, please!\n";
        for (i = 0; i < N; i++) {
            puts(msgs[i]);
        }
        puts("Make your choice: ");
        n = getInt(&rc);
        if (n == 0) rc = 0;

    } while (rc < 0 || rc >= N);
    return rc;
}

int D_Add(Tree* tree) {
    int k, n, rc;
    char *info = NULL;
    printf("%s", "Enter key --> ");
    n = getInt(&k);
    scanf("%*c");
    if (n == 0) {
        printf("%s\n", Error_names[ERR_INPUT]);
        return 0;
    }
    printf("%s", "Enter info --> ");
    info = getStr();

    if (info == NULL) {
        printf("%s\n", Error_names[ERR_INPUT]);
        return 0;
    }
    rc = add(tree, k, info);
    if (rc == COPY_KEY) printf("ERROR COPY KEY");
    else show_tree(*tree);
    free(info);
    return 1;
}

int D_find(Tree* tree){
    int k, n;
    printf("Enter key --> ");
    n = getInt(&k);
    Node* ptr = find_by_key(tree, k);
    if (ptr == NULL){
        printf("ERROR NOT FOUND");
        return 1;
    }

    show_node(ptr);
    return 1;
}

int D_delete(Tree* tree){
    int k, rc, n;
    printf("%s", "Enter key --> ");
    n = getInt(&k);
    rc = delete(tree, k);
    if(rc == NOT_FOUND){
        printf("ERROR NOT FOUND");
        return 1;
    }
    show_tree(*tree);
    return 1;
}

int D_find_special(Tree* tree){
    int k, rc, n;
    printf("%s", "Enter key --> ");
    n = getInt(&k);
    Node* par;
    Node* ptr = find_by_key(tree, k);
    if (ptr != NULL){
        printf("ERROR THE NODE IS IN THE TREE\n");
        show_node(ptr);
        return 1;
    }
    Node** array = find_special(tree, k);
    for (int i = 0; i <= 1; i++){
        if (array[i] != NULL) {
            show_node(array[i]);
        }
    }
    free(array);
    return 1;
}

int D_traversal(Tree* tree){
    int k1, k2, rc, n;
    printf("%s", "Enter the beginning or the range --> ");
    n = getInt(&k1);
    printf("%s", "Enter the ending or the range --> ");
    n = getInt(&k2);
    rc = traversal(tree, k1, k2);
    return 1;
}

int D_timing(){
    Tree tree = init_tree();
    int n = 10, key[1000], k, cnt = 10, i, m, len = 0, j = 2;
    clock_t first, last;
    srand(time(NULL));
    while(n-- > 0){
        for (i = 0; i < 1000; i++){
            key[i] = rand() * rand();
        }
        int h = height(tree.root);
        while(h < cnt){
            k = rand()*rand();
            add(&tree, k, NULL);
            h = height(tree.root);
        }
        m = 0;
        first = clock();
        for (i = 0; i < 1000; ++i){
            if (find_by_key(&tree, key[i])) ++m;
        }
        last = clock();
        printf("%d items was found \n", m);
        printf("test #%d, height tree = %d, time = %f\n", 10 - n, h, ((double)(last - first)/CLOCKS_PER_SEC));
        cnt = cnt + 5;
        j++;
    }
    free_tree(&tree);
    return 1;
}

int D_show(Tree* tree){
    show_tree(*tree);
    return 1;
}
