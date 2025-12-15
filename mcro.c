#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "mcro.h"
#include "data_structure.h"
#define MAX 81 
/**
 * Checks if a given macro name is a reserved word (instruction or directive).
 * Returns 1 if the name is reserved, 0 otherwise.
 */
int is_legal_mcro_name(char mcro_name[])
{
    if(!strcmp(mcro_name, "mov"))
        return 1;
    if(!strcmp(mcro_name, "cmp"))
        return 1;
    if(!strcmp(mcro_name, "add"))
        return 1;
    if(!strcmp(mcro_name, "sub"))
        return 1;
    if(!strcmp(mcro_name, "lea"))
        return 1;
    if(!strcmp(mcro_name, "clr"))
        return 1;
    if(!strcmp(mcro_name, "not"))
        return 1;
    if(!strcmp(mcro_name, "inc"))
        return 1;
    if(!strcmp(mcro_name, "dec"))
        return 1;
    if(!strcmp(mcro_name, "jmp"))
        return 1;
    if(!strcmp(mcro_name, "bne"))
        return 1;
    if(!strcmp(mcro_name, "jsr"))
        return 1;
    if(!strcmp(mcro_name, "red"))
        return 1;
    if(!strcmp(mcro_name, "prn"))
        return 1;
    if(!strcmp(mcro_name, "rts"))
        return 1;
    if(!strcmp(mcro_name, "data"))
        return 1;
        if(!strcmp(mcro_name, "entry"))
        return 1;
        if(!strcmp(mcro_name, "string"))
        return 1;
        if(!strcmp(mcro_name, "extern"))
        return 1;
    return 0;
}

/**
 * Extracts the macro name and content, performs error checking, and creates a new node.
 * Returns 0 on success, 1 on error.
 */
int insert_to_mcro(char str[], FILE *fp, Node **mcro, int index, char *file) {
    char name[31];
    char *content, *temp_content;
    size_t str_len; 
    int content_len = 0, name_len = 0, start_index = 0;
    Node *temp;

    while (isspace(str[index])) index++;

    start_index = index;
    while (!isspace(str[index]) && str[index] != '\0' && name_len < 31 - 1) {
        name[name_len++] = str[index++];
    }
    name[name_len] = '\0';

    if (name_len == 0) {
        printf("ERROR: No macro name found.\n");
        return 1;
    }
    
    if (str[start_index + name_len] != '\0' && str[start_index + name_len] != '\n' && str[start_index + name_len] != 13) {
        printf("ERROR: Text after macro name definition\n");
        return 1;
    }

    content = (char *)malloc(MAX * 100); 
    if (!content) {
        perror("ERROR: Memory allocation failed");
        return 1;
    }

    while (fgets(str, MAX, fp)) {
        if (strncmp(str, "mcroend", 7) == 0) {
            if (str[7] != '\0' && str[7] != '\n' && str[start_index + name_len] != 13) {
                printf("ERROR: Unexpected text after 'mcroend'\n");
		printf("the char is: %d--------\n---------", str[7]);
                free(content);
                return 1;
            }
            break;
        }

        str_len = strlen(str);
        memcpy(content + content_len, str, str_len);
        content_len += str_len;

        
        temp_content = (char *)realloc(content, content_len + MAX * 2);
        if(!temp_content){
            perror("ERROR: Memory allocation failed");
            free(content);
            return 1;
        }
        content = temp_content;
    }

    if (strncmp(str, "mcroend", 7) != 0) {
        printf("ERROR: Missing 'mcroend'\n");
        free(content);
        return 1;
    }

    if (is_legal_mcro_name(name) == 1) {
        printf("ERROR: illegal mcro declaration\n");
        free(content);
        return 1;
    }
    content[content_len] = '\0'; 
    temp = create_Node(name, content, 0);
    free(content);
    add_to_node(mcro, temp);

    return 0;
}

/**
 * Searches the input file for macro definitions and inserts them into the macro linked list.
 * Opens the file, reads lines, and calls insert_to_mcro for each macro definition found.
 * Returns 0 on success, 1 on error (file open failure).
 */
int mcro_search(char *file, Node **mcro) {
    char file_line[MAX];
    int index = 0;
    FILE *fp;
    memset(file_line, '\0', MAX);
    fp = fopen(file, "r");
    if (!fp) {
        printf("ERROR: Can't open the file: %s\n", file);
        return 1;
    }
    while (fgets(file_line, MAX, fp)) {
        index = 0;
        while (isspace(file_line[index])) index++;
        if (strncmp(file_line + index, "mcro", 4) == 0) {
            index += 4;
            if (insert_to_mcro(file_line, fp, mcro, index, file)) {
                fclose(fp);
                return 0;
            }
        }
	memset(file_line, '\0', MAX);
    }
    fclose(fp);
    return 0;
}

/**
 * Creates a new ".am" file by expanding macros from the source file.
 * Opens the source file, searches for macro definitions, and replaces macro calls with their content.
 * Returns the name of the new file on success, NULL on error.
 */
char *create_am_file(char *source_filename, Node *mcro_head) {
    char *dot, *new_filename;
    FILE *src_fp, *new_fp;  
    char line[MAX]; 
    int inside_macro = 0;  
    Node *curr;  
    int replaced = 0, error = 0, trim_mcro_name = 0; 

    error = mcro_search(source_filename, &mcro_head);  
    if (error > 0)
    {
        return NULL;  
    }
    src_fp = fopen(source_filename, "r");
    if (!src_fp) {
        printf("ERROR: Can't open the file: %s\n", source_filename);
        return NULL;
    }

    /*create a new file .am*/
    new_filename = (char *)malloc(strlen(source_filename) + 4);  
    if (!new_filename) {
        perror("ERROR: Memory allocation failed");
        fclose(src_fp);
        return NULL;
    }
    /*copy the source file*/
    strcpy(new_filename, source_filename);
    dot = strrchr(new_filename, '.');
    if (dot) {
        strcpy(dot, ".am");
    } else {
        strcat(new_filename, ".am");
    }

    new_fp = fopen(new_filename, "w");
    if (!new_fp) {
        printf("ERROR: Can't create new file: %s\n", new_filename);
        free(new_filename);
        fclose(src_fp);
        return NULL;
    }

    
    
    /*trim the mcro definition (delete it)*/
    while (fgets(line, MAX, src_fp)) {
        char *trim_line = line;
        while (isspace(*trim_line)) trim_line++;

        if (strncmp(trim_line, "mcroend", 7) != 0 && strncmp(trim_line, "mcro", 4) == 0) {
            inside_macro = 1;
            continue;  
        }
        if (strncmp(trim_line, "mcroend", 7) == 0) {
            inside_macro = 0;
            continue;  
        }
        if (inside_macro) {
            continue;  
        }

        /*check for macro name and replace with content (from the linked list)*/  
        curr = mcro_head;
        
        while (curr) {
            size_t id_len = strlen(curr->id);
            if (strncmp(trim_line, curr->id, id_len) == 0 &&
                (isspace(trim_line[id_len]) || trim_line[id_len] == '\0' || trim_line[id_len] == '\n')) {
                fprintf(new_fp, "%s", curr->content);
                trim_mcro_name = 1;  
                break;
            }
            curr = curr->Next;
        }
        if (trim_mcro_name == 1)
        {
            trim_mcro_name = 0;  
            continue;  
        }
        if (!replaced) {
            fprintf(new_fp, "%s", line);
        }
    }

    fclose(src_fp);
    fclose(new_fp);
    return new_filename;  
}
