/*
• Build an inverted index from the document collection. 
• Map each unique term to the document(s) in which it occurs. 
• Store at least the document ID and enough information to support relevance scoring. 
• Support lookup of terms without reading every original document for every query. 
• Use structures and pointers appropriately; a linked-list-based posting list is recommended though 
other feasible data structures may be considered. 
• Release dynamically allocated memory appropriately.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common_struct.h"
#include "inverted_index.h"
#include "stopwords.h"

// Set up an empty inverted index in memory
inverted_index*index_create(void)
{
    inverted_index*idx = malloc(sizeof(inverted_index));
    if (idx == NULL)
        return NULL;
    idx->entries = NULL;  //no words yet
    idx->entryCount = 0;
    return idx;
}

// Check if a specific term is already in the index
static index_entry*find_entry(const inverted_index *idx, const char*term)
{
    for (int i = 0; i < idx->entryCount; i++)
    {
        if (strcmp(idx->entries[i].term, term) == 0)
            return &idx->entries[i];
    }
    return NULL;
}

// Record that term appeared once inside documentId
int index_add(inverted_index*idx,const char *term, int documentId)
{
    if (idx == NULL || term == NULL || term[0] == '\0')
        return -1; 

    index_entry *e = find_entry(idx, term); 

    if (e == NULL) // Brand new word
    {
        index_entry *bigger = realloc(idx->entries, (idx->entryCount + 1)*sizeof(index_entry));
        // realloc resizes the array and keeps the old contents
        if (bigger == NULL)
            return -1;
        idx->entries = bigger;

        e = &idx->entries[idx->entryCount];
        e->term = malloc(strlen(term)+1);
        if (e->term == NULL)
            return -1;
        strcpy(e->term, term);     // Copy the term into memory

        // Initialize counters
        e->postings = NULL;
        e->postingCount = 0;
        idx->entryCount++;
    }
    int last = e->postingCount -1;

    if (last >= 0 && e->postings[last].documentId == documentId)
    {
        e->postings[last].termFrequency++;
        return 0;
    }

    posting *bigger_postings = realloc(e->postings,(e->postingCount + 1)* sizeof(posting));
    if (bigger_postings == NULL)
        return -1;
    e->postings = bigger_postings;
    e->postings[e->postingCount].documentId = documentId;
    e->postings[e->postingCount].termFrequency = 1;
    e->postingCount++;
    return 0;
}

const index_entry *index_lookup(const inverted_index *idx, const char *term)
{
    if (idx == NULL || term == NULL)
        return NULL;
    return find_entry(idx, term);
}

void index_free(inverted_index *idx)
{
    if (idx == NULL)
        return;
    for (int i = 0; i < idx->entryCount; i++)
    {
        free(idx->entries[i].term);
        free(idx->entries[i].postings);
    }
    free(idx->entries);
    free(idx);
}
int index_build(inverted_index *idx, const documents *collection)
{
    for (int i = 0; i < collection->documentCount; i++) {
        const document *doc = &collection->documents[i];
        char *copy = malloc(strlen(doc->content) + 1);
        if (copy == NULL)
            return -1;
        strcpy(copy, doc->content);
        for (char *term = strtok(copy, " "); term; term = strtok(NULL, " ")) {
            if (!is_stopword(term) && index_add(idx, term, doc->documentId) != 0) {
                free(copy);
                return -1;
            }
        }
        free(copy);
    }
    return 0;
}

int index_total_terms(const inverted_index *idx)
{
    int total = 0;
    for (int i = 0; i < idx->entryCount; i++) {
        const index_entry *entry = &idx->entries[i];
        for (int j = 0; j < entry->postingCount; j++)
            total += entry->postings[j].termFrequency;
    }
    return total;
}

}
