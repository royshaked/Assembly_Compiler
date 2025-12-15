#ifndef SECOND_TRANS_H
#define SECOND_TRANS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX 81 
#define A 4 
#define R 2 
#define E 1 
#include "code_table.h"
#include "symbol_table.h"
#include "first_trans.h"
int second_trans(char file_line[], symbol_table **symbol_list, code_table **code_list);
#endif
