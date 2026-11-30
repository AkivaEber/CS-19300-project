#include <stdlib.h>
#include <string.h>

#include "library.h"

/* Copy src into dst, truncating so dst is always NUL-terminated. */
static void copy_str(char *dst, size_t n, const char *src)
{
    size_t len = strlen(src);
    if (len >= n) len = n - 1;
    memcpy(dst, src, len);
    dst[len] = '\0';
}

void library_init(Library *lib)
{
    lib->head = NULL;
    lib->count = 0;
    lib->next_id = 1;
}

void library_free(Library *lib)
{
    Book *cur = lib->head;
    while (cur) {
        Book *next = cur->next;
        free(cur);
        cur = next;
    }
    library_init(lib);
}

Book *library_add(Library *lib, const char *title, const char *author, int year)
{
    Book *b = calloc(1, sizeof *b);
    if (!b) return NULL;

    b->id = lib->next_id++;
    copy_str(b->title, sizeof b->title, title);
    copy_str(b->author, sizeof b->author, author);
    b->year = year;
    b->status = STATUS_UNREAD;
    b->next = NULL;

    /* append at the tail so books stay in insertion order */
    Book **link = &lib->head;
    while (*link) link = &(*link)->next;
    *link = b;

    lib->count++;
    return b;
}
