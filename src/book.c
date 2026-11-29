#include "book.h"

const char *status_name(ReadStatus s)
{
    switch (s) {
    case STATUS_UNREAD:   return "Unread";
    case STATUS_READING:  return "Reading";
    case STATUS_FINISHED: return "Finished";
    }
    return "Unknown";
}
