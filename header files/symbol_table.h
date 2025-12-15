#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX 81 
typedef struct symbol_table {
    char symbol[MAX];
    int address; /*adress of the sybcol*/
    int dataorstring; /*0 = string | 1 = data | 2 = undefined | 3 = distance*/
    struct symbol_table *Next;
} symbol_table;
symbol_table* create_symbol_table( char *symbol, int address, int dataorstring);
void add_to_list(symbol_table **head, symbol_table *newNode);
int symbol_exists(symbol_table *head,  char *name); 
symbol_table* get_symbol(symbol_table *head,  char *name); 
void free_symbol_table(symbol_table *head); 
#endif
