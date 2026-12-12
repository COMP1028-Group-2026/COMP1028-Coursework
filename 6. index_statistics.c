/*
• Display collection statistics such as number of documents and total/unique terms.
• Display useful per-document statistics.
• Display index statistics such as number of unique terms and posting relationships.
• Save search results and/or statistics to report.txt, report.csv, or another clearly
  documented output file.
*/

#include <stdio.h>
#include <string.h>
#include "index_statistics.h"


// Display collection statistics

void table_of_collection_statistics(int documentCount, int totalTerms, int uniqueTerms){

    printf("Collection Statistics\n");
    printf("\nNumber of documents: %d\n", documentCount);
    printf("Total terms: %d\n", totalTerms);
    printf("Unique terms: %d\n", uniqueTerms);
    printf("\n");
}

void display_collection_statistics(documents *docs, int totalTerms, int uniqueTerms){

    if(docs == NULL){
        return;
    }

    table_of_collection_statistics(docs->documentCount, totalTerms, uniqueTerms);
}


// Display useful per-document statistics

void display_document_statistics(documents *docs){

    if(docs == NULL || docs->documents == NULL){
        return;
    }

    printf("\nPer-Document Statistics\n");

    for(int i = 0 ; i < docs->documentCount ; i++){

        printf("\nDocument ID: %d\n", docs->documents[i].documentId);
        printf("File Name: %s\n", docs->documents[i].filename);
        printf("Word Count: %d\n", docs->documents[i].wordCount);
        printf("\n");
    }
}


// Display index statistics

void display_index_statistics(inverted_index *idx){

    if(idx == NULL || (idx->entryCount > 0 && idx->entries == NULL)){
        return;
    }

    int totalPostings = 0;

    for(int i = 0 ; i < idx->entryCount ; i++){
        totalPostings += idx->entries[i].postingCount;
    }

    printf("\nIndex Statistics\n");
    printf("\nNumber of unique terms: %d\n", idx->entryCount);
    printf("Number of posting relationships: %d\n", totalPostings);
}


// Save search results and/or statistics

void save_statistics_report(documents *docs, inverted_index *idx, int totalTerms, int uniqueTerms){

    if(idx == NULL || docs == NULL || (idx->entryCount > 0 && idx->entries == NULL)){
        return;
    }

    FILE *file = fopen("report.txt", "w");

    if(file == NULL){
        printf("Error: Cannot create report.txt\n");
        return;
    }

    // Save collection statistics
    fprintf(file, "* Collection Statistics *\n");
    fprintf(file, "\nNumber of documents: %d\n", docs->documentCount);
    fprintf(file, "Total terms: %d\n", totalTerms);
    fprintf(file, "Unique terms: %d\n", uniqueTerms);
    fprintf(file, "\n");


    // Save index statistics
    int totalPostings = 0;

    for(int i = 0 ; i < idx->entryCount; i++){
        totalPostings += idx->entries[i].postingCount;
    }

    fprintf(file, "\n* Index Statistics *\n");
    fprintf(file, "\nNumber of unique terms: %d\n", idx->entryCount);
    fprintf(file, "Number of posting relationships: %d\n", totalPostings);


    // Save per-document statistics
    fprintf(file, "\n* Per-Document Statistics *\n");

    if(docs->documents != NULL){
        for(int i = 0 ; i < docs->documentCount ; i++){

            fprintf(file, "\nDocument ID: %d\n", docs->documents[i].documentId);
            fprintf(file, "File Name: %s\n", docs->documents[i].filename);
            fprintf(file, "Word Count: %d\n", docs->documents[i].wordCount);
            fprintf(file, "\n");
        }
    }

    int writeFailed = ferror(file);
    int closeStatus = fclose(file);
    
    if (writeFailed || closeStatus != 0) {
        printf("Error: Could not finish writing report.txt.\n");
        return;
    }
    
    printf("Statistics report saved successfully.\n");

}
