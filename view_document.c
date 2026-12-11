#include <stdio.h>
#include "view_document.h"

void viewDocument(const documents *collection, int documentId)
{
    if (collection == NULL)
    {
        printf("Invalid collection.\n");
        return;
    }

    for (int i = 0; i < collection->documentCount; i++)
    {
        if (collection->documents[i].documentId == documentId)
        {
            FILE *file = fopen(collection->documents[i].filename, "r");

            if (file == NULL)
            {
                printf("Cannot open document.\n");
                return;
            }

            printf("\nDocument ID: %d\n", collection->documents[i].documentId);

            printf("Filename: %s\n", collection->documents[i].filename);

            printf("\nContent:\n");
            printf("----------------------------------------\n");

            char line[8192];

            while (fgets(line, sizeof(line), file) != NULL)
            {
                printf("%s", line);
            }

            if (ferror(file)) {
                printf("\nError reading document. The displayed content may be incomplete.\n");
            }
            printf("\n----------------------------------------\n");

            fclose(file);

            return;
        }
    }

    printf("Document not found.\n");
}
