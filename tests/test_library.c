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

static void test_remove(void)
{
    Library lib;
    library_init(&lib);
    library_add(&lib, "Dune", "Frank Herbert", 1965);
    library_add(&lib, "Emma", "Jane Austen", 1815);
    library_add(&lib, "Ulysses", "James Joyce", 1922);

    assert(library_remove(&lib, 2) == 1);     /* middle */
    assert(library_remove(&lib, 1) == 1);     /* head */
    assert(library_remove(&lib, 99) == 0);    /* missing */
    assert(lib.count == 1 && lib.head->id == 3);

    Book *d = library_add(&lib, "Hamlet", "Shakespeare", 1603);
    assert(d->id == 4);                       /* ids are never reused */
    assert(lib.head->next == d);

    assert(library_remove(&lib, 4) == 1);     /* tail */
    assert(lib.head->next == NULL);
    library_free(&lib);
}

static void test_search(void)
{
    Library lib;
    library_init(&lib);
    library_add(&lib, "The Hobbit", "J.R.R. Tolkien", 1937);
    library_add(&lib, "Dune", "Frank Herbert", 1965);

    assert(library_search(&lib, "hobbit") == 1);    /* case-insensitive title */
    assert(library_search(&lib, "HERBERT") == 1);   /* author */
    assert(library_search(&lib, "the") == 1);
    assert(library_search(&lib, "zzz") == 0);
    library_free(&lib);
}

static void test_status(void)
{
    Library lib;
    library_init(&lib);
    library_add(&lib, "A", "X", 2000);
    library_add(&lib, "B", "Y", 2001);

    assert(library_find_by_id(&lib, 2) == lib.head->next);
    assert(library_find_by_id(&lib, 7) == NULL);

    assert(library_set_status(&lib, 1, STATUS_READING));
    assert(library_find_by_id(&lib, 1)->status == STATUS_READING);
    assert(library_set_status(&lib, 1, STATUS_FINISHED));
    assert(library_find_by_id(&lib, 1)->status == STATUS_FINISHED);
    assert(!library_set_status(&lib, 42, STATUS_READING));
    library_free(&lib);
}

static void test_rating(void)
{
    Library lib;
    library_init(&lib);
    library_add(&lib, "A", "X", 2000);

    assert(library_set_rating(&lib, 1, 5, "great"));
    assert(lib.head->rating == 5 && strcmp(lib.head->review, "great") == 0);
    assert(library_set_rating(&lib, 1, 3, NULL));   /* NULL review clears it */
    assert(lib.head->rating == 3 && lib.head->review[0] == '\0');
    assert(!library_set_rating(&lib, 1, 0, "x"));   /* out of range */
    assert(!library_set_rating(&lib, 1, 6, "x"));
    assert(!library_set_rating(&lib, 9, 4, "x"));   /* no such book */
    assert(lib.head->rating == 3);                  /* failed calls change nothing */
    library_free(&lib);
}
static void test_save_load(void)
{
    const char *path = "test_library.tmp";
    Library lib, back;
    library_init(&lib);
    library_init(&back);

    library_add(&lib, "Title One", "Author One", 1999);
    library_add(&lib, "Title Two", "Author Two", 2010);
    library_set_rating(&lib, 1, 4, "Loved the ending");
    library_set_status(&lib, 2, STATUS_READING);
    library_remove(&lib, 1);                       /* id gap on purpose */
    library_add(&lib, "Title Three", "Author Three", 2020);

    assert(library_save(&lib, path));
    assert(library_load(&back, path));
    assert(back.count == 2 && back.next_id == lib.next_id);
    assert(strcmp(back.head->title, "Title Two") == 0);
    assert(back.head->status == STATUS_READING);
    assert(back.head->next->id == 3);

    assert(!library_load(&back, "does_not_exist.dat"));
    assert(back.count == 2);                       /* failed load leaves list intact */

    library_free(&lib);
    library_free(&back);
    remove(path);
}

static void test_stats(void)
{
    Library lib;
    library_init(&lib);
    library_add(&lib, "A", "X", 2000);
    library_add(&lib, "B", "Y", 2001);
    library_add(&lib, "C", "Z", 2002);
    library_set_status(&lib, 1, STATUS_FINISHED);
    library_set_status(&lib, 2, STATUS_READING);
    library_set_rating(&lib, 1, 5, "great");
    library_set_rating(&lib, 2, 3, "");

    LibraryStats s = library_stats(&lib);
    assert(s.total == 3 && s.finished == 1 && s.reading == 1 && s.unread == 1);
    assert(s.rated == 2 && s.avg_rating == 4.0);
    assert(s.top_rated && s.top_rated->id == 1);
    library_free(&lib);
}

static void test_edge_cases(void)
{
    Library lib;
    library_init(&lib);

    /* empty library */
    LibraryStats s = library_stats(&lib);
    assert(s.total == 0 && s.rated == 0 && s.avg_rating == 0.0 && s.top_rated == NULL);
    assert(library_search(&lib, "anything") == 0);
    assert(!library_remove(&lib, 1));
    library_display(&lib);

    /* an empty query matches everything */
    library_add(&lib, "A", "X", 2000);
    assert(library_search(&lib, "") == 1);

    /* long review is truncated, not overflowed */
    char longreview[600];
    memset(longreview, 'r', sizeof longreview - 1);
    longreview[sizeof longreview - 1] = '\0';
    assert(library_set_rating(&lib, 1, 4, longreview));
    assert(strlen(lib.head->review) == REVIEW_MAX - 1);

    /* corrupt save files are rejected and leave the library untouched */
    const char *path = "corrupt_test.tmp";
    FILE *fp = fopen(path, "w");
    assert(fp);
    fputs("BOOKLIB1 5\n1\t0\t0\t2000\tonly five fields\n", fp);
    fclose(fp);
    assert(!library_load(&lib, path));
    assert(lib.count == 1);

    fp = fopen(path, "w");
    assert(fp);
    fputs("not a library file\n", fp);
    fclose(fp);
    assert(!library_load(&lib, path));
    assert(lib.count == 1);
    remove(path);

    library_free(&lib);
}
int main(void)
{
    test_status_names();
    test_add();
    test_remove();
    test_search();
    test_status();
    test_rating();
    test_save_load();
    test_stats();
    test_edge_cases();
    printf("All tests passed.\n");
    return 0;
}
