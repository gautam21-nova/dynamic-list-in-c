
#include <stdio.h>
#include <stdlib.h>

typedef struct List List;

struct List {

    // Hashcode
    unsigned long long a;

    // Capacity
    unsigned long int len;

    // Current element count
    unsigned long int index;

    // Generic pointer array like (int *p, float *p, etc)
    void **ptr;

    // Methods
    void (*new)(List *self);
    void (*sethash)(List *self);
    unsigned long long (*gethash)(List *self);
    void (*add)(List *self, void *p);
    void *(*remove)(List *self);
    bool (*isin_int)(List *self, int *p);
    bool (*isin_float)(List *self, float *p);
    bool (*isin_char)(List *self, char *p);
    void (*print)(List *self);
    void (*destroy)(List *self);
};

//initialzing list with default parameters at start
void construct(List *self) {
    self->index = 0;
    self->len = 10;

    self->ptr = malloc(self->len * sizeof(void *));

    if (self->ptr == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
}

//creates a hashcode for our list object (we will use it further implementation for equality and morer complex situations)
void hashcode_impl(List *self) {
    self->a = 0;

    for (int i = 0; i < 5; i++) {
        self->a = (self->a << 15) | (rand() & 0x7FFF);
    }
}

//getting the hascode
unsigned long long gethashcode(List *self) {
    return self->a;
}

//inserting element into the list
void append(List *self, void *data) {

    if (self->index >= self->len) {

        unsigned long int new_len = self->len * 2;

        void **temp = realloc(
            self->ptr,
            new_len * sizeof(void *)
        );

        if (temp == NULL) {
            perror("realloc");
            exit(EXIT_FAILURE);
        }

        self->ptr = temp;
        self->len = new_len;
    }

    self->ptr[self->index] = data;
    self->index++;
}

//deleting the element at last index and managing the memory
void *removelast(List *self) {
    int last = self->index;
    if ((self->ptr[last - 1]==NULL) || last<0){
        perror("list is empty");
        exit(EXIT_FAILURE);
    }
    void *temp = self->ptr[last - 1];
    self->ptr[last - 1] = NULL;
    self->index--;
    return temp;
}

//check if an element is present in list or not  
//int
bool contains_int(List *self, int *data){
    if (data==NULL){
        perror("invalid null pointer");
        exit(EXIT_FAILURE);
    }
    for(unsigned long int i=0; i<self->index; i++){
        int p = *(int *)self->ptr[i];
        if (p == *data){
            return true;
        }
    }
    return false;
}
//float
bool contains_float(List *self, float *data){
    if (data==NULL){
        perror("invalid null pointer");
        exit(EXIT_FAILURE);
    }
    for(unsigned long int i=0; i<self->index; i++){
        int p = *(float *)self->ptr[i];
        if (p == *data){
            return true;
        }
    }
    return false;
}
//char
bool contains_char(List *self, char *data){
    if (data==NULL){
        perror("invalid null pointer");
        exit(EXIT_FAILURE);
    }
    for(unsigned long int i=0; i<self->index; i++){
        int p = *(char *)self->ptr[i];
        if (p == *data){
            return true;
        }
    }
    return false;
}

//printing our list elements
void toprint(List *self) {
    for (unsigned long int i = 0; i < self->index; i++) {
        printf("%d ", *(int *)self->ptr[i]);
    }
}

void destroy(List *self) {
    free(self->ptr);
    self->ptr = NULL;
    self->index = 0;
    self->len = 0;
}


#define isin(self, data) \
    _Generic((data), \
        int *: (self)->isin_int, \
        float *: (self)->isin_float, \
        char *: (self)->isin_char \
)(self, data)


int main() {

    printf("Building dynamic array\n");

    List list = {
        .a = 0,
        .len = 0,
        .index = 0,
        .ptr = NULL,
        .new = construct,
        .sethash = hashcode_impl,
        .gethash = gethashcode,
        .add = append,
        .remove = removelast,
        .isin_int= contains_int,
        .isin_float= contains_float,
        .isin_char= contains_char,
        .print = toprint,
        .destroy = destroy
    };

    list.new(&list);

    list.sethash(&list);

    int a = 10;
    int b = 20;
    int c = 30;
    int d = 40;
    int e = 50;

    list.add(&list, &a);
    list.add(&list, &b);
    list.add(&list, &c);
    list.add(&list, &d);
    list.add(&list, &e);

    //printf("Hashcode: %llu\n", list.gethash(&list));

    //print array list before removing element at last
    list.print(&list);
    
    printf("\n");

    int ele = *(int *)list.remove(&list);
    printf("%d\n",ele);

    //print array list after removing last element
    list.print(&list);

    //if an element is in list
    printf("%d",isin(&list, &d));

    //last to free memory
    list.destroy(&list);
    return 0;
}
