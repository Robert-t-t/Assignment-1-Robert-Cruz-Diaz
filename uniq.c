#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


void swap(char **ptr1, char **ptr2, size_t *size_ptr1, size_t *size_ptr2){
    /* char **ptr1: a double pointer, which includes a address of a pointer to a character buffer.
     * char **ptr2: a double pointer, which includes another address of a pointer to a character buffer.
     * size_t *size_ptr1: contains a address of memory that is realted to the size.
     * size_t *size_ptr2: contains a address of memory that is realted to the size.
     *
     * This function swaps both the character buffers and their corresponding
     * size values so that getline can continue to reuse the correct memory.
     *
     * return: none
     */

    char *temp = *ptr1;
    *ptr1 = *ptr2;
    *ptr2 = temp;

    size_t temp_size = *size_ptr1;
    *size_ptr1 = *size_ptr2;
    *size_ptr2 = temp_size;
}


int main(int argc,char *argv[]){

    FILE *fp;
    
    // if one command line agrument was passed,
    // Also if it matches the right amount of command line arguments (2)
    // Otherwise, end program.
    if(argc == 1){
        fp = stdin;
    }
    else if (argc == 2){
        fp = fopen(argv[1],"r");
        
        // Check if file could be open.
        if(fp == NULL){
            printf("Error: File could not be open.");
            return 1;
        }
    }
    else
    {
        printf("Too many command line arguments.\n");
        return 1;
    }

    char *prev = NULL; 
    size_t prev_size = 0;

    char *curr = NULL;
    size_t curr_size = 0;
   
    //Check if the file is empty or unreadable.
    if(getline(&prev, &prev_size, fp) == -1){
        free(prev);
        free(curr);

        if(argc == 2)
            fclose(fp);

        return 0;
    }
    

    // read the file and compares the previous line and the current line to see if they are unique,
    // If so print, otherwise keep reading till the end of file.
    while(getline(&curr, &curr_size, fp) != -1){

        if(strcmp(prev,curr) != 0){
            printf("%s", prev);
        }

        swap(&prev,&curr,&prev_size, &curr_size);
    }
    printf("%s", prev);


    free(prev);

    free(curr);

    if(argc == 2)
        fclose(fp);

    return 0;
}
