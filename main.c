#include <stdio.h>
#include <stdlib.h>


/* int main(void) {
   int array[10] = {1,2,3,4,5,6,7,8,9,10};
    int* array1 = array + 1; //pointer odkazující na první prvek pole
    array[1];
    printf("%d\n", *array1);
    printf("%d\n", *array);

    char* str = "Hello World";
    printf("%s -> %d\n", str, len_str(str));

    int size = 5;
    int* memory = (int*)malloc(5*sizeof(int));
    for (int i = 0; i < size; i++) {
        printf("%d -> %d\n", i, memory[i]);
    }

    free(memory);

    return 0;
}
*/

int str_len(char* str)
{
    int index = 0;
    while(str[index] != '\0')
    {
        index++;
    }
    return index;
}

int char_counter(char* str, char character) {
    int counter = 0;
    int index = 0;
    while(str[index] != '\0')
    {
        if (str[index] == character) {
            counter++;
        }
        index++;
    }
    return counter;
}

char* clone_str(char* str, int start_index, int end_index)
{
    int len = (end_index - start_index);
    char* new_str = (char*) malloc(sizeof(char) * (len+1));
    for(int i = 0, index = start_index; index < end_index; i++, index++) {
        new_str[i] = str[index];
    }
    new_str[len] = '\0';
    return new_str;
}

char** split(char* str, int* size, char split_char) {
    int char_count = char_counter(str, split_char);
    char** output = (char**) malloc(char_count + 1 * sizeof(char*));
    int index = 0;
    int output_index = 0;
    int start_index = 0, end_index = 0;
    while(str[index] != '\0')
    {
        if(str[index] == split_char) {
            end_index = index;
            char* new_str = clone_str(str, start_index, end_index);
            output[output_index++] = new_str;
            start_index = end_index + 1;
        }
        index++;
    }
    end_index = index;
    char* new_str = clone_str(str, start_index, end_index);
    output[output_index] = new_str;

    *size = char_count + 1;
    return output;
}

void print_all(char** str, int size) {
    for(int i = 0; i < size; i++) {
        printf("%s\n", str[i]);
    }
}

// int a = 5;
// int* pts = &a;
// *pts = 6
// int b = *pts;

void print_str(char* str) {
    int index = 0;
    while(*(str + index) != '\0') {
        printf("%c", *(str + index));
        index++;
    }
}

/*--------------------------------------------------------------------*/

/*
typedef struct student {
    int ID; // 4B
    short age; //2 B
    char active; // 1B
}__attribute__((__packed__)) student;

void print_student(struct student* student){
    printf("\n");
    printf("id: %d\n", student->ID);
    printf("age: %d\n", student->age);
    printf("active: %c\n", student->active);
}

char* build_struct() {
    char* memory = malloc(7);

    //id
    memory[0] = 0x05;
    memory[1] = 0x00;
    memory[2] = 0x00;
    memory[3] = 0x00;

    //age
    memory[4] = 0x18;
    memory[5] = 0x00;
    memory[6] = 'Y';

    return memory;
}
*/

/*--------------------------------------------------------------------*/

typedef struct rect {
    int a; // 4B
    int b; // 4B
    double area; // 8B
    short x; // 2B
    short y; // 2B
}__attribute__((__packed__)) rect;

void print_rect(struct rect* rect){
    printf("\n");
    printf("a: %d\n", rect->a);
    printf("b: %d\n", rect->b);
    printf("area: %lf\n", rect->area);
    printf("x: %d\n", rect->x);
    printf("y: %d\n", rect->y);
}

char* build_rect() {
    char* memory = malloc(20);

    //a - 5
    memory[0] = 0x05;
    memory[1] = 0x00;
    memory[2] = 0x00;
    memory[3] = 0x00;

    //b - 2
    memory[4] = 0x02;
    memory[5] = 0x00;
    memory[6] = 0x00;
    memory[7] = 0x00;

    //area - 10.0
    memory[8] = 0x00;
    memory[9] = 0x00;
    memory[10] = 0x00;
    memory[11] = 0x00;
    memory[12] = 0x00;
    memory[13] = 0x00;
    memory[14] = 0x24;
    memory[15] = 0x40;

    //x - 0
    memory[16] = 0x00;
    memory[17] = 0x00;

    //y - 2
    memory[18] = 0x02;
    memory[19] = 0x00;

    return memory;
}

typedef struct student {
    int ID; // 4B
    short age; //2 B
    char name[11]; // 10B
}__attribute__((__packed__)) student;

void print_student(struct student* student){
    printf("\n");
    printf("id: %d\n", student->ID);
    printf("age: %d\n", student->age);
    printf("name: %s\n", student->name);
}

char* build_struct() {
    char* memory = malloc(17);

    //id - 27
    memory[0] = 0x1B;
    memory[1] = 0x00;
    memory[2] = 0x00;
    memory[3] = 0x00;

    //age - 56
    memory[4] = 0x38;
    memory[5] = 0x00;

    //jmeno - 0123456789
    memory[6] = '0';
    memory[7] = '1';
    memory[8] = '2';
    memory[9] = '3';
    memory[10] = '4';
    memory[11] = '5';
    memory[12] = '6';
    memory[13] = '7';
    memory[14] = '8';
    memory[15] = '9';
    memory[16] = '\0'; //ukoncovaci znak

    return memory;
}

int main() {
    struct rect* b = (struct rect*) build_rect();
    print_rect(b);

    struct student* a = (struct student*) build_struct();
    print_student(a);
    printf("\n");

    return 0;
}