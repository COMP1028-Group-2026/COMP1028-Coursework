#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "search.h"
#include "common_struct.h"
#include "inverted_index.h"
#include "ranking.h"
#include "stopwords.h"
#include "console_input.h"

#define RANKING_RUNS 1000

static int contains_phrase(const char *content, const char *phrase)
{
    if (content == NULL)
    {
        return 0;
    }

    size_t length = strlen(phrase);

    for (const char *match = strstr(content, phrase); match != NULL;
         match = strstr(match + 1, phrase))
    {
        if ((match == content || match[-1] == ' ') &&
            (match[length] == '\0' || match[length] == ' '))
        {
            return 1;
        }
    }

    return 0;
}

static void print_matched_terms(const inverted_index *idx, char *terms[],
                                int termCount, int documentId)
{
    int first = 1;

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
                if (!first)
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

void search_documents(inverted_index *idx, const documents *collection)
{
    if (idx == NULL || collection == NULL)
    {
        puts("Search is not available.");
        return;
    }

    char query[1024];
    char phrase[sizeof(query)];
    char *terms[sizeof(query) / 2];
    char *foundTerms[sizeof(query) / 2];
    int termFound[sizeof(query) / 2];

    size_t phraseLength = 0;
    int termCount = 0;
    int foundCount = 0;
    int hasStopword = 0;

    printf("Enter your search query: ");

    int status = read_console_line(query, sizeof(query));

    if (status != 1)
    {
        puts(status < 0 ? "Query is too long." : "No query entered.");
        return;
    }

    int hasInput = 0;

    for (size_t i = 0; query[i] != '\0'; i++)
    {
        unsigned char character = (unsigned char)query[i];

        if (!isspace(character))
        {
            hasInput = 1;
        }

        query[i] = isalnum(character) ? (char)tolower(character) : ' ';
    }

    if (!hasInput)
    {
        puts("Please enter a search query.");
        return;
    }

    for (char *word = strtok(query, " "); word != NULL;
         word = strtok(NULL, " "))
    {
        if (is_stopword(word))
        {
            if (!hasStopword)
            {
                putchar('\n');
            }

            printf("%s [Stopword]\n", word);
            hasStopword = 1;
            continue;
        }

        int duplicate = 0;

        for (int i = 0; i < termCount; i++)
        {
            if (strcmp(terms[i], word) == 0)
            {
                duplicate = 1;
                break;
            }
        }

        if (duplicate)
        {
            continue;
        }

        if (termCount > 0)
        {
            phrase[phraseLength++] = ' ';
        }

        size_t wordLength = strlen(word);
        memcpy(phrase + phraseLength, word, wordLength);
        phraseLength += wordLength;

        terms[termCount++] = word;
    }

    phrase[phraseLength] = '\0';

    if (termCount == 0)
    {
        puts("No valid keywords to search.");
        return;
    }

    for (int i = 0; i < termCount; i++)
    {
        const index_entry *entry = index_lookup(idx, terms[i]);
        termFound[i] = entry != NULL && entry->postingCount > 0;

        if (termFound[i])
        {
            foundTerms[foundCount++] = terms[i];
        }
    }

    if (termCount == 1 && foundCount == 0)
    {
        puts("\nNo matching documents found.");
        return;
    }

    if (foundCount < termCount)
    {
        if (!hasStopword)
        {
            putchar('\n');
        }

        for (int i = 0; i < termCount; i++)
        {
            printf("%s [%s]\n", terms[i],
                   termFound[i] ? "Found" : "Not Found");
        }

        if (foundCount == 0)
        {
            puts("\nNo matching documents found.");
            return;
        }
    }

    if (hasStopword || foundCount < termCount)
    {
        printf("\nKeywords:");

        for (int i = 0; i < foundCount; i++)
        {
            printf("%s%s", i == 0 ? " " : ", ", foundTerms[i]);
        }

        putchar('\n');
    }
    else
    {
        puts("\nYour keywords are:");

        if (termCount > 1)
        {
            puts(phrase);
        }

        for (int i = 0; i < termCount; i++)
        {
            puts(terms[i]);
        }
    }

    int topN;
    printf("\nEnter the number of top results to display: ");

    if (read_console_int(&topN) != 1 || topN <= 0)
    {
        puts("Invalid number of results.");
        return;
    }

    results searchResults = {0};
    double totalTicks = 0.0;

    for (int run = 0; run < RANKING_RUNS; run++)
    {
        results ranked = {0};

        clock_t start = clock();
        rank_documents(idx, foundTerms, foundCount, &ranked);
        clock_t end = clock();

        if (ranked.resultCount == 0)
        {
            free(ranked.results);
            free(searchResults.results);
            puts("Unable to rank search results.");
            return;
        }

        totalTicks += (double)(end - start);

        if (run == 0)
        {
            searchResults = ranked;
        }
        else
        {
            free(ranked.results);
        }
    }

    double averageTime = totalTicks / RANKING_RUNS / CLOCKS_PER_SEC;
    printf("\nAverage Ranking Time (%d runs): %.9f seconds\n",
           RANKING_RUNS, averageTime);

    int displayCount = searchResults.resultCount;

    if (displayCount > topN)
    {
        displayCount = topN;
    }

    printf("\nTop %d results:\n", displayCount);
    printf("%-5s %-40s %6s  %11s",
           "Rank", "File Path", "Score", "Document ID");

    if (termCount > 1)
    {
        printf("  Matched Terms");
    }

    putchar('\n');

    int displayed = 0;
    int prioritizePhrase = termCount > 1 && foundCount == termCount;

    /* Keep the score order within the phrase and keyword groups. */
    for (int pass = prioritizePhrase; pass >= 0 && displayed < displayCount; pass--)
    {
        for (int i = 0; i < searchResults.resultCount && displayed < displayCount; i++)
        {
            const search_result *result = &searchResults.results[i];
            int documentId = result->documentId;

            if (documentId < 0 || documentId >= collection->documentCount)
            {
                continue;
            }

            const document *doc = &collection->documents[documentId];
            int phraseMatched =
                prioritizePhrase && contains_phrase(doc->content, phrase);

            if (phraseMatched != pass)
            {
                continue;
            }

            displayed++;
            printf("%-5d %-40s %6d  %11d",
                   displayed, doc->filename, result->score, documentId);

            if (termCount > 1)
            {
                printf("  ");

                if (phraseMatched)
                {
                    printf("%s", phrase);
                }
                else
                {
                    print_matched_terms(idx, foundTerms, foundCount, documentId);
                }
            }

            putchar('\n');
        }
    }

    free(searchResults.results);
}
