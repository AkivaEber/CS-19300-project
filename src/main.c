#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "library.h"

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

int main(void)
{
    Library lib;
    int dirty = 0;
    int choice;

    library_init(&lib);

    for (;;) {
        menu();
        if (feof(stdin)) break;
        if (!read_int("> ", 0, 1, &choice)) {
            if (feof(stdin)) break;
            continue;
        }

        switch (choice) {
        case 1: do_add(&lib, &dirty);    break;
        case 0:
            goto quit;
        }
    }

quit:
    library_free(&lib);
    printf("Goodbye!\n");
    return 0;
}
