#include <stdio.h>
#include <stdlib.h>
#include "common_struct.h"
#include "console_input.h"
#include "index_statistics.h"
#include "inverted_index.h"
#include "load_read.h"
#include "search.h"
#include "view_document.h"

static void print_menu(void)
{
    puts("\n=== Document Search Engine ===");
    puts("1. Load Collection");
    puts("2. Build Index");
    puts("3. Show Statistics");
    puts("4. Search");
    puts("5. View Document");
    puts("6. Save Statistics Report");
    puts("7. Exit");
    printf("\nEnter choice: ");
}

static void free_collection(documents *collection)
{
    for (int i = 0; i < collection->documentCount; i++) {
        free(collection->documents[i].content);
    }

    free(collection->documents);
}

int main(void)
{
    documents collection = {0};
    inverted_index *idx = NULL;
    int choice = 0;

    do {
        print_menu();

        int inputStatus = read_console_int(&choice);

        if (inputStatus == 0) {
            puts("\nExiting program...");
            break;
        }

        if (inputStatus == -2) {
            puts("Input is empty. Please enter a menu choice.");
            continue;
        }

        if (inputStatus < 0) {
            puts("Invalid input. Please enter a number.");
            continue;
        }

        switch (choice) {
            case 1: {
                if (collection.documentCount > 0) {
                    puts("Collection already loaded.");
                    break;
                }

                int totalWords = load_read("bbcsport", &collection);

                if (collection.documentCount == 0) {
                    puts("No documents loaded.");
                } else {
                    printf("Documents loaded: %d\n", collection.documentCount);
                    printf("Total words: %d\n", totalWords);
                }

                break;
            }

            case 2:
                if (collection.documentCount == 0) {
                    puts("Please load the collection first (option 1).");
                    break;
                }

                if (idx != NULL) {
                    puts("Index already built.");
                    break;
                }

                idx = index_create();

                if (idx == NULL) {
                    puts("Failed to create index.");
                    break;
                }

                if (index_build(idx, &collection) != 0) {
                    puts("Failed to build index.");
                    index_free(idx);
                    idx = NULL;
                    break;
                }

                puts("Index built successfully.");
                break;

            case 3:
                if (collection.documentCount == 0) {
                    puts("Please load the collection first (option 1).");
                    break;
                }

                if (idx == NULL) {
                    puts("Collection is loaded. Please build the index first (option 2).");
                    break;
                }

                display_collection_statistics(&collection, index_total_terms(idx), idx->entryCount);
                display_document_statistics(&collection);
                display_index_statistics(idx);
                break;

            case 4:
                if (collection.documentCount == 0) {
                    puts("Please load the collection first (option 1).");
                    break;
                }

                if (idx == NULL) {
                    puts("Collection is loaded. Please build the index first (option 2).");
                    break;
                }

                search_documents(idx, &collection);
                break;

            case 5: {
                if (collection.documentCount == 0) {
                    puts("Please load the collection first (option 1).");
                    break;
                }

                int documentId;
                printf("Enter Document ID: ");

                int idStatus = read_console_int(&documentId);

                if (idStatus == -2) {
                    puts("Input is empty. Please enter a document ID.");
                    break;
                }

                if (idStatus != 1) {
                    puts("Invalid Document ID.");
                    break;
                }

                viewDocument(&collection, documentId);
                break;
            }

            case 6:
                if (collection.documentCount == 0) {
                    puts("Please load the collection first (option 1).");
                    break;
                }

                if (idx == NULL) {
                    puts("Collection is loaded. Please build the index first (option 2).");
                    break;
                }

                save_statistics_report(&collection, idx, index_total_terms(idx), idx->entryCount);
                break;

            case 7:
                break;

            default:
                puts("Invalid choice. Please enter a number from 1 to 7.");
                break;
        }
    } while (choice != 7);

    index_free(idx);
    free_collection(&collection);

    puts("Program exited successfully.");
    return 0;
}
