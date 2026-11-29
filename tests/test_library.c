#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "book.h"

static void test_status_names(void)
{
    assert(strcmp(status_name(STATUS_UNREAD), "Unread") == 0);
    assert(strcmp(status_name(STATUS_READING), "Reading") == 0);
    assert(strcmp(status_name(STATUS_FINISHED), "Finished") == 0);
}

int main(void)
{
    test_status_names();
    printf("All tests passed.\n");
    return 0;
}
