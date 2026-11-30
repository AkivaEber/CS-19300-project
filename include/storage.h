#ifndef STORAGE_H
#define STORAGE_H

#include "library.h"

/* Return 1 on success, 0 on failure. */
int library_save(const Library *lib, const char *path);

/* Loads into a temporary list first; *lib is replaced only on success.
   Returns 1 on success, 0 on failure (missing file, corrupt data). */
int library_load(Library *lib, const char *path);

#endif
