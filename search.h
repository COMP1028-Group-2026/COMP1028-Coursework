#ifndef SEARCH_H
#define SEARCH_H

#include "common_struct.h"
#include "inverted_index.h"

void search_documents(inverted_index * idx, const documents *collection);

#endif
