#include <stdio.h>
#include "list.h"
#include "errors.h"


int main(void)
{
    log_init();
    LOG_MESSAGE("log inited");

    list_t list = {};
    list_init(&list);
    List_Err error = list_verify(&list);
    if (error!= LIST_OK) LOG_MESSAGE("list initialization failed");
    
    error = list_insert(&list, 0, 10);

    for (int i = 1; i < 6; i = list.next[i])
    {
        error = list_insert(&list, i, (i + 1) * 10);
    }
    
    error = list_insert(&list, 3, 35);
    delete_elem(&list, 2);

    make_html();
    finish_program(&list);
}