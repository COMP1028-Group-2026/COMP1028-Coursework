#include <stdio.h>
#include <stdlib.h>
#include "common_struct.h"
#include "load_read.h"
#include "inverted_index.h"
#include "search.h"
#include "index_statistics.h"
#include "view_document.h"
#include "console_input.h"

int main(int argc, char *argv[])
{
    if (argc > 2) {
        fprintf(stderr, "Usage: %s [collection-list]\n", argv[0]);
        return EXIT_FAILURE;
    }
    const char *manifestPath = argc == 2 ? argv[1] : "collection.txt";
    int choice = 0;

    documents collection = {0};
    inverted_index *idx = NULL;

    do
    {
        printf("\n==============================\n");
        printf("    Document Search Engine\n");
        printf("==============================\n");

        printf("\n         Main Menu\n\n");

        printf("1. Load Collection\n");
        printf("2. Build Index\n");
        printf("3. Show Statistics\n");
        printf("4. Search\n");
        printf("5. View Document\n");
        printf("6. Save Statistics Report\n");
        printf("7. Exit\n");

        printf("\nEnter choice: ");
        int inputStatus = read_console_int(&choice);
        if (inputStatus == 0) {
            printf("\nExiting program...\n");
            break;
        }
        if (inputStatus < 0) {
            printf("Invalid input.\n");
            continue;
        }

        switch (choice)
        {
            case 1:
            {
                if (collection.documentCount > 0){
                    printf("Collection already loaded.\n");
                    break;
                }

                int totalWords = load_read(manifestPath, &collection);

                if (collection.documentCount == 0){
                    printf("No documents loaded.\n");
                }
                else{
                    printf("\nCollection loaded successfully.\n");
                    printf("Total documents loaded: %d\n",collection.documentCount);
                    printf("Total words: %d\n", totalWords);
                }
                break;
            }


            case 2:
                if (collection.documentCount == 0){
                    printf("Please load the collection first.\n");
                    break;
                }

                if (idx != NULL){
                    printf("Index already built.\n");
                    break;
                }

                idx = index_create();

                if (idx == NULL){
                    printf("Failed to create index.\n");
                    break;
                }

                if (index_build(idx, &collection) != 0){
                    printf("Failed to build index.\n");
                    index_free(idx);
                    idx = NULL;
                    break;
                }

                printf("Index built successfully!\n");
                break;


            case 3:
                if (collection.documentCount == 0){
                    printf("Please load the collection first.\n");
                    break;
                }

                if (idx == NULL){
                    printf("Please build the index first.\n");
                    break;
                }

                display_collection_statistics(&collection, index_total_terms(idx), idx->entryCount);
                display_document_statistics(&collection);
                display_index_statistics(idx);

                break;


            case 4:
                if (idx == NULL){
                    printf("Please build the index first.\n");
                    break;
                }

                search_documents(idx, &collection);
                break;


            case 5:
            {
                if (collection.documentCount == 0){
                    printf("Please load the collection first.\n");
                    break;
                }

                int documentId;

                printf("Enter Document ID: ");

                if (read_console_int(&documentId) != 1) {
                    printf("Invalid Document ID.\n");
                    break;
                }

                viewDocument(&collection, documentId);
                break;
            }


            case 6:
                if (collection.documentCount == 0){
                    printf("Please load the collection first.\n");
                    break;
                }

                if (idx == NULL){
                    printf("Please build the index first.\n");
                    break;
                }

                save_statistics_report(&collection, idx, index_total_terms(idx), idx->entryCount);
                break;


            case 7:
                printf("Exiting program...\n");
                break;


            default:
                printf("Invalid choice. Try again.");
        }

    } while (choice != 7);

    if (idx != NULL){
        index_free(idx);
    }

    for (int i = 0; i < collection.documentCount; i++){
        free(collection.documents[i].content);
    }

    free(collection.documents);

    return 0;
}
