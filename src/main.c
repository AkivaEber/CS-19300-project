#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "library.h"
#include "storage.h"

#define DATA_FILE "library.dat"

/* Reads a line; strips newline, tabs and CRs. Returns 0 on EOF. */
static int read_line(const char *prompt, char *buf, size_t size)
{
    printf("%s", prompt);
    fflush(stdout);
    if (!fgets(buf, (int)size, stdin)) {
        buf[0] = '\0';
        return 0;
    }
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[--len] = '\0';
    } else {
        int c;                       /* discard the rest of an overlong line */
        while ((c = getchar()) != '\n' && c != EOF) {}
    }
    for (size_t i = 0; i < len; i++)
        if (buf[i] == '\t' || buf[i] == '\r') buf[i] = ' ';
    return 1;
}

/* Returns 1 and sets *out if input is an int in [lo, hi]. */
static int read_int(const char *prompt, int lo, int hi, int *out)
{
    char buf[64], *end;
    if (!read_line(prompt, buf, sizeof buf)) return 0;
    long v = strtol(buf, &end, 10);
    if (end == buf || *end != '\0' || v < lo || v > hi) {
        printf("Please enter a number from %d to %d.\n", lo, hi);
        return 0;
    }
    *out = (int)v;
    return 1;
}

static void menu(void)
{
    printf("\n=== Personal Library ===\n"
           " 1) Add book\n"
           " 2) Show all books\n"
           " 3) Remove book\n"
           " 4) Search (title/author)\n"
           " 5) Set reading status\n"
           " 6) Rate / review a book\n"
           " 7) Save\n"
           " 8) Load\n"
           " 9) Reading statistics\n"
           " 0) Quit\n");
}

static void do_add(Library *lib, int *dirty)
{
    char title[TITLE_MAX], author[AUTHOR_MAX];
    int year;

    read_line("Title: ", title, sizeof title);
    read_line("Author: ", author, sizeof author);
    if (title[0] == '\0' || author[0] == '\0') {
        printf("Title and author can't be empty.\n");
        return;
    }
    if (!read_int("Year (0-9999): ", 0, 9999, &year)) return;

    Book *b = library_add(lib, title, author, year);
    if (!b) { printf("Out of memory.\n"); return; }
    printf("Added \"%s\" (id %d).\n", b->title, b->id);
    *dirty = 1;
}

static void do_remove(Library *lib, int *dirty)
{
    int id;
    if (!read_int("ID to remove: ", 1, 1000000, &id)) return;
    if (library_remove(lib, id)) { printf("Removed.\n"); *dirty = 1; }
    else printf("No book with id %d.\n", id);
}

static void do_search(const Library *lib)
{
    char q[TITLE_MAX];
    read_line("Search for: ", q, sizeof q);
    if (q[0] == '\0') { printf("Empty search.\n"); return; }
    int n = library_search(lib, q);
    if (n == 0) printf("No matches.\n");
    else printf("(%d match%s)\n", n, n == 1 ? "" : "es");
}

static void do_status(Library *lib, int *dirty)
{
    int id, s;
    if (!read_int("Book ID: ", 1, 1000000, &id)) return;
    if (!library_find_by_id(lib, id)) { printf("No book with id %d.\n", id); return; }
    if (!read_int("Status (0=Unread, 1=Reading, 2=Finished): ", 0, 2, &s)) return;
    library_set_status(lib, id, (ReadStatus)s);
    printf("Status updated.\n");
    *dirty = 1;
}

static void do_rate(Library *lib, int *dirty)
{
    int id, rating;
    char review[REVIEW_MAX];

    if (!read_int("Book ID: ", 1, 1000000, &id)) return;
    if (!library_find_by_id(lib, id)) { printf("No book with id %d.\n", id); return; }
    if (!read_int("Rating (1-5): ", 1, 5, &rating)) return;
    read_line("Review (optional): ", review, sizeof review);
    library_set_rating(lib, id, rating, review);
    printf("Saved your rating.\n");
    *dirty = 1;
}

static void do_stats(const Library *lib)
{
    LibraryStats s = library_stats(lib);
    if (s.total == 0) { printf("No books yet.\n"); return; }

    printf("\n--- Reading statistics ---\n");
    printf("Total books : %d\n", s.total);
    printf("Unread      : %d\n", s.unread);
    printf("Reading     : %d\n", s.reading);
    printf("Finished    : %d (%.0f%%)\n", s.finished, 100.0 * s.finished / s.total);
    if (s.rated > 0) {
        printf("Rated       : %d, average %.2f/5\n", s.rated, s.avg_rating);
        printf("Top rated   : \"%s\" by %s (%d/5)\n",
               s.top_rated->title, s.top_rated->author, s.top_rated->rating);
    } else {
        printf("Rated       : none yet\n");
    }
}

int main(void)
{
    Library lib;
    int dirty = 0;
    int choice;

    library_init(&lib);
    if (library_load(&lib, DATA_FILE))
        printf("Loaded %d book(s) from %s.\n", lib.count, DATA_FILE);

    for (;;) {
        menu();
        if (feof(stdin)) break;
        if (!read_int("> ", 0, 9, &choice)) {
            if (feof(stdin)) break;
            continue;
        }

        switch (choice) {
        case 1: do_add(&lib, &dirty);    break;
        case 2: library_display(&lib);   break;
        case 3: do_remove(&lib, &dirty); break;
        case 4: do_search(&lib);         break;
        case 5: do_status(&lib, &dirty); break;
        case 6: do_rate(&lib, &dirty);   break;
        case 7:
            if (library_save(&lib, DATA_FILE)) { printf("Saved to %s.\n", DATA_FILE); dirty = 0; }
            else printf("Could not write %s.\n", DATA_FILE);
            break;
        case 8:
            if (library_load(&lib, DATA_FILE)) { printf("Loaded %d book(s).\n", lib.count); dirty = 0; }
            else printf("Could not load %s.\n", DATA_FILE);
            break;
        case 9: do_stats(&lib);          break;
        case 0:
            goto quit;
        }
    }

quit:
    if (dirty) {
        char ans[8];
        read_line("You have unsaved changes. Save before quitting? (y/n): ", ans, sizeof ans);
        if (ans[0] == 'y' || ans[0] == 'Y') {
            if (library_save(&lib, DATA_FILE)) printf("Saved.\n");
            else printf("Could not save!\n");
        }
    }
    library_free(&lib);
    printf("Goodbye!\n");
    return 0;
}
