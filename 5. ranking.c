#include <stdlib.h>
#include "ranking.h"
#include "inverted_index.h"

int rank_documents(inverted_index *idx, char *queryTerms[],
                   int termCount, results *output)
{
    if (output == NULL) {
        return -1;
    }

    output->results = NULL;
    output->resultCount = 0;

    if (idx == NULL || queryTerms == NULL || termCount <= 0) {
        return -1;
    }

    for (int k = 0; k < termCount; k++) {
        if (queryTerms[k] == NULL || queryTerms[k][0] == '\0') {
            continue;
        }

        const index_entry *entry = index_lookup(idx, queryTerms[k]);

        if (entry == NULL) {
            continue;
        }

        for (int i = 0; i < entry->postingCount; i++) {
            int documentId = entry->postings[i].documentId;
            int frequency = entry->postings[i].termFrequency;
            int found = 0;

            for (int j = 0; j < output->resultCount; j++) {
                if (output->results[j].documentId == documentId) {
                    output->results[j].score += frequency;
                    found = 1;
                    break;
                }
            }

            if (found) {
                continue;
            }

            search_result *temp = realloc(
                output->results,
                ((size_t)output->resultCount + 1) * sizeof(*temp)
            );

            if (temp == NULL) {
                free(output->results);
                output->results = NULL;
                output->resultCount = 0;
                return -1;
            }

            output->results = temp;
            output->results[output->resultCount].documentId = documentId;
            output->results[output->resultCount].score = frequency;
            output->resultCount++;
        }
    }

    /* Bubble sort by descending score, then by ascending document ID. */
    for (int i = 0; i < output->resultCount - 1; i++) {
        for (int j = 0; j < output->resultCount - 1 - i; j++) {
            search_result *left = &output->results[j];
            search_result *right = &output->results[j + 1];

            if (left->score < right->score ||
                (left->score == right->score &&
                 left->documentId > right->documentId)) {
                search_result temp = *left;
                *left = *right;
                *right = temp;
            }
        }
    }

    return 0;
}
