#ifndef LIBRARY_H
#define LIBRARY_H

#include "book.h"

typedef struct {
    Book *head;     /* first book in the list (NULL when empty) */
    int count;
    int next_id;    /* the id the next added book will get */
} Library;

void  library_init(Library *lib);
void  library_free(Library *lib);
Book *library_add(Library *lib, const char *title, const char *author, int year);

#endif
