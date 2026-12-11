#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#include "search.h" 
#include "common_struct.h"
#include "inverted_index.h"
#include "ranking.h"
#include "stopwords.h"  
#include "console_input.h"

void search_documents(inverted_index *idx, const documents *collection)
{
    if (idx == NULL || collection == NULL)
    {
        printf("Search is not available.\n");
        return;
    }

    char query[1024];
    char *terms[sizeof(query) / 2 ];
    int termCount = 0;

    results search_results;
    search_results.results = NULL;
    search_results.resultCount = 0;

    int topN;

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
    
    const char *punctuation = " ,.!?;:\n\t\r()[]{}\"'-_/@#$%&*+=<>\\|~`^";

    for (int i = 0; query[i] != '\0'; i++)
    {
        if (strchr(punctuation, query[i]) != NULL)
        {
            query[i] = ' ';
        }
        else
        {
            query[i] = tolower((unsigned char)query[i]);
        }
    }

    char *word = strtok (query, " ");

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

            if (duplicate == 0)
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

    printf("Your keywords are:\n");

    for (int i = 0; i < termCount; i++)
    {
        printf("%s\n", terms[i]);
    }

    printf("\nEnter the number of top results to display: ");

    if (read_console_int(&topN) != 1 || topN <= 0)
    {
        printf("Invalid number of results.\n");
        return;
    }

    rank_documents(idx, terms, termCount, &search_results);

    if (search_results.resultCount ==0)
    {
        printf("\nNo matching documents found.\n");
    }
    else 
    {
        printf("\nMatching documents: \n");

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

            printf("%d. Document ID: %d | Filename: %s | Score: %d\n", i + 1,
                documentId, 
                collection->documents[documentId].filename, 
                search_results.results[i].score);
        }
    }

    free(search_results.results);
}
