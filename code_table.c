#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX 81 
#include "code_table.h"

/**
 * Searches for a code table node with the given address.
 * Traverses the linked list and returns the node if found, or NULL otherwise.
 */
code_table* search_by_address(code_table *head, int address) {
    while (head != NULL) {
        if (head->address == address) {
            return head;
        }
        head = head->Next;
    }
    return NULL;
}

/**
 * Creates a new code table node.
 * Allocates memory, initializes the bword array to 0, sets the address, copies the symbol,
 * sets the data/string flag, and initializes the next pointer to NULL.
 * Returns the new node or NULL if memory allocation fails.
 */
code_table* create_code_table(int address, char* symbol, int dataORstring) {
    code_table *new_node = (code_table*)malloc(sizeof(code_table));
    if (!new_node) {
        printf("Memory allocation failed\n");
        return NULL;
    }

    /* Initialize arrays with 0 */
    memset(new_node->bword, 0, sizeof(new_node->bword));
    new_node->address = address;
    strncpy(new_node->symbol, symbol, MAX - 1);
    new_node->symbol[MAX - 1] = '\0'; 
    new_node->dataORstring = dataORstring;
    new_node->Next = NULL;

    return new_node;
}

/**
 * Frees all memory allocated for the code table linked list.
 * Traverses the list, freeing each node.
 */
void free_code_table(code_table *head) {
    code_table *temp;
    while (head) {
        temp = head;
        head = head->Next;
        free(temp);
    }
}

/**
 * Adds a new node to the end of the code table linked list.
 * If the list is empty, the new node becomes the head.
 * Otherwise, it traverses the list to the end and appends the new node.
 */
void add_to_code_table_list(code_table **head, code_table *new_node) {
    if (!new_node) return;

    if (*head == NULL) {
        *head = new_node;  /* If the list is empty, set head to new node */
    } else {
        code_table *temp = *head;
        while (temp->Next) {
            temp = temp->Next;
        }
        temp->Next = new_node;  /* Append to the last node */
    }
}

/**
 * Edits a portion of the binary array with the given number.
 * Writes the bits of the number into the array from start to end.
 */
void edit_bword(int num, int binary_array[], int start, int end) {
    int i;
    for (i = start; i <= end; i++) {
        binary_array[i] = num & 1;  
        num >>= 1;  
    }
}

/**
 * Checks if the binary word array is empty (all bits are 0).
 * Returns 1 if empty, 0 otherwise.
 */
int is_bword_empty(int binary_array[]) {
    int i;
    for (i = 0; i < 24; i++) {
        if (binary_array[i] == 1) return 0;  
    }
    return 1; 
}

/**
 * Checks if the binary word array represents an external symbol (first bit is 1, rest are 0).
 * Returns 1 if external, 0 otherwise.
 */
int is_bword_extern(int binary_array[]) {
    int i;
    if (binary_array[0] != 1)
    {
        return 0; 
    }
    for (i = 1; i < 24; i++) {
        if (binary_array[i] == 1) return 0;  
    }
    return 1; 
}
