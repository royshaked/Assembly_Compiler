#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "symbol_table.h"
#define MAX 81 



/**
 * Creates a new symbol table node.
 * and initializes the next pointer to NULL.
 */
symbol_table* create_symbol_table( char *symbol, int address, int dataorstring) {
    symbol_table *newNode = (symbol_table*)malloc(sizeof(symbol_table));
    if (!newNode) {
        printf("Memory allocation failed in create_symbol_table!\n");
        return NULL;
    }
    strncpy(newNode->symbol, symbol, MAX);
    newNode->symbol[MAX - 1] = '\0'; 
    newNode->address = address;
    newNode->dataorstring = dataorstring;
    newNode->Next = NULL;
    return newNode;
}

/**
 * Adds a new node to the end of the symbol table linked list.
 * If the list is empty, the new node becomes the head.
 */
void add_to_list(symbol_table **head, symbol_table *newNode) {
    if (!newNode) return;
    
    if (*head == NULL) {
        *head = newNode;
    } else {
        symbol_table *temp = *head;
        while (temp->Next != NULL) {
            temp = temp->Next;
        }
        temp->Next = newNode;
    }
}

/**
 * Checks if a symbol with the given name already exists in the symbol table.
 * Returns 1 if the symbol exists, 0 otherwise.
 * Prints an error message if the symbol exists.
 */
int symbol_exists(symbol_table *head,  char *name) {
    symbol_table *temp = head;
    while (temp != NULL) {
        if (strcmp(temp->symbol, name) == 0) {
            printf("ERROR: symbol is already exsist\n"); 
            return 1; 
        }
        temp = temp->Next;
    }
    return 0; 
}

/**
 * Retrieves a symbol table node with the given name and a non-entry (-1) address.s
 * Returns the node if found, or NULL if not found.
 */
symbol_table* get_symbol(symbol_table *head,  char *name) {
    symbol_table *temp = head;
    while (temp != NULL) {
        if (strcmp(temp->symbol, name) == 0 && temp->address != -1) { 
            return temp; 
        }
        temp = temp->Next;
    }
    return NULL; 
}

/**
 * Frees all memory allocated for the symbol table linked list.
 * Traverses the list, freeing each node.
 */
void free_symbol_table(symbol_table *head) {
    symbol_table *temp;
    while (head) {
        temp = head;
        head = head->Next;
        free(temp);
    }
}
