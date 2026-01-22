#ifndef LAB4B_TREE_H
#define LAB4B_TREE_H

#define EList NULL

#include <stdio.h>

enum Errors{
    OK = 1,
    NOT_FOUND = 0,
    COPY_KEY = 2
};

enum Colours{
    RED = 0,
    BLACK = 1
};

typedef struct Node{
    int color;
    int key;
    struct Node* left;
    struct Node* right;
    struct Node* par;
    char* info;
}Node;

typedef struct Tree{
    Node* root;
}Tree;

Tree init_tree();

char *freadline(FILE *file);

int import_tree(const char* filename, Tree* tree);

Node* find_node(Tree* tree, int key); // поиск при вставке эл-та

int add(Tree* tree, int key, char* info);

int insert_fixup(Tree* tree, Node* node); // правка после вставки нового эл-та

int left_rotate(Tree* tree, Node* node);

int right_rotate(Tree* tree, Node* node);

Node* find_by_key(Tree* tree, int key);

Node* find_next(Tree* tree, Node* ptr, Node* par);

int find_min(Tree* tree);

int find_max(Tree* tree);

Node* find_prev(Tree* tree, Node* ptr);

int node_child(Node* ptr);

int traversal(Tree* tree, int key1, int key2);

Node** find_special(Tree* tree, int key);

int delete(Tree* tree, int key);

int delete_fixup(Tree* tree, Node* node);

int show_tree(Tree tree);

void show(Node* ptr);

int show_node(Node* ptr);

void free_node(Node* node);

void free_tree(Tree* tree);

int max(int c1, int c2);

int height(Node* root);

#endif //LAB4B_TREE_H
