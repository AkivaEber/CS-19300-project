#include <stdio.h>

#include "book.h"

int main(void)
{
    Book sample = { .id = 1, .title = "Dune", .author = "Frank Herbert",
                    .year = 1965, .status = STATUS_UNREAD, .rating = 0 };

    printf("booklib: project skeleton\n");
    printf("sample: #%d \"%s\" by %s (%d) - %s\n",
           sample.id, sample.title, sample.author, sample.year,
           status_name(sample.status));
    return 0;
}
