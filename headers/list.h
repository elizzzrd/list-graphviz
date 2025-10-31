#pragma once

#define LIST_SIZE 12

typedef int List_Err; 
typedef int Item;

typedef struct 
{
    int * prev;
    int * data;
    int * next;
    int head;
    int tail;
    int free_head;
} list_t;

typedef struct 
{
    Item value;
    int next_index;
    int prev_index;
} List_Elem;


List_Err list_init(list_t * list);
List_Err list_destroy(list_t * list);

List_Err list_insert(list_t * list, int index, Item value);

List_Err delete_elem(list_t * list, int deleted_index);
List_Err get_elem(list_t * list, int index);

