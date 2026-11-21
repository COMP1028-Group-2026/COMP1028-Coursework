#ifndef INDEX_STATISTICS_H
#define INDEX_STATISTICS_H

#include "common_struct.h"

void table_of_collection_statistics(int documentCount, int totalTerms, int uniqueTerms);

int calculate_total_terms(documents *docs);

int calculate_unique_terms(inverted_index *idx);

void display_collection_statistics(documents *docs, inverted_index *idx);

void display_document_statistics(documents *docs);

void display_index_statistics(inverted_index *idx);

void save_statistics_report(documents *docs, inverted_index *idx);


#endif