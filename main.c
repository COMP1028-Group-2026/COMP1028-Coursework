#include <stdio.h>
#include <stdlib.h>
#include "common_struct.h"
#include "document_loader.h"
#include "inverted_index.h"
#include "search.h"
#include "index_statistics.h"
#include "view_document.h"

int main(void)
{
    int choice;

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
        printf("6. Save Results/Report\n");
        printf("7. Exit\n");

        printf("\nEnter choice: ");
        int inputStatus = scanf("%d", &choice);
        
        if (inputStatus == EOF){
            printf("\nExiting program...\n");
            break;
        }
        if (inputStatus != 1){
            printf("Invalid input.\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }

            choice = 0;
            continue;
        }

        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
        }

        switch (choice)
        {
            case 1:
                if (collection.documentCount > 0){
                printf("Collection already loaded.\n");
                break;
                }
                
                loadFolder("documents", &collection);
                if (collection.documentCount == 0){
                    printf("No documents loaded.\n");
                }
                else{
                    printf("\nCollection loaded successfully.\n");
                    printf("Total documents loaded: %d\n",collection.documentCount);
                }
                break;
                
                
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
                display_collection_statistics(&collection, idx);
                display_document_statistics(&collection);
                display_index_statistics(idx);
                
                break;


            case 4:
                if (idx == NULL){
                    printf("Please build the index first.\n");
                    break;
                }
                search_documents(idx);
                break;


            case 5:
            {
                if (collection.documentCount == 0){
                    printf("Please load the collection first.\n");
                    break;
                }
                
                int documentId;
                printf("Enter Document ID: ");
                if (scanf("%d", &documentId) != 1){
                    printf("Invalid Document ID.\n");
                    
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF){
                    }
                    break;
                }
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF){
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
                
                save_statistics_report(&collection, idx);
                break;

            case 7:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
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
