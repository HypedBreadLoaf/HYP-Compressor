#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdint.h>

/*Core thing to understand: signed char and unsigned char variables both store the same bytes of data.
Say we have:
    int num = 200;
    char SIGNED_char = (char) num; (Stores the binary version of 200, 11001000)
    unsigned char UNSIGNED_char = (unsigned char) num; (ALSO stores the binary version of 200, 11001000)
The difference is how they are interpreted. Signed chars consider the last bit the sign of the binary, as either positive or negative.
    printf("%d", SIGNED_char) = -56 (char goes from -128 to 127)
    printf("%d", UNSIGNED_char) = 200 (unsigned char goes from 0 to 255)

*/ 
char *read_line(); //read user input (not the files)
void check_mem_error(char *array);
char *clean_path(char *path); //For when user drags and drops paths into the CLI. Windows wraps them in double quotes, and Linux wraps then in single quotes while adding a space in the end.
void handle_compress();

int main(){
    printf("===========---HYPER COMPRESSOR---===========\n");
    while(1) {
    
        printf("Please choose an option:\n");
        printf("    1. Compress file\n");
        printf("    2. Decompress file\n");
        printf("    3. Exit\n");

        char *choice = read_line();
        if (choice == NULL) { //In case user sends EOF via terminal
            free(choice);
            break;
        }
        size_t size = strlen(choice); //strlen() is a while loop. Putting it in the for loop would waste processing time, as in every iteration
        //it would apply the while loop again.

        for (size_t i = 0; i <= size; i++) {
            choice[i] = (char) tolower((unsigned char) choice[i]);
            //tolower works in the 0 to 255 range, so its necessary to unsign choice[i].
            //tolower() returns an int, but this would work even without the type cast into char. Its just for good measure.
        }
       
        if (strcmp(choice, "1") == 0 || strcmp(choice, "compress file") == 0 || strcmp(choice, "compress") == 0 || strcmp(choice, "1. compress file") == 0) {
            printf("Please type the address of the file, or just drag and drop it:\n");
            handle_compress();
        } else if (strcmp(choice, "2") == 0 || strcmp(choice, "decompress file") == 0 || strcmp(choice, "decompress") == 0 || strcmp(choice, "2. decompress file") == 0) {
            printf("placeholder\n");
        } else if (strcmp(choice, "3") == 0 || strcmp(choice, "exit") == 0 || strcmp(choice, "3. exit") == 0) {
            free(choice);
            break;
        } else {
            printf("Invalid choice\n");
        }

        free(choice);
    }
    

    return 0;
}

void check_mem_error(char *array) {
    if (array == NULL) {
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
        
        buffer[length] = (char) c; //gives the buffer the corresponding byte from the input, so it doesnt matter if it is signed or unsigned char
        length++;
    }


    buffer[length] = '\0';
    
    if (c == EOF) {
        return NULL; //Case for when user sends EOF via terminal, which would cause a infinite loop.
    }

    return buffer;
}

char *clean_path(char *path) {
    size_t size = strlen(path);
    int length = 0;
    char *new_path = malloc(sizeof(char) * (size + 1)); //size + 1 is necessary, since strlen() does not count \0
    //new_path being the same size of path is for when the user types a 100% valid path, that doesn't need trimming
    if (new_path == NULL) {
        printf("Failed to allocate memory.\n");
        return;
    }
    for (size_t i = 0; i <= size; i++) {
        //strcomp() can't be used for chars, only strings
        if (path[i] == '"' || path[i] == '\'') { //'' are used for a single char, "" are used for strings. 
            continue; //We skip where i is prohibited, length continues the same
        }
        if (path[i] == ' ' && i == (int) (size-1)) {
            continue;
            //Checks for the quotes both windows and linux put when dragging and dropping files
            //path[i] == ' ' && i == (int) (size-1) checks the space linux puts after dragging and dropping files
            //size-1 is used because that's the last index of the string (not counting \0, since strlen() ignores it)
        }
        new_path[length] = path[i];
        length++;
    }
    new_path[length] = '\0';
    return new_path;
}

void handle_compress(){
    //char *path = clean_path(read_line()); This would create a memory leak, since we would lose the pointer to read_lines()'s return.
    char *raw_path = read_line();
    if (raw_path == NULL) {
        printf("Failed to allocate memory.\n");
        return;
    }
    char *path = clean_path(raw_path);
    free(raw_path);

    uint64_t frequencies[256] = {0}; //uint64, to handle larger files and to not cover negatives
    uint64_t total_bytes = 0;
    //{0} is used to make all slots start with 0
    int byte;
    FILE *file = fopen(path, "rb");

    if (file == NULL) {
        perror("Could not open file.");
        free(path);
        return;
    }

    while (((byte = fgetc(file)) != EOF)) { //!= has a higher priority, we need a parenthisis
        frequencies[byte]++;
        total_bytes++;
    }

    printf("Total bytes: %llu\n", (unsigned long long)total_bytes); //%lu works on linux only. This makes sure the print works in both windows and linux
    for (int i = 0; i <= 255; i++) {
        if (frequencies[i] > 0){
            printf("Frequency of %d: %lu\n", i, frequencies[i]);
        }
    }
    fclose(file);
    free(path);
}