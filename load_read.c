#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#include "common_struct.h"
#include "load_read.h"


FILE* read_file (const char *filePath) {
    FILE *file = fopen(filePath, "r");
    if (file == NULL) {
        printf("Error: Cannot open file: %s\n", filePath);
        return NULL;
    }
        return file;
}

void load (const char *filePath, document *doc) {
    doc->wordCount = 0;
    doc->content = NULL;
    char line[8192];
    FILE *file = read_file(filePath);
    if (file == NULL) {
        return;
    }
    if (strlen(filePath) >= sizeof(doc->filename)){
        printf("Error: Filename exceed the limit!\n");
        fclose(file);
        return;
    }
    strcpy(doc->filename, filePath);
    size_t capacity = 100;
    size_t length = 0;
    doc->content = malloc(capacity);
    if (doc->content == NULL) {
        printf("Error: Memory allocation is failed!\n");
        fclose(file);
        return;
    }
    doc->content[0] = '\0';
    const char *punctuation =  " ,.!?;:\n\t\r()[]{}\"'-_/@#$%&*+=<>\\|~`^";
    while (fgets(line, sizeof(line), file) != NULL) {
        char *word = strtok(line, punctuation);
        while(word != NULL) {
            for (int i = 0; word[i] != '\0'; i++) {
                word[i] = (char)tolower((unsigned char)word[i]);
            }
            size_t wordLength = strlen(word);
            size_t separator = (length > 0) ? 1 : 0;
            if (wordLength > (size_t)-1 - length - separator - 1) {
                printf("Error: Text too large!\n");
                free(doc->content);
                doc->content = NULL;
                fclose(file);
                return;
            }
            size_t needed = length + separator + wordLength + 1;
            if (needed > capacity) {
                size_t newCapacity = capacity;

                while (newCapacity < needed) {
                    if (newCapacity > (size_t)-1 / 2) {
                        newCapacity = needed;
                        break;
                    }
                    newCapacity *= 2;
                }
                char *temp = realloc(doc->content, newCapacity);
                if (temp == NULL) {
                    printf("Error: Memory allocation failed!\n");
                    free(doc->content);
                    doc->content = NULL;
                    fclose(file);
                    return;
                }
                doc->content = temp;
                capacity = newCapacity;
            }
            if (separator) {
                doc->content[length++] = ' ';
            }
            memcpy(doc->content + length, word, wordLength);
            length += wordLength;
            doc->content[length] = '\0';
            doc->wordCount++;
            word = strtok(NULL, punctuation);
        }
    }
    if (ferror(file)) {
        printf("Error reading file: %s\n", filePath);
        free(doc->content);
        doc->content = NULL;
        doc->wordCount = 0;
        fclose(file);
        return;
    }
    if (doc->wordCount == 0) {
        printf("Error: No words found in file: %s\n", filePath);
    }
    fclose(file);
}
int support_different_file(const char *filename) {
    const char *extension = strrchr(filename, '.');
    if (extension == NULL) {
        return 0;
    }
    size_t extensionLength = strlen(extension);
    if (extensionLength == 4 &&
        tolower((unsigned char)extension[1]) == 't' &&
        tolower((unsigned char)extension[2]) == 'x' &&
        tolower((unsigned char)extension[3]) == 't') {
        return 1;
    }

    if (extensionLength == 3 &&
        tolower((unsigned char)extension[1]) == 'm' &&
        tolower((unsigned char)extension[2]) == 'd') {
        return 1;
    }

    return 0;
}

void loadFolder(const char *folderPath, documents *collection) {
    DIR *dir = opendir(folderPath);
    if (dir == NULL) {
        printf("Error: Cannot open folder: %s\n", folderPath);
        return;
    }
    struct dirent *entry;
    char filePath[512];
    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 ||
            strcmp(entry->d_name, "..") == 0) {
            continue;
        }
        int length = snprintf(filePath, sizeof(filePath),
                              "%s/%s", folderPath, entry->d_name);
        if (length < 0 || (size_t)length >= sizeof(filePath)) {
            printf("Error: File path is too long!\n");
            continue;
        }
         struct stat pathInfo;

        if (stat(filePath, &pathInfo) != 0) {
            printf("Error: Cannot access path: %s\n", filePath);
            continue;
        }

        if (S_ISDIR(pathInfo.st_mode)) {
            loadFolder(filePath, collection);
        }

        else if (support_different_file(entry->d_name)) {

            document *temp = realloc(
                collection->documents,
                (collection->documentCount + 1) * sizeof(document)
            );

            if (temp == NULL) {
                printf("Error: Memory allocation failed!\n");
                break;
            }

            collection->documents = temp;

            document *doc =
                &collection->documents[collection->documentCount];

            *doc = (document){0};

            doc->documentId = collection->documentCount;

            load(filePath, doc);

            if (doc->content != NULL) {
                collection->documentCount++;
            }
        }
    }

    closedir(dir);
}

void document_preview(documents *collection, int documentId) {
    if (documentId < 0 || documentId >= collection->documentCount) {
        printf("Error: Invalid Document ID!\n");
        return;
    }
    document *doc = &collection->documents[documentId];
    printf("\n========== Document Preview ==========\n");
    printf("Document ID: %d\n", doc->documentId);
    printf("Filename: %s\n", doc->filename);
    printf("Word Count: %d\n", doc->wordCount);
    FILE *file = read_file(doc->filename);
    if (file == NULL) {
        return;
    }
    printf("\nContent Preview:\n");
    int ch;
    int count = 0;
    while (count < 200 && (ch = fgetc(file)) != EOF) {
        printf("%c", ch);
        count++;
    }

    if (ferror(file)) {
        printf("\nError reading document!\n");
    } else if (count == 0) {
        printf("This document is empty.\n");
    }

    fclose(file);

    printf("\n======================================\n");
}

int load_read(const char *folderPath, documents *collection) {
    loadFolder(folderPath, collection);

    int totalWords = 0;

    for (int i = 0; i < collection->documentCount; i++) {
        totalWords += collection->documents[i].wordCount;
    }

    return totalWords;
}
