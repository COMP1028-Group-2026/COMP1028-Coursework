#include <string.h>
#include "stopwords.h"

static const char *stopwords[] = {
    "a", "an", "the",
    "is", "am", "are", "was", "were",
    "and", "or", "but",
    "in", "on", "at", "to", "of", "for",
    "with", "by", "from", "as",
    "this", "that", "these", "those",
    "it", "its", "he", "she", "they",
    "be", "been", "being"
};

#define NUM_STOPWORDS (sizeof(stopwords) / sizeof(stopwords[0]))

int is_stopword(const char *word)
{
    if (word == NULL){
        return 0;
    }
    for (size_t i = 0; i < NUM_STOPWORDS; i++){
        if(strcmp(word, stopwords[i]) == 0){
            return 1;
        }
    }
    return 0;
}
