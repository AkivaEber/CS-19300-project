#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "library.h"

static void test_status_names(void)
{
    assert(strcmp(status_name(STATUS_UNREAD), "Unread") == 0);
    assert(strcmp(status_name(STATUS_READING), "Reading") == 0);
    assert(strcmp(status_name(STATUS_FINISHED), "Finished") == 0);
}

static void test_add(void)
{
    Library lib;
    library_init(&lib);

    Book *a = library_add(&lib, "Dune", "Frank Herbert", 1965);
    Book *b = library_add(&lib, "Emma", "Jane Austen", 1815);
    assert(a && b && lib.count == 2);
    assert(a->id == 1 && b->id == 2);
    assert(lib.head == a && a->next == b && b->next == NULL);   /* insertion order */
    assert(strcmp(a->title, "Dune") == 0 && a->status == STATUS_UNREAD);

    /* overlong input is truncated, not overflowed */
    char longtitle[400];
    memset(longtitle, 'x', sizeof longtitle - 1);
    longtitle[sizeof longtitle - 1] = '\0';
    Book *c = library_add(&lib, longtitle, "A", 2000);
    assert(strlen(c->title) == TITLE_MAX - 1);

    library_free(&lib);
    assert(lib.count == 0 && lib.head == NULL);
}

int main(void)
{
    test_status_names();
    test_add();
    printf("All tests passed.\n");
    return 0;
}
