#ifndef COMMON_STRUCT_H
#define COMMON_STRUCT_H
#define MAX_FILENAME_LENGTH 256

typedef struct document{
    int documentId;
    char filename[MAX_FILENAME_LENGTH];
    char *content;
    int wordCount;
} document;

typedef struct documents{
    document *documents;
    int documentCount;
} documents;

typedef struct posting{
    int documentId;
    int termFrequency;
} posting;

typedef struct index_entry{
    char *term;
    posting *postings;
    int postingCount;
} index_entry;

typedef struct inverted_index{
    index_entry *entries;
    int entryCount;
} inverted_index;

typedef struct search_result{
    int documentId;
    int score;
} search_result;

typedef struct results{
    search_result *results;
    int resultCount;
} results;

#endif
