#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdint.h>

/*Core thing for me to understand: signed char and unsigned char variables both store the same bytes of data.
Say we have:
    int num = 200;
    char SIGNED_char = (char) num; (Stores the binary version of 200, 11001000)
    unsigned char UNSIGNED_char = (unsigned char) num; (ALSO stores the binary version of 200, 11001000)
The difference is how they are interpreted. Signed chars consider the last bit the sign of the binary, as either positive or negative.
    printf("%d", SIGNED_char) = -56 (char goes from -128 to 127)
    printf("%d", UNSIGNED_char) = 200 (unsigned char goes from 0 to 255)
*/ 

typedef struct Node { //Huffman node 
    unsigned char byte; //Used only on leaf nodes
    uint64_t frequency; //Either the frequency of a byte, or the sum of the frequency of two bytes
    struct Node *left; //0
    struct Node *right; //1
} Node;

//The MinHeap struct, used to build the Huffman Tree
//The value from every node in the i position is >= the value of its parent
//And vice-versa: The value from every node in the i position is <= the value of its children
typedef struct {
    Node **items; //Array of the pointers to the allocated nodes
    size_t size; //The number of nodes
    size_t capacity; //Will be 256, since that's the number of total bytes that can exist in an file
} MinHeap;
/* For any node sitting in an i index:
It's parent node is (i-1)/2, except if i = 0
It's left child is 2 * i + 1
It's right child is  2 * i + 2*/


char *read_line(); //read user input (not the files)
void check_mem_error(void *ptr);
char *clean_path(char *path); //For when user drags and drops paths into the CLI. Windows wraps them in double quotes, and Linux wraps then in single quotes while adding a space in the end.
void handle_compress();
Node *create_node(unsigned char byte, uint64_t freq, Node *left, Node *right);
void heap_push(MinHeap *heap, Node *node);
Node *heap_pop(MinHeap *heap);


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

void check_mem_error(void *ptr) { //making the parameter a void allows the function to check any type. *chars, pointers, everything
    if (ptr == NULL) {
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
        return NULL;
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

Node *create_node(unsigned char byte, uint64_t freq, Node *left, Node *right){
    Node *node = malloc(sizeof(Node));
    check_mem_error(node);
    node->byte = byte;
    node->frequency = freq;
    node->left = left;  
    node->right = right;
    return node;
    /*We can't create a node with "Node node" and proceed to do "node.byte = byte; node.frequency = freq..." and "return &node"
    because the node would live on the Stack, and would be erased the moment the function finished.
    A dataless pointer would be returned.*/
}

void heap_push(MinHeap *heap, Node *node) {
    heap->items[heap->size] = node; //Puts the node in the last spot in the MinHeap;
    heap->size++;
    size_t i = heap->size - 1; //The position of the pushed node in the array
    while (i > 0 && heap->items[i]->frequency < heap->items[(i-1)/2]->frequency) { //Will loop while the node is not the root and
        //while its frequency is smaller than its parent node, which is something that can't happen in a MinHeap.
        //Also, we dont need to check if the node is <= than it's parent, since the 'equals to' part is something that is allowed in a MinHeap
        Node *temp = heap->items[i];
        heap->items[i] = heap->items[(i-1)/2];
        heap->items[(i-1)/2] = temp;
        i = (i-1)/2;
        //freeing temp would be a mistake, it's just serving as a container to store heap->items[i]'s address
        //calling free() on it would drop a nuclear warhead on the actual heap->items[i], since temp carries its actual address
        //I should only call free() on something that was malloc'd and I won't use anymore, before its address gets lost and I cause a memory leak.
    }
    //This also makes sure that if i == 0, nothing happens, we just added a node to a empty heap.
}