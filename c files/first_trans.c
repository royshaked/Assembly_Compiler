#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "first_trans.h"
#include "second_trans.h"
#include "symbol_table.h"
#include "code_table.h"
#define MAX 81 
#define A 4 
#define R 2 
#define E 1 

/**
 * Checks if a line in the input file exceeds the maximum allowed length.
 * Returns 1 if the line is too long, 0 otherwise.
 */
int is_line_too_long(char file_line[]) {
    int length = 0;
    
    while (file_line[length] != '\0') {
        length++;
        if (length > MAX) {
            return 1; /*Line is too long*/
        }
    }
    
    return 0; /*Line is within the limit*/
}

/**
 * Maps instruction names to their corresponding function values.
 * Returns the function value if the instruction is found, -1 otherwise.
 */
int func_value_check(char dec_after_label[])
{
    if(!strcmp(dec_after_label, "mov"))
        return 0;
    if(!strcmp(dec_after_label, "cmp"))
        return 10;
    if(!strcmp(dec_after_label, "add"))
        return 21;
    if(!strcmp(dec_after_label, "sub"))
        return 22;
    if(!strcmp(dec_after_label, "lea"))
        return 40;
    if(!strcmp(dec_after_label, "clr"))
        return 51;
    if(!strcmp(dec_after_label, "not"))
        return 52;
    if(!strcmp(dec_after_label, "inc"))
        return 53;
    if(!strcmp(dec_after_label, "dec"))
        return 54;
    if(!strcmp(dec_after_label, "jmp"))
        return 91;
    if(!strcmp(dec_after_label, "bne"))
        return 92;
    if(!strcmp(dec_after_label, "jsr"))
        return 93;
    if(!strcmp(dec_after_label, "red"))
        return 120;
    if(!strcmp(dec_after_label, "prn"))
        return 130;
    if(!strcmp(dec_after_label, "rts"))
        return 140;
    if(!strcmp(dec_after_label, "stop"))
        return 150;
    return -1;
} 

/**
 * Converts a string of ASCII digits to an integer.
 * Handles negative numbers.
 * Returns the integer value, or -1 if the string is not a valid number.
 */
int ascii_to_int(char file_line[], int *index)
{
    int number = 0, offset = 1; 
    if (file_line[(*index)] == '-')
    {
        offset = -1; 
        (*index)++; 
    }
    while (isdigit(file_line[(*index)])) {
        number = number * 10 + (file_line[*index] - '0');
        (*index)++;
    } 
    if (isspace(file_line[(*index)]) || file_line[(*index)] == ',' || file_line[(*index)] == '\n' || file_line[(*index)] == '\0')
    {
        return number * offset;
    }
    return -1; 
}

/**
 * Parses and checks the operands of an instruction based on the function value.
 * Updates the code table and instruction counter (IC).
 * Returns 0 on success, 1 on error.
 */
int function_operand_check(int func_value, int *IC, code_table **code_list, char file_line[], int *index)
{
    int i = 0, instant_number, is_IC_change = *IC; 
    code_table *temp_code_list; 
    char symbol[MAX]; 
    while (isspace(file_line[(*index)])) (*index)++; 
    temp_code_list = search_by_address(*code_list, *IC);
    if (func_value == 140 || func_value == 150)
    {
        while (isspace(file_line[(*index)]) && file_line[(*index)] != '\n') (*index)++; 
        if (file_line[(*index) - 1] == '\n')
        {
            edit_bword(A, temp_code_list->bword,0, 2); 
            (*IC)++;
            return 0; 
        }
        printf("ERROR: thoes function cant resice operand"); 
        return 1; 
    }
    if (file_line[(*index)] == '\n')
    {
        printf("ERROR: this function has no operand"); 
        return 1; 
    }
    if (temp_code_list != NULL)
    { 
        edit_bword(A, temp_code_list->bword,0, 2); 
    }
    /*check if the first character is adress*/
    if (file_line[(*index)] == '&')
    {
        if (func_value != 91 && func_value != 92 && func_value != 93) 
        {
            printf("ERROR: this function cannot receive address"); 
            return 1; 
        }
        else 
        {
            edit_bword(2, temp_code_list->bword,11, 12); 
            (*index)++; 
            while (!isspace(file_line[(*index)]) && file_line[(*index)] != '\n' && file_line[*index] != '\0')
            {
                symbol[i++] = file_line[*index];
                (*index)++; 
            } 
            symbol[i] = '\0';
            (*IC)++;
            temp_code_list =  create_code_table(*IC, symbol, 3); 
            (*IC)++;
            add_to_code_table_list(code_list, temp_code_list); 
        }
    }
    /*case the first operand is register*/
    else if ((file_line[(*index)] == 'r' && file_line[(*index) + 1] <= '7' && file_line[(*index) + 1] >= '0') && (isspace(file_line[(*index) + 2]) || file_line[(*index) + 2] == ','))
    {
        if (func_value == 91 || func_value == 92 || func_value == 93 || func_value == 140 || func_value == 150)
        {
            printf("ERROR: this function cannot receive register"); 
            return 1; 
        }
        temp_code_list = search_by_address(*code_list, *IC);
        if (temp_code_list != NULL)
        { 
            if (func_value != 0 && func_value != 10 && func_value != 21 && func_value != 22 && func_value != 40)
            {
                edit_bword(file_line[(*index) + 1] - 48, temp_code_list->bword,8, 10); 
                edit_bword(3, temp_code_list->bword,11, 12); 
            }
            else
            {             
                edit_bword(file_line[(*index) + 1] - 48, temp_code_list->bword,13, 15); 
                edit_bword(3, temp_code_list->bword,16, 17); 
            }
            
        }
    }
    /*check if the first character is #number*/
    else if (file_line[(*index)] == '#')
    {
        (*index)++; 
        instant_number = ascii_to_int(file_line, index);
        if (instant_number == -1)
        {
            printf("ERROR: invalid number"); 
            return 1; 
        }
        (*IC)++; 
        temp_code_list = create_code_table(*IC, "", 1); 
        (*IC)++;
        edit_bword(instant_number, temp_code_list->bword,3, 23); 
        edit_bword(A, temp_code_list->bword,0, 2); 
        add_to_code_table_list(code_list, temp_code_list);
    }
    /*check id the first character is label*/
    else 
    {
        while (file_line[*index] != ' ' && file_line[*index] != ',' && file_line[*index] != '\n' && file_line[*index] != '\r') 
        {
            symbol[i++] = file_line[*index]; 
            (*index)++; 
        } 
        symbol[i] = '\0'; 
        i = 0; 
        if (temp_code_list != NULL)
        { 
            if (func_value != 0 && func_value != 10 && func_value != 21 && func_value != 22 && func_value != 40)
            {
                edit_bword(1, temp_code_list->bword,11, 12); 
            }
            else
            {                 
                edit_bword(1, temp_code_list->bword,16, 17); 
            }     
        }
        (*IC)++; 
        temp_code_list = create_code_table(*IC, symbol, 2); 
        (*IC)++;
        add_to_code_table_list(code_list, temp_code_list); 
    }

    /*check the second operand*/ 
    while (file_line[(*index)] != ',' && file_line[(*index)] != '\n') (*index)++; 
    if (file_line[*index] == ',')
    {
        if (func_value != 0 && func_value != 10 && func_value != 21 && func_value != 22 && func_value != 40) 
        {
            printf("ERROR: this function canwt recive 2 operand"); 
            return 1; 
        }
        (*index)++;
        while (isspace(file_line[(*index)])) (*index)++; 
        /*case the second operand is register*/
        if ((file_line[(*index)] == 'r' && file_line[(*index) + 1] <= '7' && file_line[(*index) + 1] >= '0') && (isspace(file_line[(*index) + 2]) || file_line[(*index) + 2] == ','))
        {
            temp_code_list = search_by_address(*code_list, is_IC_change);
            if (temp_code_list != NULL)
            { 
            /*changing the first operand to a register*/
                edit_bword(file_line[(*index) + 1] - 48, temp_code_list->bword,8, 10); 
            /*edit the source addresing to 3*/
                edit_bword(3, temp_code_list->bword,11, 12); 
            }
        }
        /*check if the second character is #number*/
        else if (file_line[(*index)] == '#')
            { 
                if (func_value != 10)
                {
                    printf("ERROR: this function canwt store data in the second operand"); 
                    return 1; 
                }
                (*index)++; 
                instant_number = ascii_to_int(file_line, index);
                if (instant_number == -1)
                {
                    printf("ERROR: invalid number"); 
                    return 1; 
                }
                if ((*IC) - is_IC_change == 0)
                {
                    (*IC)++;
                }
           
                temp_code_list = create_code_table(*IC, "", 1); 
                (*IC)++;
                edit_bword(instant_number, temp_code_list->bword,3, 23); 
                edit_bword(A, temp_code_list->bword,0, 2); 
                add_to_code_table_list(code_list, temp_code_list);
            } 
        /*check if the second character is adress*/
        else if (file_line[(*index)] == '&')
        {
            printf("ERROR: no function can receive an address as the second operand"); 
            return 1; 
        } 
        /*check id the second character is label*/
        else 
        {
            while (file_line[*index] != ' ' && file_line[*index] != '\n' && file_line[*index] != '\r') 
            {
                symbol[i++] = file_line[*index]; 
                (*index)++; 
            } 
            symbol[i] = '\0'; 
            i = 0; 
            temp_code_list = search_by_address(*code_list, is_IC_change);
            edit_bword(1, temp_code_list->bword,11, 12); 
            if ((*IC) - is_IC_change == 0)
                {
                    (*IC)++;
                }
            temp_code_list = create_code_table(*IC, symbol, 2); 
            (*IC)++;
            add_to_code_table_list(code_list, temp_code_list); 
        }

    }
    if (is_IC_change == (*IC))
    {
        (*IC)++;
    }
    return 0;
}

/**
 * Parses and checks a function call, including its operands.
 * Updates the code table and instruction counter (IC).
 * Returns 0 on success, 1 on error.
 */
int function_check(char file_line[], code_table **code_list, int *IC, int *DC, int *index)
{
    char dec_after_label[MAX];
    int func_value;
    int index_fname = 0; 
    int error = 0; 
    code_table *temp_code_table; 

    while (isspace(file_line[(*index)]) && file_line[(*index)] != '\n') (*index)++; 
    while ( !isspace(file_line[(*index)]) && file_line[(*index)] != '\n')
    {
        dec_after_label[index_fname] = file_line[(*index)]; 
        (*index)++;
        index_fname++;
    } 
    dec_after_label[index_fname] = '\0';
    func_value = func_value_check(dec_after_label); 
    /*check if the functuin is with space and the function is legal*/
    if (isspace(file_line[(*index)]) && func_value != -1)
    {
        temp_code_table = create_code_table(*IC, "", 4); 
        edit_bword(func_value%10, temp_code_table->bword,3,7); 
        edit_bword(func_value/10, temp_code_table->bword,18,23); 
        add_to_code_table_list(code_list, temp_code_table);
        error = function_operand_check(func_value, IC, code_list, file_line, index);
    }
    else
    {
        printf("ERROR: illegal function declaration\n");
        error = 1; 
    }   
    return error;     
}

/**
 * Parses and checks .data, .string, .entry, and .extern directives.
 * Updates the symbol and code tables, and data counter (DC).
 * Returns 0 on success, 1 on error.
 */
int Data_String_check(char file_line[], symbol_table **symbol_list, code_table **code_list, int *IC, int *DC, int *index) {
    char symbol[MAX];
    int i = 0, number, is_extern;
    code_table *new_data, *new_char;
    symbol_table *new_symbol;

    
    (*index)++;

    if (strncmp(&file_line[*index], "data", 4) == 0) {
        (*index) += 4;
        while (isspace(file_line[*index])) (*index)++;  
        
        while (file_line[*index] != '\n' && file_line[*index] != '\0') {
            while (isspace(file_line[*index])) (*index)++; 
            number = ascii_to_int(file_line, index);
            if (number == -1) {
                printf("ERROR: Invalid number in .data declaration\n");
                return 1;
            }

            new_data = create_code_table(*IC, "", 5);
            edit_bword(number, new_data->bword, 0, 23);
            add_to_code_table_list(code_list, new_data);
            (*DC)++;
            (*IC)++;
            while (isspace(file_line[*index])) (*index)++;  
            if (file_line[*index] == ',') (*index)++;     
        }
    }
    else if (strncmp(&file_line[*index], "string", 6) == 0) {
        (*index) += 6;
        while (isspace(file_line[*index])) (*index)++;

        if (file_line[*index] != '\"') {
            printf("ERROR: Missing opening quote in .string declaration\n");
            return 1;
        }

        (*index)++;  
        while (file_line[*index] != '\"' && file_line[*index] != '\n' && file_line[*index] != '\0') {
            new_char = create_code_table(*IC, "", 5);
            edit_bword(file_line[*index], new_char->bword, 0, 23);
            add_to_code_table_list(code_list, new_char);
            (*IC)++;
            (*index)++;
        }
            new_char = create_code_table(*IC, "", 5);
            edit_bword('\0', new_char->bword, 0, 23);
            add_to_code_table_list(code_list, new_char);
            (*IC)++;
        if (file_line[*index] != '\"') {
            printf("ERROR: Missing closing quote in .string declaration\n");
            return 1;
        }
    } 
    else if (strncmp(&file_line[*index], "entry", 5) == 0 || strncmp(&file_line[*index], "extern", 6) == 0) {
        is_extern = (strncmp(&file_line[*index], "extern", 6) == 0);
        (*index) += is_extern ? 6 : 5;

        while (isspace(file_line[*index])) (*index)++;

        while (!isspace(file_line[*index]) && file_line[*index] != '\n' && file_line[*index] != '\r') {
            symbol[i++] = file_line[*index];
            (*index)++;
        }
        symbol[i] = '\0';

        if (is_extern) {
            if (get_symbol(*symbol_list, symbol) == NULL)
            {
                symbol_table *new_symbol = create_symbol_table(symbol, 0, 2); 
                add_to_list(symbol_list, new_symbol);
            }
            else 
            {
                printf("ERROR: extern label can'w be define in the source file\n");
                return 1; 
            }
            
        } else {
            new_symbol = create_symbol_table(symbol, -1, 2);   
            add_to_list(symbol_list, new_symbol);     
        }
    } else {
        printf("ERROR: Unknown directive\n");
        return 1;
    }

    return 0;
}

/**
 * Parses and checks symbol definitions (labels).
 * Updates the symbol table.
 * Returns 0 on success, 1 on error.
 */
int Symbol_check(char file_line[], symbol_table **symbol_list, int *IC, code_table **code_list, int *index)
{   
    int index_sname = 0; 
    char sname[MAX]; 
    int errors = 0;
    symbol_table *temp, *temp_symbol_list; 
    while (isspace(file_line[(*index)]) && file_line[(*index)] != '\n') (*index)++; 
    while (file_line[(*index)] != ':' && !isspace(file_line[(*index)]))
    {
        sname[index_sname] = file_line[(*index)]; 
        (*index)++;
        index_sname++;
    }
    sname[index_sname] = '\0';
    if (isspace(file_line[(*index)]))
    {
        printf("ERROR: space between lable defenition\n"); 
        return 1; 
    }
    if (file_line[(*index)] == ':')
    {
        temp = get_symbol(*symbol_list, sname);
        if (temp == NULL)
        {
            temp_symbol_list = create_symbol_table(sname, *IC, 3); 
            add_to_list(symbol_list, temp_symbol_list); 
        }
        else if (temp->address == -1)
        {
            temp_symbol_list = create_symbol_table(sname, *IC, 3); 
            add_to_list(symbol_list, temp_symbol_list); 
        }
        else if (temp->address == 0)
        {
            printf("ERROR: cant declare extern label\n"); 
            return 1; 
        }
        else 
        {
            printf("ERROR: symbol is already exsist\n"); 
            return 1; 
        }
        
        (*index)++; 
    }
    return errors; 

}

/**
 * Prints the code table to the console.
 */
void print_code_table(code_table *head) {
    code_table *current = head;
    int i;
    printf("\n");
    while (current) {
        printf("%d:     ", current->address);
        for (i = 23; i >= 0; i--) {
            printf("%d", current->bword[i]);
        }
        printf("\n");

        current = current->Next;
    }
}

/**
 * Creates an object file (.ob) from the code table.
 */
void create_ob_file(code_table *head, char *source_filename) {
    code_table *current = head;
    int i, hex_value;
    char *ob_filename, *dot;
    FILE *obj_file;
    
    ob_filename = (char *)malloc(strlen(source_filename) + 5); 
    if (!ob_filename) {
        perror("ERROR: Memory allocation failed for ob filename");
        return;
    }
    
    strcpy(ob_filename, source_filename);
    
    
    dot = strrchr(ob_filename, '.');
    if (dot) {
        
        strcpy(dot, ".ob");
    } else {
        
        strcat(ob_filename, ".ob");
    }
    
    
    obj_file = fopen(ob_filename, "w");
    if (!obj_file) {
        printf("ERROR: Can't create object file: %s\n", ob_filename);
        free(ob_filename);
        return;
    }
    
    
    fprintf(obj_file, "\n");
    
    
    while (current) {
        fprintf(obj_file, "%d: ", current->address);
        
        hex_value = 0;
        for (i = 23; i >= 0; i--) {
            hex_value = (hex_value << 1) | current->bword[i];
        }
        
        fprintf(obj_file, "%06X\n", hex_value);
        current = current->Next;
    }
    
    
    fclose(obj_file);
    printf("Object file created: %s\n", ob_filename);
    free(ob_filename);
}

/**
 * Prints the symbol table to the console.
 */
void print_symbol_table(symbol_table *head) {
    symbol_table *current = head;
    printf("\n");
    while (current) {
        printf("%d:     ", current->address);  
        printf("%s", current->symbol); 
        printf("\n");

        current = current->Next;
    }
}

/**
 * Creates an extern file (.ext) from the code table, containing external symbol references.
 */
void create_ext_file(code_table *head, char *source_filename) {
    code_table *current = head;
    int is_ext_exist = 0;
    FILE *ext_file = NULL;
    char *ext_filename = NULL, *dot;

    while (current) {
        if (is_bword_extern(current->bword)) {
            if (!is_ext_exist) {
                /* Create .ext filename */
                ext_filename = (char *)malloc(strlen(source_filename) + 5); /* +5 for ".ext\0" */
                if (!ext_filename) {
                    perror("ERROR: Memory allocation failed for .ext filename");
                    return;
                }

                strcpy(ext_filename, source_filename);

                /* Replace or append extension */
                dot = strrchr(ext_filename, '.');
                if (dot) {
                    strcpy(dot, ".ext");
                } else {
                    strcat(ext_filename, ".ext");
                }

                /* Open file for writing */
                ext_file = fopen(ext_filename, "w");
                if (!ext_file) {
                    printf("ERROR: Can't create .ext file: %s\n", ext_filename);
                    free(ext_filename);
                    return;
                }

                fprintf(ext_file, "\n"); /* Initial newline (if necessary) */
                is_ext_exist = 1;
            }

            /* If file exists, write symbol and address */
            if (ext_file) {
                fprintf(ext_file, "%s      : %d\n", current->symbol, current->address);
            }
        }
        current = current->Next; /* Move to next node */
    }

    if (ext_file) {
        fclose(ext_file);
        printf(".ext file created: %s\n", ext_filename);
    }

    free(ext_filename);
}

/**
 * Creates an entry file (.ent) from the symbol table, containing entry point symbols.
 */
void create_ent_file(symbol_table *head, char *source_filename)
{
    symbol_table *current = head, *temp; 
    int is_ent_exist = 0;
    FILE *ent_file = NULL;
    char *ent_filename = NULL, *dot; 

    while (current) {
        if (current->address == -1) {
            if (!is_ent_exist) {
                /* Create .ext filename */
                ent_filename = (char *)malloc(strlen(source_filename) + 5); /* +5 for ".ext\0" */
                if (!ent_filename) {
                    perror("ERROR: Memory allocation failed for .ext filename");
                    return;
                }

                strcpy(ent_filename, source_filename);

                /* Replace or append extension */
                dot = strrchr(ent_filename, '.');
                if (dot) {
                    strcpy(dot, ".ent");
                } else {
                    strcat(ent_filename, ".ent");
                }

                /* Open file for writing */
                ent_file = fopen(ent_filename, "w");
                if (!ent_file) {
                    printf("ERROR: Can't create .ent file: %s\n", ent_filename);
                    free(ent_filename);
                    return;
                }

                fprintf(ent_file, "\n"); /* Initial newline (if necessary) */
                is_ent_exist = 1;
            }

            /* If file exists, write symbol and address */
            if (ent_file) {
                temp = get_symbol(head, current->symbol);
                fprintf(ent_file, "%s      : %d\n", temp->symbol, temp->address);
            }
        }
        current = current->Next; /* Move to next node */
    }

    if (ent_file) {
        fclose(ent_file);
        printf(".ent file created: %s\n", ent_filename);
    }

    free(ent_filename);
}

/**
 * Performs the first pass of the assembler.
 * Parses the input file, builds symbol and code tables, and creates .ob, .ext, and .ent files.
 * Returns the number of errors encountered.
 */
int first_trans(char *am_file) {
    int IC = 100, DC = 0; /*instruction counter and data counter*/
    char file_line[MAX];
    int index = 0;
    int errors = 0;
    /*create the symbol table and the codetable*/
    symbol_table *sthead = NULL;
    code_table *cthead = NULL;
    /*create an ext char pointer to save all the extern in the file*/ 
    FILE *fp = fopen(am_file, "r");
    if (!fp) {
        printf("ERROR: Can't open the file\n");
        return 1;
    }
    while (fgets(file_line, MAX, fp)) {
        index = 0;
        if (is_line_too_long(file_line) == 1)
        {
            printf("ERROR: file is longer then 81 letters\n");
            errors++; 
            continue;
        }
        if (strchr(file_line, ':')) {
            errors += Symbol_check(file_line, &sthead, &IC, &cthead, &index);
        }
        
        while (isspace(file_line[index]) && file_line[index] != '\n') index++;

        if (file_line[index] == '\n' || file_line[index] == ';') continue;

        if (file_line[index] == '.') {
            errors += Data_String_check(file_line, &sthead, &cthead, &IC, &DC, &index);
        }
        else {
            errors += function_check(file_line, &cthead, &IC, &DC, &index);
        }
    }
    fclose(fp);
    if (errors == 0)
    {
        if (second_trans(am_file, &sthead, &cthead) == 0)
	{
	   create_ob_file(cthead, am_file); 
            create_ext_file(cthead, am_file);
            create_ent_file(sthead, am_file); 
	}
        else 
	{
	    printf("ERROR: second trans failed\n");
	}	
    }
    else 
    {
        printf("ERROR: Can't move to the second trans\n");
    }
    free_code_table(cthead);
    free_symbol_table(sthead); 
    return 0;
}
