#ifndef CODE_TABLE_H
#define CODE_TABLE_H


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX 81 
typedef struct code_table {
    int bword[24];
    char symbol[MAX]; 
    int address; 
    int dataORstring; /*0 = string | 1 = data | 2 = undefined*/
    struct code_table *Next;
} code_table;
code_table* search_by_address(code_table *head, int address); 
code_table* create_code_table(int address, char* symbol, int dataORstring); 
void free_code_table(code_table *head); 
void add_to_code_table_list(code_table **head, code_table *new_node); 
void edit_bword(int num, int binary_array[], int start, int end); 
int is_bword_empty(int binary_array[]); 
int is_bword_extern(int binary_array[]);
#endif
