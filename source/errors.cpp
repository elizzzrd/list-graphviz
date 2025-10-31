#include <stdio.h>
#include <stdarg.h> 
#include <time.h>
#include <stdlib.h>

#include "list.h"
#include "errors.h"

FILE * log_fp = NULL;
#define HTML_FILE "page.html"

void log_init(void)
{
    log_fp = fopen(log_file, "a");
    if (!log_fp) fprintf(stderr, "Can not open log file\n");
    return;
}

void log_close(void)
{
    fprintf(log_fp, "\n\n\n");
    if (log_fp)
    {
        fclose(log_fp);
        log_fp = NULL;
    }
}

void log_message(const char * format, const char * file, int line, ...)
{
    if (log_fp == NULL) return; 

    time_t t = time(NULL);
    struct tm * tm_info = localtime(&t);
    char time_buf[20];
    strftime(time_buf, sizeof(time_buf), "%m-%d %H-%M-%S", tm_info);
    fprintf(log_fp, "[%s] (%s:%d)\t", time_buf, file, line);

    va_list args;
    va_start(args, line);
    vfprintf(log_fp, format, args);
    va_end(args);

    fprintf(log_fp, "\n");
}

List_Err list_verify(const list_t * list)
{
    if (list == NULL)
        return LIST_NULL_PTR;

    List_Err err = LIST_OK;
    if (list -> prev == NULL || list -> data == NULL || list -> next == NULL)
        err = LIST_NULL_PTR;

    return err;
}

const char * list_error_string(List_Err error) 
{
    static const char * list_error_strings[] = 
    {
        "List is ok",
        "Memory allocation failed",
        "Null pointer provided", 
        "Insertion failed",
        "Deletion failed",
        "List overflow"
    };
    
    if (error < LIST_OK || error > LIST_OVERFLOW) return "Unknown error";
    
    return list_error_strings[error];
}

void list_dump(const list_t * list, List_Err error, const char * file, int line, int count)
{
    fprintf(log_fp, "\n=================LIST DUMP(%d)=================\n", count);
    
    time_t t = time(NULL);
    struct tm * tm_info = localtime(&t);
    char time_buf[20];
    strftime(time_buf, sizeof(time_buf), "%m-%d %H-%M-%S", tm_info);
    fprintf(log_fp, "[%s] (%s:%d)\n", time_buf, file, line);
    
    fprintf(log_fp, "list dump called from %s:%d\n", file, line);
    fprintf(log_fp, "Error status: [%s]\n\n", list_error_string(error));

    if (!list)
    {
        fprintf(stderr, "List pointer is NULL");
        return;
    }
    if (list -> prev == NULL || list -> data == NULL || list -> next == NULL) 
    {
        fprintf(log_fp, "Array is NULL\n");
        return;
    }
    
    fprintf(log_fp, "List [%p]\n", list);
    fprintf(log_fp, "Size = %d\n", LIST_SIZE);
    fprintf(log_fp, "HEAD -> %d\n", list -> head);
    fprintf(log_fp, "TAIL -> %d\n", list -> tail);
    fprintf(log_fp, "FREE_HEAD -> %d\n\n", list -> free_head);

    fprintf(log_fp, "phys_index\n");
    for (int i = 0; i < LIST_SIZE; i++)
    {
        fprintf(log_fp, "%2d ", i);
    }
    fprintf(log_fp, "\n");

    fprintf(log_fp, "data [%p]\n", (void*)list -> data);
    for (int i = 0; i < LIST_SIZE; i++)
    {
        fprintf(log_fp, "%2d ", list -> data[i]);
    }
    fprintf(log_fp, "\n\n");


    fprintf(log_fp, "phys_index\n");
    for (int i = 0; i < LIST_SIZE; i++)
    {
        fprintf(log_fp, "%2d ", i);
    }
    fprintf(log_fp, "\n");

    fprintf(log_fp, "prev [%p]\n", (void*)list -> prev);
    for (int i = 0; i < LIST_SIZE; i++)
    {
        fprintf(log_fp, "%2d ", list -> prev[i]);
    }
    fprintf(log_fp, "\n\n");


    fprintf(log_fp, "phys_index\n");
    for (int i = 0; i < LIST_SIZE; i++)
    {
        fprintf(log_fp, "%2d ", i);
    }
    fprintf(log_fp, "\n");

    fprintf(log_fp, "next [%p]\n", (void*)list -> next);
    for (int i = 0; i < LIST_SIZE; i++)
    {
        fprintf(log_fp, "%2d ", list -> next[i]);
    }
    fprintf(log_fp, "\n\n");    
    fprintf(log_fp, "=================LIST DUMP(%d)=================\n", count);

}


void list_graph_dump(const list_t *list, const char *filename_dot, const char *filename_png)
{
    if (!list)
    {
        fprintf(stderr, "List pointer is NULL\n");
        return;
    }

    FILE *dot_fp = fopen(filename_dot, "w");
    if (!dot_fp)
    {
        fprintf(stderr, "Cannot open file %s\n", filename_dot);
        return;
    }

    fprintf(dot_fp,
        "digraph ListGraph {\n"
        "    rankdir=LR"
        "    bgcolor=\"#ffffff\";\n"
        "    fontname=\"Consolas\";\n"
    //    "    splines=ortho;\n"
        "    nodesep=0.6;\n"
        "    node [shape=record, style=filled, fontname=\"Consolas\", margin=0.1, width=1.3, height=0.8];\n"
        "    edge [fontname=\"Consolas\", arrowsize=0.8];\n\n");



    fprintf(dot_fp, "\n");

    for (int i = 0; i < LIST_SIZE; i++) 
    {
        const char * fillcolor="gray"; 
        
        if (i == 0)
            fillcolor = "#c5b6eaff"; // (0)
        else if (list->prev[i] != -1)
            fillcolor = "#b3dbb3ff"; // занятая ячейка
        else
            fillcolor = "gray"; // свободная

        fprintf(dot_fp,
            "    node_%d [fillcolor=\"%s\", label=\" <id> %d | <d> data=%d | { <p> prev=%d | <n> next=%d }\"];\n",
            i, fillcolor, i, list->data[i], list->prev[i], list->next[i]);
    }
    fprintf(dot_fp, "\n");

    

    //  next phys_index
    for (int i = 0; i < LIST_SIZE - 1; i++)
    {
        fprintf(dot_fp,
                "    node_%d:id -> node_%d:id [color=\"#1976d2\", penwidth=2, weight = 500000, style=invis];\n", i, i + 1);
    }

    // //  next
    // for (int i = 0; i < LIST_SIZE - 1; i++)
    // {
    //     int nxt = list->next[i];
    //     if (nxt != 0)
    //     {
    //         fprintf(dot_fp,
    //             "    node_%d:id -> node_%d:id [color=\"#19d24dff\", penwidth=2, weight = 1];\n", i, nxt);
    //     }
    // }

    // prev 
    for (int i = 0; i < LIST_SIZE; i++)
    {
        int prv = list->prev[i];
        if (prv >= 0)
        {
            fprintf(dot_fp,
                "    node_%d:p -> node_%d:n [color=\"#c2185b\", penwidth=1.5, weight = 1, dir=both];\n", i, prv);
        }
    }

    fprintf(dot_fp, "}\n");
    fclose(dot_fp);


    char cmd[512];
    snprintf(cmd, sizeof(cmd), "dot -Tpng \"%s\" -o \"%s\"", filename_dot, filename_png);
    int ret = system(cmd);
    if (ret != 0)
    {
        fprintf(stderr, "Error: Graphviz execution failed (code=%d)\n", ret);
    }
}


void make_html()
{
    FILE * html_fp = fopen(HTML_FILE, "w");
    if (!html_fp)
        {
        fprintf(stderr, "Cannot open file %s\n", HTML_FILE);
        return;
    }

    fprintf(html_fp, 
            "<!DOCTYPE html>\n"
            "<html lang=\"en\">\n"
            "<head>\n"
            "\t<meta charset=\"UTF-8\">\n"
            "\t<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n"
            "\t<title>Struct of data: list</title>\n"
            "\t<style>\n"
            "\timg {\n"
            "\t\tmax-width: 100%%;\n"
            "\t\theight: auto;\n"
            "\t\tdisplay: block;\n"
            "\t}\n"
            "\t</style>\n"
            "</head>\n"
            "<body>\n"
            "\t<h1>Debug page</h1>\n");

    extern int count;        
    for (int i = 1; i <= count; i++)
    {
        fprintf(html_fp, "\t\t<p>dump call: %d</p>\n", i);
        fprintf(html_fp, "\t\t<img src=\"logger/graph%d.png\" alt=\"graph%d\" class=\"img\">\n", i, i);
    }

    fprintf(html_fp, "</body>\n</html>\n");
    fclose(html_fp);
}


void finish_program(list_t * list)
{
    log_close();
    list_destroy(list);
    printf("Programm is finished\n");
}

