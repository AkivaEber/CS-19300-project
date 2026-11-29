#ifndef BOOK_H
#define BOOK_H

#define TITLE_MAX  128
#define AUTHOR_MAX 64
#define REVIEW_MAX 256

typedef enum {
    STATUS_UNREAD = 0,
    STATUS_READING = 1,
    STATUS_FINISHED = 2
} ReadStatus;

/* One node in the linked list of books. */
typedef struct Book {
    int id;                    /* unique, never reused */
    char title[TITLE_MAX];
    char author[AUTHOR_MAX];
    int year;
    ReadStatus status;
    int rating;                /* 0 = unrated, otherwise 1-5 */
    char review[REVIEW_MAX];   /* may be empty */
    struct Book *next;         /* pointer to the next book in the list */
} Book;

const char *status_name(ReadStatus s);

#endif
