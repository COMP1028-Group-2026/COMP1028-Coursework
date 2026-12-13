#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "../inverted_index.h"

int main(void)
{
    // test 1: index_add and index_lookup
    inverted_index *idx = index_create();
    assert(idx != NULL);

    index_add(idx, "energy", 0);
    index_add(idx, "solar", 0);
    index_add(idx, "energy", 0);
    index_add(idx, "energy", 1);

    const index_entry *e = index_lookup(idx, "energy");
    assert(e != NULL);
    assert(e->postingCount == 2);
    assert(e->postings[0].documentId == 0);
    assert(e->postings[0].termFrequency == 2);
    assert(e->postings[1].documentId == 1);
    assert(e->postings[1].termFrequency == 1);

    assert(index_lookup(idx, "solar")->postingCount == 1);
    assert(index_lookup(idx, "banana") == NULL);
    assert(idx->entryCount == 2);

    // test 2: invalid input is rejected
    assert(index_add(idx, "", 0) == -1);
    assert(index_add(idx, NULL, 0) == -1);
    assert(index_add(NULL, "energy", 0) == -1);
    assert(index_lookup(NULL, "energy") == NULL);
    assert(idx->entryCount == 2);

    index_free(idx);

    // test 3: index_build and index_total_terms
    document docs[2];
    memset(docs, 0, sizeof(docs));
    docs[0].documentId = 0;
    docs[0].content = "the solar energy solar";
    docs[1].documentId = 1;
    docs[1].content = "wind energy";

    documents collection;
    memset(&collection, 0, sizeof(collection));
    collection.documents = docs;
    collection.documentCount = 2;

    inverted_index *idx2 = index_create();
    assert(idx2 != NULL);
    assert(index_build(idx2, &collection) == 0);

    assert(index_lookup(idx2, "the") == NULL);                     
    assert(index_lookup(idx2, "solar")->postings[0].termFrequency == 2);
    assert(index_lookup(idx2, "energy")->postingCount == 2);       
    assert(index_lookup(idx2, "wind")->postings[0].documentId == 1);
    assert(idx2->entryCount == 3);                                 
    assert(index_total_terms(idx2) == 5);                          

    index_free(idx2);

    printf("All tests passed.\n");
    
    return 0;
}