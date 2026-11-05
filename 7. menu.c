//not finalise yet just a 大概😘😘😘


#include <stdio.h>

int main(void)
{
    int choice;

    do {
        printf("\n==============================\n");
        printf("    Document Search Engine\n");
        printf("==============================\n");
        puts(" ");
        printf("%20s\n","Main Menu\n");

        printf("1. Load Collection\n");
        printf("2. Build Index\n");
        printf("3. Show Statistics\n");
        printf("4. Search\n");
        printf("5. View Document\n");
        printf("6. Save Results/Report\n");
        printf("7. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Load Collection selected...\n");
                break;

            case 2:
                printf("Build Index selected...\n");
                break;

            case 3:
                printf("Show Statistics selected...\n");
                break;

            case 4:
                printf("Search selected...\n");
                break;

            case 5:
                printf("View Document selected...\n");
                break;

            case 6:
                printf("Save Results/Report selected...\n");
                break;

            case 7:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 7);

    return 0;
}
