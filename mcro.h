#include <stdio.h>
#include "data_structure.h"
int is_legal_mcro_name(char mcro_name[]); 
int insert_to_mcro(char str[], FILE *fp, Node **mcro, int index, char *file);
int mcro_search(char *file, Node **mcro);
char *create_am_file(char *source_filename, Node *mcro_head);
