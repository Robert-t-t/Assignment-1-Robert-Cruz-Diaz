# include <stdio.h>

int isWhiteSpace(int ch){
    /* int ch: a integer that holds a character ASCII value.
     *
     * Goal of this helper function is to check that that character ASCII value is:
     * space, tab, newline, vertical tab, form feed, carriage.
     *
     * As a file could hold these cases.
     */



    //ASCII whitespace: space, tab, newline, vertical tab, form feed, carriage return
    return ch == 32 || ch == 9 || ch == 10 || ch == 11 || ch == 12 || ch == 13;
}


int main(int argc, char *argv[]){

    FILE *fp = stdin;

    int countChar = 0, countLine = 0, countWord = 0;

    // if file is given as a command line agrument
    // then read from stdin else open file
    if(argc == 2){

        fp = fopen(argv[1],"r");

        // Check if fp  can be open
        if(fp == NULL){
            printf("File can not be open\n");
            return 1;
        }
    }
    else if (argc > 2){
        printf("To many line arguments");
        return 1;
    }

    int prev = 32;
    int curr;

    // while loop is used to look at the text in the file.
    while((curr = fgetc(fp)) != EOF){
        countChar++;
        
        // Count new Line
        // If curr meet a new line ASCII value, increment countline by 1.
        if(curr == 10)
            countLine++;
        
        // If the previous character is a white space and the current is a valid character,
        // then increment Count word by 1.
        if(isWhiteSpace(prev) && !isWhiteSpace(curr))
            countWord++;
        
        // updates prev
        prev = curr;
    }
    
    // if no agrement was pass then pring without displaying file name,
    // otherwise print with file name.
    if(argc == 1){
        printf("%d  %d  %d\n",countLine, countWord, countChar);
    }
    else {
        printf("%d  %d  %d  %s\n",countLine, countWord, countChar, argv[1]);
        fclose(fp);
    }

    return 0;
}
