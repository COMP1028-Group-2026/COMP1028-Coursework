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

}

int calculate_total_terms(documents *docs){

    int totalTerms = 0;

    if(docs == 0){
        return 0;
    }

    for(int i = 0; i < docs->documentCount; i++){
        totalTerms += docs->documents[i].wordCount;
    }
    return totalTerms;

}

int calculate_unique_terms(inverted_index *idx){

    if(idx == 0){
        return 0;
    }
    return idx->entryCount;

}

void display_collection_statistics(documents *docs, inverted_index *idx){

    int documentCount = 0;
    int totalTerms = 0;
    int uniqueTerms = 0;

    if(docs == 0){
        return;
    }

    documentCount = docs->documentCount;
    totalTerms = calculate_total_terms(docs);
    uniqueTerms = calculate_unique_terms(idx);

    table_of_collection_statistics(documentCount, totalTerms, uniqueTerms);

}


// Display useful per-document statistics

void display_document_statistics(documents *docs){

    if(docs == 0){
        return;
    }

    printf("\nPer-Document Statistics\n");

    for(int i = 0 ; i < docs->documentCount ; i++){

        printf("\nDocument ID: %d\n", docs->documents[i].documentId);
        printf("File Name: %s\n", docs->documents[i].filename);
        printf("Word Count: %d\n", docs->documents[i].wordCount);

    }
}


// Display index statistics

void display_index_statistics(inverted_index *idx){

    int totalPostings = 0;

    if(idx == 0){
        return;
    }

    for(int i = 0 ; i < idx->entryCount ; i++){

        totalPostings += idx->entries[i].postingCount;

    }

    printf("\nIndex Statistics\n");
    printf("\nNumber of unique terms: %d\n", idx->entryCount);
    printf("Number of posting relationships: %d\n", totalPostings);

}


// Save search results and/or statistics

void save_statistics_report(documents *docs, inverted_index *idx){

    FILE *fp;

    int totalTerms = 0;
    int uniqueTerms = 0;
    int totalPostings = 0;

    if(docs == 0){
        return;
    }

    fp = fopen("report.txt", "w");

    if(fp == 0){
        printf("Unable to create report.txt\n");
        return;
    }

    totalTerms = calculate_total_terms(docs);
    uniqueTerms = calculate_unique_terms(idx);

    fprintf(fp, "Collection Statistics\n");
    fprintf(fp, "\nNumber of documents: %d\n", docs->documentCount);
    fprintf(fp, "Total terms: %d\n", totalTerms);
    fprintf(fp, "Unique terms: %d\n", uniqueTerms);
    fprintf(fp, "\n");


    fprintf(fp, "\nPer-Document Statistics\n");

    for(int i = 0 ; i < docs->documentCount ; i++){

        fprintf(fp, "\nDocument ID: %d\n", docs->documents[i].documentId);
        fprintf(fp, "File Name: %s\n", docs->documents[i].filename);
        fprintf(fp, "Word Count: %d\n", docs->documents[i].wordCount);
        fprintf(fp, "\n");
    }


    if(idx != 0){

        for(int i = 0 ; i < idx->entryCount; i++){
            totalPostings += idx->entries[i].postingCount;
        }
    }

    fprintf(fp, "\nIndex Statistics\n");
    fprintf(fp, "\nNumber of unique terms: %d\n", uniqueTerms);
    fprintf(fp, "Number of posting relationships: %d\n", totalPostings);

fclose(fp);
printf("Statistics report saved successfully.\n");

}
