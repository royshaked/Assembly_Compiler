#ifndef DATA_STRUCTURE_H  
#define DATA_STRUCTURE_H

#include <stdio.h>  
#include <stdlib.h>

typedef struct Node {
    char *id;
    char *content;
    int line_index;
    struct Node *Next;
} Node;
char *my_strdup(char *s);
Node *create_Node(char *id, char *content, int line_index);  
void printNodes(Node *mcro); 
void add_to_node(Node **head, Node *new_node);
void free_list(Node *head);

#endif
