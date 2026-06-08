// This program uses binary search to find a node in a sorted linked list
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TXT_LEN 64

typedef enum {
  ERR_OK = 0,
  ERR_ARG_COUNT,
  ERR_FILE_FAILED,
  ERR_LIST_ALLOC_FAILED,
  ERR_NODE_ALLOC_FAILED,
  ERR_ARR_ALLOC_FAILED,
  ERR_STR_ALLOC_FAILED
} ErrorCode;

typedef enum { LESS = -1, SAME = 0, MORE = 1 } Comparison;

typedef struct node {
  char word[TXT_LEN];
  struct node *next;
} t_node;

typedef struct list {
  t_node *head;
  size_t len;
} t_list;

ErrorCode makeDict(t_list *dict, char *file_name);
ErrorCode makeArray(t_list *dict, char **arr);
int strComp(const char *s1, const char *s2);
void printDict(t_list *dict);
int binary_search(char **word_array, char *word, int array_length);

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Invalid arguments. File name needed with word list.\n");
    return ERR_ARG_COUNT;
  }

  int result, arr_len, search_result;
  t_list *dict = malloc(sizeof(t_list));
  char input[TXT_LEN];

  if (dict == NULL) {
    fprintf(stderr, "Unable to allocate memory for dictionary.\n");
    return ERR_LIST_ALLOC_FAILED;
  }

  result = makeDict(dict, argv[1]);

  if (result != ERR_OK) {
    return result;
  }
  arr_len = dict->len;

  printDict(dict);

  // Allocate array of char pointers
  char **words = malloc(dict->len * sizeof(char *));

  if (words == NULL) {
    printf("\nUnable to allocate memory for string array.\n");
    return ERR_ARR_ALLOC_FAILED;
  }

  result = makeArray(dict, words);

  if (result != ERR_OK) {
    return result;
  }
  free(dict);

  // Let the user search for words
  while (1) {
    printf("\nPlease enter a word to search for, or enter EXIT to quit:\n");

    if (fgets(input, sizeof input, stdin) != NULL) {
      size_t len = strlen(input);
      if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
      }
    } else {
      printf("\nError reading input. Exiting.\n");
      break;
    }

    if (strComp(input, "EXIT") == SAME) {
      printf("\nThank you for using our program. Goodbye.\n");
      break;
    }

    search_result = binary_search(words, input, arr_len);

    if (search_result == -1) {
      printf("\nWord %s was not found in our dictionary.\n", input);
    } else {
      printf("\nThe word %s is at position %d in our dictionary."
             "The dictionary has %d words.\n",
             input, search_result, arr_len);
    }
  };

  // Free array
  for (int i = 0; i < arr_len; i++) {
    if (words[i] != NULL)
      free(words[i]);
  }
  free(words);

  return result;
}

int binary_search(char **word_array, char *word, int array_length) {
  int result, low = 0, high = (array_length - 1), mid, comp;
  char *guess;

  while (low <= high) {
    mid = (low + high) / 2;
    guess = word_array[mid];
    comp = strComp(guess, word);

    if (comp == SAME) {
      return mid;
    } else if (comp == MORE) {
      high = mid - 1;
    } else {
      low = mid + 1;
    }
  }

  return -1;
}

ErrorCode makeArray(t_list *dict, char **arr) {
  t_node *temp1, *temp2;
  int i = 0;

  temp1 = dict->head;

  while (temp1 != NULL) {
    arr[i] = malloc(strlen(temp1->word) + 1);

    if (arr[i] == NULL) {
      printf("\nUnable to allocate string.\n");
      return ERR_STR_ALLOC_FAILED;
    }

    strcpy(arr[i], temp1->word);
    temp2 = temp1;
    temp1 = temp1->next;
    free(temp2);

    ++i;
  }

  return ERR_OK;
}

ErrorCode makeDict(t_list *dict, char *file_name) {
  FILE *file;
  char buf[TXT_LEN];

  file = fopen(file_name, "r");

  if (file == NULL) {
    fprintf(stderr, "Unable to open file %s\n", file_name);
    return ERR_FILE_FAILED;
  }

  // Initialize the dictionary
  dict->head = NULL;
  dict->len = 0;

  t_node *word, *temp1, *temp2;
  int comp;

  while (fgets(buf, TXT_LEN, file) != NULL) {
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
      buf[len - 1] = '\0';
    }

    word = malloc(sizeof(t_node));

    if (word == NULL) {
      fprintf(stderr, "Unable to allocate memory for node.\n");
      return ERR_NODE_ALLOC_FAILED;
    }

    strncpy(word->word, buf, TXT_LEN); // copy buffer to the node
    word->next = NULL;

    if ((dict->head) == NULL) {
      dict->head = word;
      dict->len++;
    } else {
      temp1 = dict->head;
      comp = strComp(word->word, temp1->word);

      if (temp1->next == NULL) {

        if (comp == SAME) {
          free(word);
          continue;
        } else if (comp == LESS) {
          word->next = temp1;
          dict->head = word;
          dict->len++;
        } else {
          temp1->next = word;
          dict->len++;
        }

      } else {
        temp2 = temp1->next;
        while (1) {

          if (comp == SAME) {
            free(word);
            break;
          } else if (comp == LESS) {
            if (temp1 == (dict->head)) {
              word->next = temp1;
              dict->head = word;
              dict->len++;
              break;
            } else {
              word->next = temp2;
              temp1->next = word;
              dict->len++;
              break;
            }
          } else {
            if (temp2 == NULL) {
              temp1->next = word;
              dict->len++;
              break;
            } else {
              comp = strComp(word->word, temp2->word);

              if (comp == SAME) {
                free(word);
                break;
              } else if (comp == LESS) {
                temp1->next = word;
                word->next = temp2;
                dict->len++;
                break;
              } else {
                temp1 = temp1->next;
                temp2 = temp2->next;
                comp = strComp(word->word, temp1->word);
              }
            }
          }
        }
      }
    }
  }

  fclose(file);

  return ERR_OK;
}

int strComp(const char *s1, const char *s2) {
  while (*s1 != '\n' && *s1 != '\0' && *s1 == *s2) {
    ++s1;
    ++s2;
  }

  if (*s1 == *s2) {
    return SAME;
  } else if (*s1 < *s2) {
    return LESS;
  } else {
    return MORE;
  }
}

void printDict(t_list *dict) {
  if (dict->head == NULL) {
    printf("\nEmpty dictionary.\n");
  } else {
    t_node *temp;

    temp = dict->head;

    printf("\nDictionary:\n");
    while (temp != NULL) {
      printf("%s\n", temp->word);
      temp = temp->next;
    }
  }
}
