#ifndef FIRST_TRANS_H
#define FIRST_TRANS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "second_trans.h"
#include "symbol_table.h"
#include "code_table.h"
int is_line_too_long(char file_line[]); 
int func_value_check(char dec_after_label[]); 
int ascii_to_int(char file_line[], int *index); 
int function_operand_check(int func_value, int *IC, code_table **code_list, char file_line[], int *index); 
int function_check(char file_line[], code_table **code_list, int *IC, int *DC, int *index); 
int Data_String_check(char file_line[], symbol_table **symbol_list, code_table **code_list, int *IC, int *DC, int *index);
int Symbol_check(char file_line[], symbol_table **symbol_list, int *IC, code_table **code_list, int *index); 
void print_code_table(code_table *head);
void create_ob_file(code_table *head, char *source_filename);  
void print_symbol_table(symbol_table *head); 
void create_ext_file(code_table *head, char *source_filename);
void create_ent_file(symbol_table *head, char *source_filename);
int first_trans(char *am_file); 
#endif

