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

#define TEST_RUNS 1000

static const char *get_filename(const char *path)
{
    const char *slash = strrchr(path, '/');

    if (slash != NULL)
    {
        path = slash + 1;
    }
    
    const char *backslash = strrchr(path, '\\');

    if (backslash != NULL)
    {
        path = backslash + 1;
    }   

    return path;
}

static int contains_phrase(const char *content, const char *phrase)
{
    if (content == NULL || phrase == NULL || phrase[0] == '\0')
    {
        return 0;
    }

    size_t length = strlen(phrase);
    const char *match = strstr(content, phrase);

    while (match != NULL)
    {
        int startsAtWord = match == content || match[-1] == ' ';
        int endsAtWord = match[length] == '\0' || match[length] == ' ';

        if (startsAtWord && endsAtWord)
        {
            return 1;
        }

        match = strstr(match + 1, phrase);
    }

    return 0;
}

static int print_matched_terms(const inverted_index *idx, char *terms[], int termCount, int documentId)
{

    int printedLength = 0;

    for (int i = 0; i < termCount; i++)
    {
        const index_entry *entry = index_lookup(idx, terms[i]);

        if (entry == NULL)
        {
            continue;
        }

        for (int j = 0; j < entry->postingCount; j++)
        {
            if (entry->postings[j].documentId == documentId)
            {
                if (printedLength > 0)
                {
                    fputs(", ", stdout);
                    printedLength += 2;
                }

                fputs(terms[i], stdout);
                printedLength += (int)strlen(terms[i]);
                break;
            }
        }
    }

    return printedLength;
}

void search_documents(inverted_index *idx, const documents *collection)
{
    if (idx == NULL || collection == NULL)
    {
        printf("Search is not available.\n");
        return;
    }

    char query[1024];
    char phrase[sizeof(query)] = "";
    char *terms[sizeof(query) / 2 ];
    int termCount = 0;
    int phraseCount = 0;
    size_t phraseLength = 0;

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
        if (phraseCount > 0)
        {
            phrase[phraseLength++] = ' ';
        }

        size_t wordLength = strlen(word);

        memcpy(phrase + phraseLength, word, wordLength);

        phraseLength += wordLength;
        phraseCount++;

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

    phrase[phraseLength] = '\0';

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

    clock_t start, end;
    double totalTime;
    double averageTime;

    totalTime = 0.0;

    for (int i = 0; i < TEST_RUNS; i++)
    {
        results test_results;
        test_results.results = NULL;
        test_results.resultCount = 0;

        start = clock();

        rank_documents(idx, terms, termCount, &test_results);

        end = clock();

        totalTime += ((double)(end - start)) / CLOCKS_PER_SEC;

        free(test_results.results);
    }

    averageTime = totalTime / TEST_RUNS;

    printf("\nAverage Search Time (%d runs): %.9f seconds\n", TEST_RUNS, averageTime);

    rank_documents(idx, terms, termCount, &search_results);

        if (search_results.resultCount == 0)
    {
        printf("\nNo matching documents found.\n");
    }
    else
    {
        printf("\nMatching documents:\n");

        int displayed = 0;

        if (phraseCount >= 2)
        {
            // Multiple keywords

            printf("%-6s %-12s %-25s %-10s %-30s %-15s\n",
                "Rank", "Document ID", "Filename", "Score",
                "Matched Terms", "Phrase Match");

            printf("---------------------------------------------------------------------------------------------------------------\n");

            for (int pass = 0; pass < 2 && displayed < topN; pass++)
            {
                for (int i = 0; i < search_results.resultCount && displayed < topN; i++)
                {
                    int documentId = search_results.results[i].documentId;

                    if (documentId < 0 || documentId >= collection->documentCount)
                    {
                        continue;
                    }

                    int phraseMatch = contains_phrase(
                        collection->documents[documentId].content, phrase);

                    if (pass == 0 && !phraseMatch)
                    {
                        continue;
                    }

                    if (pass == 1 && phraseMatch)
                    {
                        continue;
                    }

                    displayed++;

                    printf("%-6d %-12d %-25s %-10d ",
                        displayed,
                        documentId,
                        get_filename(collection->documents[documentId].filename),
                        search_results.results[i].score);

                    int matchedLength = print_matched_terms(idx, terms, termCount, documentId);

                    printf("%*s %-15s\n",
                        matchedLength < 30 ? 30 - matchedLength : 1,
                        "",
                        phraseMatch ? "Yes" : "No");
                }
            }
        }
        else
        {
            // Single keyword

            printf("%-6s %-12s %-25s %-10s %-30s\n",
                "Rank", "Document ID", "Filename", "Score", "Matched Terms");

            printf("---------------------------------------------------------------\n");

            for (int i = 0; i < search_results.resultCount && displayed < topN; i++)
            {
                int documentId = search_results.results[i].documentId;

                if (documentId < 0 || documentId >= collection->documentCount)
                {
                    continue;
                }

                displayed++;

                printf("%-6d %-12d %-25s %-10d ",
                    displayed,
                    documentId,
                    get_filename(collection->documents[documentId].filename),
                    search_results.results[i].score);

                print_matched_terms(idx, terms, termCount, documentId);

                printf("\n");
            }
        }
    }

    free(search_results.results);
}
