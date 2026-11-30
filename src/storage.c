#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "storage.h"

#define MAGIC "BOOKLIB1"
#define LINE_MAX_LEN 1024
#define FIELDS 7

/* File format (tab-separated, one book per line):
     BOOKLIB1 <next_id>
     id  status  rating  year  title  author  review
   Tabs/newlines are stripped from user input before it gets here. */

int library_save(const Library *lib, const char *path)
{
    FILE *fp = fopen(path, "w");
    if (!fp) return 0;

    fprintf(fp, "%s %d\n", MAGIC, lib->next_id);
    for (const Book *b = lib->head; b; b = b->next) {
        fprintf(fp, "%d\t%d\t%d\t%d\t%s\t%s\t%s\n",
                b->id, (int)b->status, b->rating, b->year,
                b->title, b->author, b->review);
    }
    return fclose(fp) == 0;
}

/* Split on tabs in place (unlike strtok, keeps empty fields). */
static int split_tabs(char *line, char *fields[], int max)
{
    int n = 0;
    fields[n++] = line;
    for (char *p = line; *p && n < max; p++) {
        if (*p == '\t') {
            *p = '\0';
            fields[n++] = p + 1;
        }
    }
    return n;
}

static void copy_str(char *dst, size_t n, const char *src)
{
    size_t len = strlen(src);
    if (len >= n) len = n - 1;
    memcpy(dst, src, len);
    dst[len] = '\0';
}

int library_load(Library *lib, const char *path)
{
    FILE *fp = fopen(path, "r");
    if (!fp) return 0;

    char line[LINE_MAX_LEN];
    int stored_next_id = 0;

    if (!fgets(line, sizeof line, fp) ||
        sscanf(line, MAGIC " %d", &stored_next_id) != 1) {
        fclose(fp);
        return 0;
    }

    Library tmp;
    library_init(&tmp);

    while (fgets(line, sizeof line, fp)) {
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') continue;

        char *f[FIELDS];
        if (split_tabs(line, f, FIELDS) != FIELDS) goto corrupt;

        int id     = atoi(f[0]);
        int status = atoi(f[1]);
        int rating = atoi(f[2]);
        int year   = atoi(f[3]);
        if (id < 1 || status < 0 || status > 2 || rating < 0 || rating > 5)
            goto corrupt;

        Book *b = library_add(&tmp, f[4], f[5], year);
        if (!b) goto corrupt;
        b->id = id;
        b->status = (ReadStatus)status;
        b->rating = rating;
        copy_str(b->review, sizeof b->review, f[6]);
        if (id >= tmp.next_id) tmp.next_id = id + 1;
    }
    fclose(fp);

    if (stored_next_id > tmp.next_id) tmp.next_id = stored_next_id;
    library_free(lib);
    *lib = tmp;               /* hand the list over */
    return 1;

corrupt:
    fclose(fp);
    library_free(&tmp);
    return 0;
}
