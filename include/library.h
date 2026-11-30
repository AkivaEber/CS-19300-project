#ifndef LIBRARY_H
#define LIBRARY_H

#include "book.h"

typedef struct {
    Book *head;     /* first book in the list (NULL when empty) */
    int count;
    int next_id;    /* the id the next added book will get */
} Library;

/* Milestone 2 */
void  library_init(Library *lib);
void  library_free(Library *lib);
Book *library_add(Library *lib, const char *title, const char *author, int year);

/* Milestone 3-5 */
void  library_print_book(const Book *b);
void  library_display(const Library *lib);
int   library_remove(Library *lib, int id);                  /* 1 removed, 0 not found */
int   library_search(const Library *lib, const char *query); /* prints matches, returns count */

/* Milestone 6-7 */
Book *library_find_by_id(const Library *lib, int id);
int   library_set_status(Library *lib, int id, ReadStatus status);
int   library_set_rating(Library *lib, int id, int rating, const char *review);
/* Milestone 9 */
typedef struct {
    int total, unread, reading, finished, rated;
    double avg_rating;         /* over rated books only */
    const Book *top_rated;     /* NULL if nothing rated */
} LibraryStats;

LibraryStats library_stats(const Library *lib);
#endif
