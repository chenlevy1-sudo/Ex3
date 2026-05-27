//Don't change the macros!
#define FILE_PATH_ERROR "Error: incorrect file path"
#define NUM_ARGS_ERROR "Usage: invalid number of arguments"
#define DELIMITERS " \n\t\r"
#define NUM_WRDS_TO_READ 4
#define PATH 3
#define SEED 1
#define TWEEST_NUM 2
#include <fcntl.h>
#include <string.h>
#include "markov_chain.h"
#include "linked_list.h"
#include <stdio.h>
#include <limits.h>
#define LINES 1000
#define BASE 10
#define MAX_SENTANCE 20

/**
 * @brief Populates the Markov chain database with words from a file.
 *
 * Reads up to 'words_num' words from the given file and adds them to the
 * Markov chain. It also tracks word transitions for generating sentences.
 * Sentence boundaries are detected using periods.
 *
 * @param fp           Pointer to the opened input file.
 * @param words_num    Number of words to read (or INT_MAX for full file).
 * @param markov_chain Pointer to the MarkovChain to fill.
 *
 * @return EXIT_SUCCESS on success, EXIT_FAILURE on error.
 */
int fill_database(FILE *fp,int words_num, MarkovChain *markov_chain ){
    markov_chain->database = calloc(1,sizeof(LinkedList));
    if(markov_chain->database == NULL){
      printf(ALLOCATION_ERROR_MESSAGE);
      free(markov_chain);
      return EXIT_FAILURE;
    }
    char line[LINES+1];
    char* first_word, *second_word;
    // Read each line from the file while there are words left to process
    while(fgets(line,LINES,fp) && words_num > 0){
      first_word = strtok(line," ");
        // Process each word pair in the line
      while((second_word = strtok(NULL,DELIMITERS)) && words_num > 0) {
          // Remove newline character if present at the end of the word
          if (second_word[strlen(second_word) - 1] == '\n'){
              second_word[strlen(second_word) - 1] = '\0';
          }
          if (add_to_database(markov_chain, first_word) == NULL) {
              return EXIT_FAILURE;
          }
          words_num--;
          //finish fill database
          if (words_num==0) {
              return EXIT_SUCCESS;
          }
          add_to_database(markov_chain, second_word);

          // If first word does not end a sentence, update frequency list
          if (first_word[strlen(first_word) - 1] != '.') {
              MarkovNode *curr1 ,*curr2;
              curr1 = (get_node_from_database(markov_chain, first_word))->data;
              curr2 = get_node_from_database(markov_chain, second_word)->data;
              if (add_node_to_frequency_list(curr1, curr2) == EXIT_FAILURE) {
                  free_database(&markov_chain);
                  return EXIT_FAILURE;
              }
          }
          first_word=second_word;
      }
        add_to_database(markov_chain, first_word);
        words_num--;
        // Break if last word ends the sentence and no more words are needed
        if (words_num <= 0 && (first_word[strlen(first_word) - 1] == '.')) {
            break;
        }
    }
    return EXIT_SUCCESS;
}


int main(int argc,char *argv[]){
  if (argc != 4 && argc != 5 ){
    printf(NUM_ARGS_ERROR);
    return EXIT_FAILURE;
  }
  FILE *fp = fopen(argv[PATH],"r");
  if (fp == NULL){
    fclose(fp);
    printf(FILE_PATH_ERROR);
    return EXIT_FAILURE;
  }
  char *flag;
  int words_read_num;
  if (argc == NUM_WRDS_TO_READ+1) {
      words_read_num =strtol(argv[NUM_WRDS_TO_READ],&flag,BASE);
      if (*flag != '\0') {
          printf("ERROR: invalid number input.\n");
          fclose(fp);
          return EXIT_FAILURE;
      }
  }
  else
      words_read_num = INT_MAX;
   MarkovChain *markov_chain = malloc(sizeof(MarkovChain));
   if (markov_chain == NULL) {
       printf(ALLOCATION_ERROR_MESSAGE);
       free(markov_chain);
       fclose(fp);
       return EXIT_FAILURE;
   }
    // Fill the Markov chain database with words from the file
   if (fill_database(fp,words_read_num,markov_chain)==EXIT_FAILURE) {
       fclose(fp);
       free_database(&markov_chain);
       return EXIT_FAILURE;
   }
   srand(strtol(argv[SEED], &flag , BASE));
    // Get the number of tweets to generate
   int num_tweets = strtol(argv[TWEEST_NUM], &flag , BASE);
    // Generate and print the requested number of tweets
   for (int i =1; i<=num_tweets; i++){
      printf("Tweet %d: ",i);
      MarkovNode *first_node = get_first_random_node(markov_chain);
      generate_tweet(first_node,MAX_SENTANCE);
       printf("\n");
  }
    // Clean up and free all allocated memory
  free_database(&markov_chain);
  fclose(fp);
  return EXIT_SUCCESS;
}