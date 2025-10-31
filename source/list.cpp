#include <stdio.h>
#include <stdlib.h>

#include "list.h"
#include "errors.h"


int count = 0;

List_Err list_init(list_t * list)
{
    List_Err error = LIST_OK;
    if (!list) return LIST_NULL_PTR;

    list -> prev = (int *) calloc(LIST_SIZE, sizeof(int));
    if (!list -> prev) 
    {
        free(list->prev);
        list->prev = NULL;
        return LIST_MEMORY_ALLOCATION_ERROR;
    }

    list -> data = (int *) calloc(LIST_SIZE, sizeof(int));
    if (!list -> data) 
    {
        free(list->prev);
        free(list->data);
        list->prev = list->data = NULL;
        return LIST_MEMORY_ALLOCATION_ERROR;
    }

    list -> next = (int *) calloc(LIST_SIZE, sizeof(int));
    if (!list -> next) 
    {
        free(list->prev);
        free(list->data);
        list->prev = list->data = NULL;
        return LIST_MEMORY_ALLOCATION_ERROR;
    }

    list -> prev[0] = 0;
    list -> next[0] = 0;   
    list -> data[0] = 666; 

    for (int i = 1; i < LIST_SIZE - 1; i++)
    {
        list -> prev[i] = -1;
        list -> next[i] = i + 1;
    }

    list->next[LIST_SIZE - 1] = 0;
    list->prev[LIST_SIZE - 1] = -1;
    list->data[LIST_SIZE - 1] = 0;
        

    list -> free_head = 1; 
    list -> head = 0;
    list -> tail = 0;

    return error;
}

List_Err list_destroy(list_t * list)
{
    if (!list) return LIST_NULL_PTR;

    free(list -> prev);
    list -> prev = NULL;

    free(list -> data);
    list -> data = NULL;

    free(list -> next);
    list -> next = NULL;

    list -> free_head = 1; 
    list -> head = 0;
    list -> tail = 0;

    return LIST_OK;
}

List_Err list_insert(list_t *list, int phys_index, Item value)
{
    if (!list) return LIST_NULL_PTR;
    if (phys_index < 0 || phys_index >= LIST_SIZE) return LIST_INVALID_INSERT;
    
    count++;
    LIST_DUMP(LIST_OK, count);
    GRAPH_DUMP(count);

    if (list->free_head == 0)
        return LIST_OVERFLOW;

    int new_index = list->free_head;
    list->free_head = list->next[new_index];

    list->data[new_index] = value;

    // Вставка в пустой список
    if (list->head == 0 && list->tail == 0)
    {
        list->head = list->tail = new_index;

        list->next[0] = new_index;   // 0 указывает на head
        list->prev[0] = new_index;   // 0 указывает на tail

        list->next[new_index] = 0;   // хвост указывает на 0
        list->prev[new_index] = 0;   // голова указывает на 0
        return LIST_OK;
    }

    // Если phys_index == 0 —> вставка в начало, переставляем head
    if (phys_index == 0)
    {
        int old_head = list->head;

        list->next[0] = new_index;     // 0 теперь указывает на новый head
        list->prev[new_index] = 0;     // prev нового — 0

        list->next[new_index] = old_head;
        list->prev[old_head] = new_index;

        list->head = new_index;
        return LIST_OK;
    }

    // Вставка после phys_index 
    int next_index = list->next[phys_index];

    list->next[phys_index] = new_index;
    list->prev[new_index] = phys_index;
    list->next[new_index] = next_index;

    if (next_index != 0)
        list->prev[next_index] = new_index;
    else
        list->next[new_index] = 0;  // указывает на 0

    //  вставили ли в конец
    if (phys_index == list->tail)
    {
        list->tail = new_index;
        list->prev[0] = new_index;   // 0 теперь знает новый tail
        list->next[new_index] = 0;   // замкнули конец на 0
    }

    LIST_DUMP(LIST_OK, count);
    GRAPH_DUMP(count);
    return LIST_OK;
}



List_Err delete_elem(list_t * list, int del_index)
{
    if (!list) return LIST_NULL_PTR;
    if (del_index <= 0 || del_index >= LIST_SIZE) return LIST_INVALID_DELETE;
    
    count++;
    LIST_DUMP(LIST_OK, count);
    GRAPH_DUMP(count);

    // удаляем уже свободный элемент
    if (list->prev[del_index] == -1)
        return LIST_INVALID_DELETE;

    int prev_i = list->prev[del_index];
    int next_i = list->next[del_index];
 
    if (prev_i != 0)
        list->next[prev_i] = next_i;
    else
    {
        list->head = next_i;  // если удаляем голову, переставляем голову
        list->next[0] = next_i;
    }

    if (next_i != 0)
        list->prev[next_i] = prev_i;
    else
    {
        list->tail = prev_i;  // если удаляем хвост
        list->prev[0] = prev_i;
    }

 
    if (list->head == 0)
        list->next[0] = 0; // список стал пуст
    else
        list->next[0] = list->head;

    if (list->tail == 0)
        list->prev[0] = 0; // список стал пуст
    else
        list->prev[0] = list->tail;

    // удаленный элемент теперь свободный
    list->data[del_index] = 0;
    list->prev[del_index] = -1;

    // включаем элемент в цепочку свободных
    list->next[del_index] = list->free_head;
    list->free_head = del_index;

    LIST_DUMP(LIST_OK, count);
    GRAPH_DUMP(count);
    return LIST_OK;
}



