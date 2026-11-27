#ifndef LOAD_READ_H
#define LOAD_READ_H

#include <stdio.h>
#include "common_struct.h"

FILE *read_file(const char *filePath);

void load(const char *filePath, document *doc);

int support_different_file(const char *filename);

void loadFolder(const char *folderPath, documents *collection);

void document_preview(documents *collection, int documentId);

int load_read(const char *folderPath, documents *collection);

#endif
