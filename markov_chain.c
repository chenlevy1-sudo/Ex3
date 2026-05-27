#include "markov_chain.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "linked_list.h"
#define MAX_LINE_LENGTH 1024
/**
 * Get random number between 0 and max_number [0, max_number).
 * @param max_number
 * @return Random number
 */
int get_random_number(int max_number)
{
    return rand() % max_number;
}
/**
 * Initializes the Markov chain by allocating memory for the database (a linked list).
 * Returns EXIT_SUCCESS on success, or EXIT_FAILURE if allocation fails.
 */
int init_MarkovChain(MarkovChain *markov_chain){
    markov_chain-> database= malloc(sizeof(LinkedList));
    if (markov_chain-> database == NULL) {
        free(markov_chain-> database);
        free(markov_chain);
        printf(ALLOCATION_ERROR_MESSAGE);
        return EXIT_FAILURE;
        }
    return EXIT_SUCCESS;
}
// Free a MarkovNode and set it to NULL.


MarkovNode* new_MN(char* data){
    MarkovNode *new_Mnode= malloc(sizeof(MarkovNode));
    if (new_Mnode == NULL) {
      free(new_Mnode);
      printf(ALLOCATION_ERROR_MESSAGE);
      return NULL;
    }
    new_Mnode-> data= malloc(strlen(data)+1);
    if (new_Mnode->data == NULL) {
      free(new_Mnode->data);
      free(new_Mnode);
      printf(ALLOCATION_ERROR_MESSAGE);
      return NULL;
    }
    strcpy(new_Mnode->data, data);
    new_Mnode->frequency_list= NULL; // Initialize frequency list
    return new_Mnode;
}


Node* add_to_database(MarkovChain *markov_chain, char *data_ptr){
    // chek if data_ptr already in database
  Node *temp_node= get_node_from_database(markov_chain, data_ptr);
  if (temp_node != NULL){
    return temp_node;
  }
    //if not
  char *word= malloc(sizeof(char)*strlen(data_ptr)+1);
  if (word == NULL) {
    printf(ALLOCATION_ERROR_MESSAGE);
    return NULL;
  }
  strcpy(word, data_ptr);
    // Create new MarkovNode
  MarkovNode *new_markov_node= new_MN(word);
    if (new_markov_node == NULL) {
        printf(ALLOCATION_ERROR_MESSAGE);
        free(word);
        free(new_markov_node);
        return NULL;
    }
    // Add the new MarkovNode with ptr_data to linked list
    if (add(markov_chain->database, new_markov_node)==1){
        free(new_markov_node);
        free(word);
        printf(ALLOCATION_ERROR_MESSAGE);
        return NULL;
    }
    free(word);
    return markov_chain->database-> last;
}

Node* get_node_from_database(MarkovChain *markov_chain, char *data_ptr) {
  Node *temp_node= markov_chain->database-> first;
  while(temp_node!=NULL){
    const char *word = temp_node->data-> data;
    if (strcmp(word, data_ptr)==0){
      return temp_node;
    }
    temp_node= temp_node->next;
  }
  return NULL;
  }

int add_node_to_frequency_list(MarkovNode *first_node, MarkovNode *second_node) {
   if (first_node == NULL || second_node == NULL) {
          return EXIT_FAILURE;
        }
        MarkovNodeFrequency *curr = first_node->frequency_list;
        MarkovNodeFrequency *prev = NULL;
        // chek if second_node in first_node freq list
        while (curr != NULL) {
            if (strcmp(curr->markov_node->data, second_node-> data) == 0) {
                curr->frequency ++;
                return EXIT_SUCCESS;
            }
            prev = curr;
            curr = curr->next;
        }

        // SECOND not found create new frequency node
        MarkovNodeFrequency *new_freq = malloc(sizeof(MarkovNodeFrequency));
        if (new_freq == NULL) {
            free(new_freq);
            printf(ALLOCATION_ERROR_MESSAGE);
            return EXIT_FAILURE;
        }

        new_freq->markov_node = second_node;
        new_freq->frequency = 1;
        new_freq->next = NULL;
        if (prev == NULL) {
            // the freq list was empty
            first_node->frequency_list = new_freq;
        } else {
            prev->next = new_freq;
        }
        return EXIT_SUCCESS;
    }


void free_markov_node_database(MarkovChain ** ptr_chain)
{
    Node* curr = (*ptr_chain)->database->first;
    while (curr != NULL) {
        Node* my_next = curr->next;

        // Free the frequency list
        MarkovNodeFrequency* freq_curr = curr->data->frequency_list;
        while (freq_curr != NULL) {
            MarkovNodeFrequency* freq_next = freq_curr->next;
            free(freq_curr);
            freq_curr = freq_next;
        }

        // Free the string data and the MarkovNode
        free(curr->data->data);
        curr->data->data = NULL;
        free(curr->data);
        curr->data = NULL;
        // Free the node itself
        free(curr);
        curr = NULL;

        curr = my_next;
    }
}

void free_database(MarkovChain ** ptr_chain)
{
    if (ptr_chain==NULL || *ptr_chain==NULL)
    {
        return;
    }
    free_markov_node_database (ptr_chain);
    // Free the database itself
    free ((*ptr_chain)->database);
    (*ptr_chain)->database = NULL;

    // Free the markov_chain structure
    free (*ptr_chain);
    *ptr_chain = NULL;
}

MarkovNode* get_first_random_node(MarkovChain *markov_chain){
  Node *curr = markov_chain->database->first;
  while (curr != NULL) {
    int num=get_random_number(markov_chain->database->size);
    for (int i=0;i<num;i++){
      curr = curr->next;
    }
      //word not closed sentense
    if(curr-> data->data [strlen(curr->data->data)-1] != '.'){
      return curr->data;
    }
    curr = markov_chain->database->first;
  }
  return NULL;
}


int get_feq_size(MarkovNode *markov_node) {
    MarkovNodeFrequency *cur_freq_list = markov_node->frequency_list;
    int sum = 0 ;
    while (1) {
        if (cur_freq_list == NULL){
            break;
        }
        sum = sum + cur_freq_list -> frequency;
        cur_freq_list = cur_freq_list->next;
    }
    return sum;
}


 MarkovNode* get_next_random_node(MarkovNode *cur_markov_node){
   if (cur_markov_node == NULL) {
    printf("cur_markov_node is NULL\n");
    return NULL;
}
    MarkovNodeFrequency *cur_freq_list = cur_markov_node->frequency_list;
    int sum = get_feq_size(cur_markov_node);
    if (sum == 0) {
        return cur_markov_node;
    }
      int num= get_random_number(sum);
      cur_freq_list = cur_markov_node->frequency_list;
      if (cur_markov_node->frequency_list == NULL) {
         printf("flag");
         return NULL;
}
      while (num >= cur_freq_list->frequency) {
        num -= cur_freq_list->frequency;
          if (cur_freq_list->next==NULL) {
              break;
          }
        cur_freq_list = cur_freq_list->next;
    }

    return cur_freq_list->markov_node;
}


void generate_tweet(MarkovNode *first_node, int max_length){
  printf("%s ",first_node->data);
  max_length--;
  MarkovNode *curr = first_node;
  char *temp_word;
  while (1) {
    curr=get_next_random_node(curr);
    temp_word = curr->data;
    char last_tab = temp_word[strlen(temp_word)-1];
    if(last_tab == '.' || max_length==1){
      printf("%s",temp_word);
      break;
    }
    printf("%s ",temp_word);
    max_length--;
  }
}