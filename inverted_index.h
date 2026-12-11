#ifndef INVERTED_INDEX_H
#define INVERTED_INDEX_H

#include "common_struct.h"

inverted_index *index_create(void);
int index_add(inverted_index *idx, const char *term, int documentId);
const index_entry *index_lookup(const inverted_index *idx, const char *term);
int index_build(inverted_index *idx, const documents *collection);
int index_total_terms(const inverted_index *idx);
void index_free(inverted_index *idx);

#endif
