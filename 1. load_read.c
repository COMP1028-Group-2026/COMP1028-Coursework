/*
• Load multiple .txt documents from a specified folder or configured input collection. 
• Process a collection containing at least 50 documents and at least 100,000 words in total (unless 
   an alternative corpus is specified by the module convenor). 
• Preferably English only (can be multi-language which is an optional advanced feature). 
• Read documents using standard C file-processing functions. 
• Assign or maintain a unique document ID for each document. 
• Handle missing, empty or unreadable files without crashing. 
• Store sufficient metadata to identify a retrieved document.
*/
#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>
#include<windows.h>
#include"common_struct.h"

FILE* read (const char *filePath) {
    FILE *file = fopen(filePath, "r");
    if (file == NULL) {
        printf("cant open \n");
        return NULL;
    }else {
        printf("file opened successfully\n");
        return file;
    }
}

void load (const char *filePath, document *doc) {
    doc->wordCount = 0;
    doc->content = NULL;
    char line[8192];
    FILE *file = read(filePath);
    if (file == NULL) {
        return;
    }
    if (strlen(filePath) >= sizeof(doc->filename)){
        printf("Filename exceed the limit\n");
        fclose(file);
        return;
    }
    strcpy(doc->filename, filePath);
    size_t capacity = 100;
    size_t length = 0;
    doc->content = malloc(capacity);
    if (doc->content == NULL) {
        printf("Memory allocation is failed\n");
        fclose(file);
        return;
    }
    doc->content[0] = '\0';
    const char *punctuation =  " ,.!?;:\n\t\r()[]{}\"'-_/@#$%&*+=<>\\|~`^";
    while (fgets(line, sizeof(line), file) != NULL) {
        char *word = strtok(line, punctuation);
        while(word != NULL) {
            for (int i = 0; word[i] != '\0'; i++) {
                word[i] = (char)tolower(word[i]);
            }
            size_t wordLength = strlen(word);
            size_t separator = (length > 0) ? 1 : 0;
            if (wordLength > (size_t)-1 - length - separator - 1) {
                printf("text too large\n");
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
                    printf("memory allocation failed\n");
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
            printf("%s\n", word);
            doc->wordCount++;
            word = strtok(NULL, punctuation);
        }
    }
    fclose(file);
    printf("Total words: %d\n", doc->wordCount);
}

void loadFolder(const char *folderPath, documents *collection){
    char searchPath[512];
    char filePath[512];
    WIN32_FIND_DATAA fileData;
    HANDLE hFind;
    snprintf(searchPath, sizeof(searchPath), "%s\\*.txt", folderPath);
    hFind = FindFirstFileA(searchPath, &fileData);
    if (hFind == INVALID_HANDLE_VALUE){
        printf("Cannot find txt files in folder\n");
        return;
    }
    do{
        if (!(fileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)){
            snprintf(filePath, sizeof(filePath),
                     "%s\\%s", folderPath, fileData.cFileName);
            document *temp = realloc(
                collection->documents,
                (collection->documentCount + 1) * sizeof(document)
            );
            if (temp == NULL){
                printf("Memory allocation failed\n");
                break;
            }
            collection->documents = temp;
            document *doc = &collection->documents[collection->documentCount];
            *doc = (document){0};
            doc->documentId = collection->documentCount;
            load(filePath, doc);
            if (doc->content != NULL){
                collection->documentCount++;
                printf("Loaded: %s\n", fileData.cFileName);
            }
        }
    } 
    while (FindNextFileA(hFind, &fileData));
    FindClose(hFind);
}

int main(void){
    documents collection = {0};
    loadFolder("documents", &collection);
    printf("\nTotal documents: %d\n", collection.documentCount);
    int totalWords = 0;
    for (int i = 0; i < collection.documentCount; i++){
        totalWords += collection.documents[i].wordCount;
        printf("\nDocument ID: %d\n",
               collection.documents[i].documentId);
        printf("Filename: %s\n",
               collection.documents[i].filename);
        printf("Word Count: %d\n",
               collection.documents[i].wordCount);
    }
    printf("\nTotal words in collection: %d\n", totalWords);
    for (int i = 0; i < collection.documentCount; i++){
        free(collection.documents[i].content);
    }
    free(collection.documents);
    return 0;
}
