#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "mcro.h"
#include "code_table.h"
#include "symbol_table.h"
#include "second_trans.h"
#include "first_trans.h"
int main(int argc, char *argv[])
{
       /*create a node for the mcro*/
    Node *mcro_head = NULL;
    /*create an am file for the after mcro*/
    char *am_file = NULL;  
    while (--argc > 0)
    {
        /*execute the mcro function and if mcro passerd it will execute the first trans*/
        am_file = create_am_file(argv[argc], mcro_head); 
        free_list(mcro_head); 
        if (am_file != NULL)
        {
            /*execute the first trans and if it passed it will execute the second pass followed by .ob, .ext , .ent files*/
            first_trans(am_file);
        
        } 
        free(am_file); 
        
    }
    return 0;
}

