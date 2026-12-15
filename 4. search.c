#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include "search.h"
#include "common_struct.h"
#include "inverted_index.h"
#include "ranking.h"
#include "stopwords.h"
#include "console_input.h"

void print_matched_terms(inverted_index *idx, char *terms[], int termCount, int documentId)
{
    int first = 1;

    printf("   Matched Terms: ");

    for (int i = 0; i < termCount; i++)
    {
        const index_entry *entry = index_lookup(idx, terms[i]);

        if (entry != NULL)
        {
            for (int j = 0; j < entry->postingCount; j++)
            {
                if (entry->postings[j].documentId == documentId)
                {
                    if (first == 0)
                    {
                        printf(", ");
                    }

                    printf("%s", terms[i]);
                    first = 0;
                    break;
                }
            }
        }
    }

    printf("\n");
}

void search_documents(inverted_index *idx, const documents *collection)
{
    if (idx == NULL || collection == NULL)
    {
        printf("Search is not available.\n");
        return;
    }

    char query[1024];
    char *terms[sizeof(query) / 2];
    char *foundTerms[sizeof(query) / 2];

    int termCount = 0;
    int foundCount = 0;
    int topN;

    results search_results;
    search_results.results = NULL;
    search_results.resultCount = 0;

    printf("Enter your search query: ");

    int status = read_console_line(query, sizeof(query));

    if (status != 1)
    {
        printf(status < 0 ? "Query is too long.\n" : "No query entered.\n");
        return;
    }

    int empty = 1;

    for (int i = 0; query[i] != '\0'; i++)
    {
        if (!isspace((unsigned char)query[i]))
        {
            empty = 0;
            break;
        }
    }

    if (empty == 1)
    {
        printf("Please enter a search query.\n");
        return;
    }

    for (int i = 0; query[i] != '\0'; i++)
    {
        if (isalnum((unsigned char)query[i]))
        {
            query[i] = tolower((unsigned char)query[i]);
        }
        else
        {
            query[i] = ' ';
        }
    }

    char *word = strtok(query, " ");

    while (word != NULL)
    {
        if (!is_stopword(word))
        {
            int duplicate = 0;

            for (int i = 0; i < termCount; i++)
            {
                if (strcmp(terms[i], word) == 0)
                {
                    duplicate = 1;
                    break;
                }
            }

            if (duplicate == 0 && termCount < (int)(sizeof(terms) / sizeof(terms[0])))
            {
                terms[termCount] = word;
                termCount++;
            }
        }

        word = strtok(NULL, " ");
    }

    if (termCount == 0)
    {
        printf("No valid keywords to search.\n");
        return;
    }

    clock_t start, end;
    double searchTime;

    start = clock();

    for (int i = 0; i < termCount; i++)
    {
        const index_entry *entry = index_lookup(idx, terms[i]);

        if (entry != NULL)
        {
            foundTerms[foundCount] = terms[i];
            foundCount++;
        }
    }

    printf("\nYour keywords are:\n");

    if (foundCount == 0)
    {
        for (int i = 0; i < termCount; i++)
        {
            printf("[NOT FOUND] %s\n", terms[i]);
        }

        end = clock();

        searchTime = (double)(end - start) / CLOCKS_PER_SEC;

        printf("\nNo matching documents found.\n");
        printf("Search Time: %.6f seconds\n", searchTime);

        return;
    }

    if (foundCount == termCount)
    {
        for (int i = 0; i < termCount; i++)
        {
            printf("%s\n", terms[i]);
        }
    }
    else
    {
        for (int i = 0; i < termCount; i++)
        {
            const index_entry *entry = index_lookup(idx, terms[i]);

            if (entry != NULL)
            {
                printf("[FOUND] %s\n", terms[i]);
            }
            else
            {
                printf("[NOT FOUND] %s\n", terms[i]);
            }
        }
    }

    rank_documents(idx, foundTerms, foundCount, &search_results);
    end = clock();

    searchTime = (double)(end - start) / CLOCKS_PER_SEC;

    printf("\nSearch Time: %.6f seconds\n", searchTime);

    if (search_results.resultCount == 0)
    {
        printf("\nNo matching documents found.\n");
        free(search_results.results);
        return;
    }

    printf("\nEnter the number of top results to display: ");

    if (read_console_int(&topN) != 1 || topN <= 0)
    {
        printf("Invalid number of results.\n");
        free(search_results.results);
        return;
    }

    if (termCount == 1)
    {
        // Single Keywords

        printf("\nMatching documents:\n");
    }
    else
    {
        // Multiple Keywords

        printf("\nMatching documents:\n");
    }

    int displayCount = search_results.resultCount;

    if (displayCount > topN)
    {
        displayCount = topN;
    }

    for (int i = 0; i < displayCount; i++)
    {
        int documentId = search_results.results[i].documentId;

        if (documentId < 0 || documentId >= collection->documentCount)
        {
            printf("Invalid document ID: %d\n", documentId);
            continue;
        }

        printf("%d. Document ID: %d | Filename: %s | Score: %d\n",
            i + 1,
            documentId,
            collection->documents[documentId].filename,
            search_results.results[i].score);

        if (termCount > 1)
        {
            print_matched_terms(idx, foundTerms, foundCount, documentId);
        }
    }

    free(search_results.results);
}
