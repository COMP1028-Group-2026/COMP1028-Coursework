/*
• Assign a deterministic relevance score to each matching document. 
• The minimum scoring method should consider query-term occurrence/frequency in the 
document. 
• Sort matching documents by score in descending order. 
• Handle ties consistently, for example using document ID or file name. 
• Document the scoring formula in the report.
  */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "ranking.h"
#include "inverted_index.h"

void rank_documents(inverted_index *idx , char *queryTerms[] , int termCount, results *output){
  
  if(output == NULL){
    return;
  }
  
  output -> results = NULL;
  output -> resultCount = 0;

  if(idx == NULL){
    return;
  }

  if(queryTerms == NULL || termCount <= 0){
    return;
  }

  const index_entry *entry;

  for(int k = 0; k < termCount; k++){

    if(queryTerms[k] == NULL || queryTerms[k][0] == '\0'){
      continue;
    }

    entry = index_lookup(idx, queryTerms[k]);
    
    if(entry == NULL){
      continue;
    }

    for(int i = 0 ; i < entry->postingCount ; i++){

      int found = 0;

      for(int j = 0 ; j < output->resultCount ; j++){

        if(output->results[j].documentId == entry->postings[i].documentId){
          output->results[j].score += entry->postings[i].termFrequency;
          found = 1;
        }
      }

      if(found == 0){
        
        search_result *temp;
        
        temp = realloc(output->results , (output->resultCount + 1) * sizeof(search_result));

        if(temp == NULL){
          free(output->results);
          output->results = NULL;
          output->resultCount = 0;
          return;
        }

        output->results = temp;
        output->results[output->resultCount].documentId = entry->postings[i].documentId;
        output->results[output->resultCount].score = entry->postings[i].termFrequency;
        output->resultCount++;

      }  
    }   
  }

  // sorting scores (Bubble sort)
  for(int i = 0; i < output->resultCount - 1; i++){

    for(int j = 0; j < output->resultCount - 1 - i; j++){

      //sort by descending order, if equal score sort documentId by ascending order 
      if(output->results[j].score < output->results[j+1].score || 
        (output->results[j].score == output->results[j+1].score && output->results[j].documentId > output->results[j+1].documentId)){

        search_result temp = output->results[j];
        output->results[j] = output->results[j+1];
        output->results[j+1] = temp;
      }
    }
  }
}
