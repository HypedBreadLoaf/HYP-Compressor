#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>



char *read_line(); //read user input (not the files)
void check_mem_error(char *string);

int main(){
    printf("===========---HYPER COMPRESSOR---===========\n");
    while(1) {
    
        printf("Please choose an option:\n");
        printf("    1. Compress file\n");
        printf("    2. Decompress file\n");
        printf("    3. Exit\n");

        char *choice = read_line();

        for (int i = 0; i <= strlen(choice); i++) {
            choice[i] = tolower(choice[i]);
        }

        if (strcmp(choice, "1") == 0 || strcmp(choice, "compress file") == 0 || strcmp(choice, "compress") == 0 || strcmp(choice, "1. compress file") == 0) {
            printf("placeholder\n");
        }

        if (strcmp(choice, "2") == 0 || strcmp(choice, "decompress file") == 0 || strcmp(choice, "decompress") == 0 || strcmp(choice, "2. decompress file") == 0) {
            printf("placeholder\n");
        }
        if (strcmp(choice, "3") == 0 || strcmp(choice, "exit") == 0 || strcmp(choice, "3. exit") == 0) {
            exit(0);
        }

        free(choice);
    }
}

void check_mem_error(char *string) {
    if (string == NULL) {
        printf("MEMORY ERROR");
        exit(1);
    }
}

char *read_line() {
    size_t capacity = 16; //base value for reading
    size_t length = 0; //how many indices have been read
    int c; //stores the char in getchar(). Its an int because getchar returns 4 bytes, instead of only 1 for an unsigned char
    //this causes so that the char comes in its numeric ASCII form

    char *buffer = malloc(capacity);
    check_mem_error(buffer);

    while ((c = getchar()) != '\n' && c != EOF) {
        if ((length + 1) >= capacity) {
            capacity *= 2;
            buffer = realloc(buffer, capacity);
            check_mem_error(buffer);
        }
        //getchar() sends one char at a time. So, if the capacity is currently at 16, but we send a 64 byte long input, it will
        //gradually build up to 128 bytes of size.
        
        buffer[length] = (char) c; //shifts the int into a letter, according to it's ASCII code
        length++;
    }
    printf("Size of buffer: %zu\n", capacity);

    buffer[length] = '\0';
    return buffer;
}
