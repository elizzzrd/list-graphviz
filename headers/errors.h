#pragma once
#include "list.h"

#define log_file "logger/log.txt"

#define LOG_MESSAGE(format, ...) log_message(format, __FILE__, __LINE__, ##__VA_ARGS__)
// #define LIST_DUMP(error) list_dump(&list, error, __FILE__, __LINE__)
// #define GRAPH_DUMP(filename_dot, filename_png) list_graph_dump(&list, filename_dot, filename_png)


#define LIST_DUMP(error, count) list_dump(list, error, __FILE__, __LINE__, count)
//#define GRAPH_DUMP(count) list_graph_dump(list, "logger/list" #count ".dot", "logger/graph" #count ".png")

#define GRAPH_DUMP(count) do { \
    char png_file[100], dot_file[100]; \
    sprintf(png_file, "logger/graph%d.png", count); \
    sprintf(dot_file, "logger/list%d.dot", count); \
    list_graph_dump(list, dot_file, png_file); \
} while(0)

enum errors
{
    LIST_OK,

    LIST_NULL_PTR,
    LIST_MEMORY_ALLOCATION_ERROR,
    LIST_INVALID_INSERT,
    LIST_INVALID_DELETE,
    LIST_OVERFLOW,
};



void log_init(void);
void log_close(void);
void log_message(const char * format, const char * file, int line, ...);
List_Err list_verify(const list_t * list);
const char * list_error_string(List_Err error); 
void list_dump(const list_t * list, List_Err error, const char * file, int line, int count);
void finish_program(list_t * list);
void list_graph_dump(const list_t * list, const char * filename_dot, const char * filename_png);
void make_html();
