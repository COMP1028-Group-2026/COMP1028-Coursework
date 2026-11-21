/*
• Accept a query from the user. 
• Normalize the query using the same basic rules as the documents. 
• Support single-term and multi-term keyword queries. 
• Retrieve documents that match at least one query term. 
• Clearly indicate when no documents match. 
• Display a configurable number of top results, e.g. top 5 or top 10.
*/


#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "inverted_index.h"
#include "common_struct.h"
#include "ranking.h"
#include "stopwords.h"

void search_documents(inverted_index *idx)
{
    char query[100];
    char rankingQuery[100];
    char displayQuery[100];

    results search_results;
    search_results.results = NULL;
    search_results.resultCount = 0;

    int topN;

    printf("Enter your search query: ");
    fgets(query, sizeof(query), stdin);
    
    query[strcspn(query, "\n")] = '\0';
    
    if (query[0] == '\0')
    {
        printf("Please enter a search query.\n");
        return;
    }
    
    int empty = 1;
    
    for(int i = 0; query[i] != '\0'; i++)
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
        if (isalpha((unsigned char)query[i]))
        {
            query[i] = tolower((unsigned char)query[i]);
        }
        else
        {
            query[i] = ' ';
        }
    }

    char *word = strtok (query, " ");

    rankingQuery[0] = '\0';

    while (word != NULL)
    {
        if (!is_stopword(word))
        {
            if (rankingQuery[0] != '\0')
            {
                strcat (rankingQuery, " ");
            }
            strcat (rankingQuery, word);
        }

        word = strtok (NULL, " ");
    }

    strcpy(displayQuery, rankingQuery);

    if (rankingQuery[0] == '\0')
    {
        printf("No valid keywords to search.\n");
        return;
    }

    printf("Your keywords are:\n");

    word = strtok(displayQuery, " ");

    while (word != NULL)
    {
        printf("%s\n", word);
        word = strtok(NULL, " ");
    }

    printf("\nEnter the number of top results to display: ");

    if (scanf("%d", &topN) != 1 || topN <= 0)
    {
        printf("Invalid number of results.\n");

        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);

        return;
    }

    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);

    rank_documents(idx, rankingQuery, &search_results);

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
            printf("Document ID: %d | Score: %d\n", 
                search_results.results[i].documentId, search_results.results[i].score);
        }
    }

    free(search_results.results);
}
