#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "tree.h"

Tree init_tree(){
    Tree tree;
    tree.root = NULL;
    return tree;
}

char *freadline(FILE *file) {
    char *ptr = (char *)malloc(1);
    char buf[81];
    int n, len = 0;
    *ptr = '\0';
    do {
        n = fscanf(file, "%80[^\n]", buf);
        if (n < 0) {
            free(ptr);
            ptr = NULL;
            continue;
        } else if (n == 0) {
            fscanf(file, "%*c");
        } else {
            len += strlen(buf);
            ptr = (char *)realloc(ptr, len + 1);
            strcat(ptr, buf);
        }
    } while (n > 0);
    return ptr;
}

int import_tree(const char* filename, Tree* tree){
    FILE* file = fopen(filename, "r");
    if (!file) perror("fopen");
    if (file == NULL) {
        printf("Cannot read file\n");
        return 1;
    }
    char* str_key = freadline(file);
    while(str_key != NULL){
        int key = atoi(str_key);
        char* info = freadline(file);
        add(tree, key, info);
        str_key = freadline(file);
    }
    return 1;
}

Node* find_node(Tree* tree, int key){
    Node* ptr = tree->root;
    Node* par = NULL;
    while (ptr != NULL){
        par = ptr;
        if(key < ptr->key) {
            ptr = ptr->left;
        }

        else if (key == ptr->key){
            return NULL;
        }

        else {
            ptr = ptr->right;
        }
    }
    return par;
}

int add(Tree* tree, int key, char* info){
    //Node *par;
    Node *new_node = (Node *) calloc(1, sizeof(Node));
    new_node->key = key;
    if (info != NULL) new_node->info = strdup(info);
    new_node->color = RED;
    if (tree->root == NULL) {
        tree->root = new_node;
        return OK;
    }
    Node *ptr = find_node(tree, key);
    if (ptr == NULL) return COPY_KEY;
    if (key > ptr->key){
        ptr->right = new_node;
        ptr->right->par = ptr;
        insert_fixup(tree, ptr->right);
    }
    else if (key < ptr->key){
        ptr->left = new_node;
        ptr->left->par = ptr;
        insert_fixup(tree, ptr->left);
    }
    return OK;
}

int insert_fixup(Tree* tree, Node* node){
    while(node->par != NULL && node->par->color == RED){
        Node* par = node->par;
        if (par->par == NULL){
            tree->root->color = BLACK;
            return OK;
        }
        Node* grand_par = par->par;
        if (par == grand_par->left){
            Node* uncle = grand_par->right;
            if (uncle != NULL && uncle->color == RED){
                par->color = BLACK;
                uncle->color = BLACK;
                grand_par->color = RED;
                node = grand_par;
                continue;
            }

            else if (node == par->right){
                node = par;
                left_rotate(tree, node);
                par = node->par;
            }
            par->color = BLACK;
            grand_par->color = RED;
            right_rotate(tree, grand_par);
        }

        else{
            Node* uncle = grand_par->left;
            if (uncle != NULL && uncle->color == RED){
                par->color = BLACK;
                uncle->color = BLACK;
                grand_par->color = RED;
                node = grand_par;
                continue;
            }

            else if (node == par->left){
                node = par;
                right_rotate(tree, node);
                par = node->par;
            }
            par->color = BLACK;
            grand_par->color = RED;
            left_rotate(tree, grand_par);
        }
    }
    tree->root->color = BLACK;
}

int left_rotate(Tree* tree, Node* node){
    Node* right = node->right;
    Node* par = node->par;
    node->right = right->left;
    if (right->left != EList) right->left->par = node;
    right->par = par;
    if (par == EList) tree->root = right;
    else{
        if (par->left == node) par->left = right;
        else par->right = right;
    }
    right->left = node;
    node->par = right;
    return 1;
}

int right_rotate(Tree* tree, Node* node){
    Node* left = node->left;
    Node* par = node->par;
    node->left = left->right;
    //else node->left = NULL;
    if (left->right != EList) left->right->par = node;
    left->par = par;
    if (par == EList) tree->root = left;
    else{
        if (par->left == node) par->left = left;
        else par->right = left;
    }
    left->right = node;
    node->par = left;
    return 1;
}

Node* find_by_key(Tree* tree, int key){
    Node* ptr = tree->root;
    while(ptr != NULL){
        if(ptr->key < key) {
            ptr = ptr->right;
        }
        else if(ptr->key > key) {
            ptr = ptr->left;
        }
        if (ptr == NULL || ptr->key == key) break;
    }
    return ptr;
}

int traversal(Tree* tree, int key1, int key2){
    Node* ptr = find_by_key(tree, key2);
    while (ptr != NULL && ptr->key >= key1){
        show_node(ptr);
        ptr = find_next(tree, ptr, ptr->par);
    }
    return 1;
}

Node* find_next(Tree* tree, Node* ptr, Node* par){
    if (ptr->left != NULL){
        ptr = ptr->left;
        while(ptr->right != NULL){
            ptr = ptr->right;
        }
        return ptr;
    }

    if (ptr->key == find_min(tree)) {
        ptr = NULL;
        return ptr;
    }

    while((par != NULL) && (ptr == par->left)){
        ptr = par;
        par = par->par;
    }
    ptr = par;
    return ptr;
}

int find_min(Tree* tree){
    Node* ptr = tree->root;
    while(ptr->left != NULL) ptr = ptr->left;
    return ptr->key;
}

int find_max(Tree* tree){
    Node* ptr = tree->root;
    while(ptr->right != NULL) ptr = ptr->right;
    return ptr->key;
}

Node* find_prev(Tree* tree, Node* ptr){
    if (ptr->right != NULL) {
        ptr = ptr->right;
        while (ptr->left != NULL){
            ptr = ptr->left;
        }
        return ptr;
    }
    else if (ptr->key == find_max(tree)){
        ptr = NULL;
        return ptr;
    }
    else if (ptr->key < ptr->par->key) {
        ptr = ptr->par;
        return ptr;
    }
    else{
        ptr = ptr->par->par;
        return ptr;
    }
}

Node** find_special(Tree* tree, int key){
    Node** array = (Node**) calloc(2, sizeof(Node*));
    Node* ptr = tree->root;
    int min = find_min(tree);
    int max = find_max(tree);
    if (key < min){
        array[0] = find_by_key(tree, min);
    }
    else if (key > max){
        array[0] = find_by_key(tree, max);
    }

    else {
        Node* next = find_next(tree, ptr, ptr->par);
        Node* prev = find_prev(tree, ptr);
        while (next != NULL && ptr->key > key && next->key > key) {
            ptr = next;
            next = find_next(tree, next, next->par);
        }
        while (prev != NULL && ptr->key < key && prev->key < key) {
            ptr = prev;
            prev = find_prev(tree, prev);
        }
        if(key < tree->root->key){
            if ((ptr->key - key) > (key - next->key)) array[0] = find_by_key(tree, next->key);
            else if ((ptr->key - key) < (key - next->key)) array[0] = find_by_key(tree, ptr->key);
            else if ((ptr->key - key) == (key - next->key)){
                array[0] = find_by_key(tree, next->key);
                array[1] = find_by_key(tree, ptr->key);

            }
        }
        if(key > tree->root->key){
            if ((prev->key - key) > (key - ptr->key)) array[0] = find_by_key(tree, ptr->key);
            else if ((prev->key - key) < (key - ptr->key)) array[0] = find_by_key(tree, prev->key);
            else if ((prev->key - key) == (key - ptr->key)){
                array[0] = find_by_key(tree, ptr->key);
                array[1] = find_by_key(tree, prev->key);
            }
        }
    }
    return array;
}

int node_child(Node* ptr){
    int n = 0;
    if(ptr->left == NULL && ptr->right == NULL) n = 0;
    else if(ptr->left != NULL && ptr->right == NULL) n = 1;
    else if(ptr->left == NULL && ptr->right != NULL) n = 1;
    else if(ptr->left != NULL && ptr->right != NULL) n = 2;
    return n;
}

int delete(Tree* tree, int key) {
    int flag_root = 0;
    Node *ptr = find_by_key(tree, key);
    if (ptr == NULL) return NOT_FOUND;
    if (ptr == tree->root) flag_root = 1;
    if (node_child(ptr) == 0) {
        if (flag_root == 1) {
            tree->root = NULL;
            //return OK;
        }
        else if (ptr->color == RED){
            if (ptr->key > ptr->par->key) ptr->par->right = NULL;
            else if (ptr->key < ptr->par->key) ptr->par->left = NULL;
        }
        else{
            delete_fixup(tree, ptr);
            if (ptr->key > ptr->par->key) ptr->par->right = NULL;
            else if (ptr->key < ptr->par->key) ptr->par->left = NULL;
        }
    }
    else if (node_child(ptr) == 1) {            //рассматриваю случай только с color = black, тк
        if (ptr->right != NULL) {               //в случае с красным узлом такая ситуация невозможна из-за
            int copy_key = ptr->right->key;     //сохранения чёрной высоты в дереве
            char *copy_info = ptr->right->info;
            delete(tree, ptr->right->key);
            ptr->key = copy_key;
            ptr->info = copy_info;
        }
        else {
            int copy_key = ptr->left->key;
            char *copy_info = ptr->left->info;
            delete(tree, ptr->left->key);
            ptr->key = copy_key;
            ptr->info = copy_info;
        }
    }
    else if (node_child(ptr) == 2) {
        Node *min = ptr->right;
        while (min->left != NULL) {
            min = min->left;
        }
        int copy_key = min->key;
        char *copy_info = min->info;
        delete(tree, min->key);
        ptr->key = copy_key;
        ptr->info = copy_info;
        if (flag_root == 1) tree->root = ptr;
    }
    return OK;
}

int delete_fixup(Tree* tree, Node* node){
    Node* par = node->par;
    Node* bro;
    if (node->key < par->key){
        bro = par->right;
    }
    else bro = par->left;
    Node* child_l = bro->left;
    Node* child_r = bro->right;
    if (node->key < par->key){
        if (bro != NULL && bro->color == BLACK){
            if (child_r != NULL && child_r->color == RED){
                bro->color = par->color;
                par->color = BLACK;
                child_r->color = BLACK;
                left_rotate(tree,par);
            }
            else if (child_l != NULL && child_l->color == RED && (child_r == NULL || child_r->color == BLACK)){
                bro->color = RED;
                child_r->color = BLACK;
                right_rotate(tree, bro);
            }
            else if ((child_r == NULL || child_r->color == BLACK) && (child_l == NULL || child_l->color == BLACK)){
                bro->color = RED;
                if (par->color == RED){
                    par->color = BLACK;
                    return 1;
                }
                else delete_fixup(tree, par);
            }

        }
        else if (bro != NULL && bro->color == RED){
            par->color = RED;
            bro->color = BLACK;
            left_rotate(tree, par);
            delete_fixup(tree, par);
        }
    }
    else{
        if (bro != NULL && bro->color == BLACK){
            if (child_l != NULL && child_l->color == RED){
                bro->color = par->color;
                par->color = BLACK;
                child_l->color = BLACK;
                right_rotate(tree,par);
            }
            else if (child_r != NULL && child_r->color == RED && (child_l == NULL || child_l->color == BLACK)){
                bro->color = RED;
                child_r->color = BLACK;
                left_rotate(tree, bro);
            }
            else if ((child_r == NULL || child_r->color == BLACK) && (child_l == NULL || child_l->color == BLACK)){
                bro->color = RED;
                if (par->color == RED){
                    par->color = BLACK;
                    return 1;
                }
                else delete_fixup(tree, par);
            }

        }
        else if (bro != NULL && bro->color == RED){
            par->color = RED;
            bro->color = BLACK;
            right_rotate(tree, par);
            delete_fixup(tree, par);
        }
    }
    return 1;
}

int show_node(Node* ptr){
    if (ptr != NULL && ptr->par != NULL)
        printf("key: %d| info: %s| color: %d| par: %d\n", ptr->key, ptr->info, ptr->color, ptr->par->key);
    else if (ptr != NULL && ptr->par == NULL)
        printf("key: %d| info: %s| color: %d\n", ptr->key, ptr->info, ptr->color);

    return 1;
}

void free_node(Node* node){
    free(node->info);
    if (node->left != NULL) free_node(node->left);
    if (node->right != NULL) free_node(node->right);
    free(node);
}

void free_tree(Tree* tree){
    if (tree->root != NULL) free_node(tree->root);
}

void show(Node* ptr){
    show_node(ptr);
    if (ptr != NULL) {
        show(ptr->left);
        show(ptr->right);
    }
}

int show_tree(Tree tree) {
    show(tree.root);
    return 1;
}

int max(int c1, int c2){
	if(c1 > c2) return c1;
	else if (c2 > c1) return c2;
	return c1;
}

int height(Node* root){
	if (root == NULL) return 0;
	return (1 + max(height(root->left), height(root->right)));
}
