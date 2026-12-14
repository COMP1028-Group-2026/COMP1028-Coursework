#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
    char currentFolder[512] = "";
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
                puts("\n1. Load default collection (documents)");
                puts("2. Load from another folder");
                puts("0. Back to main menu");
                printf("Enter choice: ");

                int loadChoice;
                int loadStatus = read_console_int(&loadChoice);

                if (loadStatus == 0 || (loadStatus == 1 && loadChoice == 0)) {
                    break;
                }

                if (loadStatus == -2) {
                    puts("Input is empty. Please enter a load option.");
                    break;
                }

                if (loadStatus != 1 || (loadChoice != 1 && loadChoice != 2)) {
                    puts("Invalid load option.");
                    break;
                }

                char folderPath[512];
                const char *path = "documents";

                if (loadChoice == 2) {
                    printf("Enter a project folder name or a full path: ");
                    int pathStatus = read_console_line(folderPath, sizeof(folderPath));

                    if (pathStatus != 1) {
                        puts(pathStatus == -1 ? "Folder path is too long." :
                                                "No folder path was entered.");
                        break;
                    }

                    folderPath[strcspn(folderPath, "\r\n")] = '\0';

                    if (folderPath[strspn(folderPath, " \t")] == '\0') {
                        puts("Input is empty. Please enter a folder path.");
                        break;
                    }

                    path = folderPath;
                }

                documents newCollection = {0};
                int totalWords = load_read(path, &newCollection);

                if (newCollection.documentCount == 0) {
                    free_collection(&newCollection);
                    puts("No documents loaded.");

                    if (collection.documentCount > 0) {
                        puts("Current collection kept.");
                    }

                    break;
                }

                index_free(idx);
                idx = NULL;
                free_collection(&collection);
                collection = newCollection;

                snprintf(currentFolder, sizeof(currentFolder), "%s", path);

                printf("\nDocuments loaded: %d\n", collection.documentCount);
                printf("Total words: %d\n", totalWords);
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

                printf("Index built successfully for folder: %s\n", currentFolder);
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
