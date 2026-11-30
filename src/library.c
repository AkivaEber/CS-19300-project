#include <ctype.h>
#include <stdio.h>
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

/* Case-insensitive substring test. */
static int contains_ci(const char *hay, const char *needle)
{
    size_t nlen = strlen(needle);
    if (nlen == 0) return 1;
    for (; *hay; hay++) {
        size_t i = 0;
        while (i < nlen && hay[i] &&
               tolower((unsigned char)hay[i]) == tolower((unsigned char)needle[i]))
            i++;
        if (i == nlen) return 1;
    }
    return 0;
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

void library_print_book(const Book *b)
{
    char stars[8] = "-";
    if (b->rating > 0) snprintf(stars, sizeof stars, "%d/5", b->rating);
    printf("%-4d %-30.30s %-20.20s %-5d %-9s %-5s\n",
           b->id, b->title, b->author, b->year, status_name(b->status), stars);
}

void library_display(const Library *lib)
{
    if (!lib->head) {
        printf("Your library is empty.\n");
        return;
    }
    printf("%-4s %-30s %-20s %-5s %-9s %-5s\n",
           "ID", "Title", "Author", "Year", "Status", "Rate");
    printf("---- ------------------------------ -------------------- ----- --------- -----\n");
    for (const Book *b = lib->head; b; b = b->next) {
        library_print_book(b);
        if (b->review[0])
            printf("       review: %s\n", b->review);
    }
    printf("(%d book%s)\n", lib->count, lib->count == 1 ? "" : "s");
}

int library_remove(Library *lib, int id)
{
    /* pointer-to-pointer: no special case for removing the head */
    for (Book **link = &lib->head; *link; link = &(*link)->next) {
        if ((*link)->id == id) {
            Book *dead = *link;
            *link = dead->next;
            free(dead);
            lib->count--;
            return 1;
        }
    }
    return 0;
}

int library_search(const Library *lib, const char *query)
{
    int found = 0;
    for (const Book *b = lib->head; b; b = b->next) {
        if (contains_ci(b->title, query) || contains_ci(b->author, query)) {
            if (found == 0)
                printf("%-4s %-30s %-20s %-5s %-9s %-5s\n",
                       "ID", "Title", "Author", "Year", "Status", "Rate");
            library_print_book(b);
            found++;
        }
    }
    return found;
}

Book *library_find_by_id(const Library *lib, int id)
{
    for (Book *b = lib->head; b; b = b->next)
        if (b->id == id) return b;
    return NULL;
}

int library_set_status(Library *lib, int id, ReadStatus status)
{
    Book *b = library_find_by_id(lib, id);
    if (!b) return 0;
    b->status = status;
    return 1;
}

int library_set_rating(Library *lib, int id, int rating, const char *review)
{
    Book *b = library_find_by_id(lib, id);
    if (!b || rating < 1 || rating > 5) return 0;
    b->rating = rating;
    copy_str(b->review, sizeof b->review, review ? review : "");
    return 1;
}

LibraryStats library_stats(const Library *lib)
{
    LibraryStats s = {0};
    long sum = 0;

    for (const Book *b = lib->head; b; b = b->next) {
        s.total++;
        switch (b->status) {
        case STATUS_UNREAD:   s.unread++;   break;
        case STATUS_READING:  s.reading++;  break;
        case STATUS_FINISHED: s.finished++; break;
        }
        if (b->rating > 0) {
            s.rated++;
            sum += b->rating;
            if (!s.top_rated || b->rating > s.top_rated->rating)
                s.top_rated = b;
        }
    }
    s.avg_rating = s.rated ? (double)sum / s.rated : 0.0;
    return s;
}
