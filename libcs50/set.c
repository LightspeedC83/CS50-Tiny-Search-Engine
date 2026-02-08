/* 
 * set.c implmenets the set.h - header file for CS50 set module
 *
 * A *set* maintains an unordered collection of (key,item) pairs;
 * any given key can only occur in the set once. It starts out empty 
 * and grows as the caller inserts new (key,item) pairs.  The caller 
 * can retrieve items by asking for their key, but cannot remove or 
 * update pairs.  Items are distinguished by their key.
 *
 * Charles Lowney;  CS 50; 2/3/26
 */

#include "set.h"
#include "mem.h"
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <stdio.h>


// declaring structs

typedef struct setnode{
  //set struct definition. In set.h we alias struct set to set_t
  char* key;
  void* item;
  struct setnode *next;

} setnode_t;

struct set{
  //set struct definition. In set.h we alias struct set to set_t
  struct setnode *head;
};

static setnode_t* create_setnode(const char* key, void* item);
//local functions (ie. not declared in .h file)
static setnode_t* create_setnode(const char* key, void* item){
  /*
  creates a set node with key and item values and NULL as the pointer to the next node
  */
  setnode_t *new_node = mem_malloc(sizeof(setnode_t));
  if(new_node==NULL){return NULL;}// if there was an error creating the new node struct

  // allocate memory and copy the key string
  new_node->key = mem_malloc(strlen(key) + 1);
  if (new_node->key == NULL) {
    mem_free(new_node);
    return NULL;
  }
  strcpy(new_node->key, key);

  new_node->item = item;
  new_node->next = NULL;

  #ifdef MEMTEST
    mem_report(stdout, "Set Node Created");
  #endif

  return new_node;
}

// functions!
set_t* set_new(void){
  set_t* set = mem_malloc(sizeof(set_t));

  if (set == NULL) {
    return NULL;              // error allocating set
  } else {
    // initialize contents of set structure
    set->head = NULL;
    return set;
  }

}
 

bool set_insert(set_t* set, const char* key, void* item){
  if (set==NULL || key==NULL || item==NULL){ //if input is bad
    return false;
  }

  //if the set is empty 
  if (set->head ==NULL){
    set->head = create_setnode(key,item); //calling our create function to create a new node at the head
    if (set->head==NULL){ return false; } //if there was an error creating the new node, we return false
    return true;
  }

  //we loop through the set until we get to the last node
  //we check if the key already exists, if so we return false
  setnode_t *current_node = set->head;
  while(current_node->next != NULL){
    if (strcmp(current_node->key, key) == 0){ //if the key already exists in the set
      return false;
    }
    current_node = current_node->next;
  }
  //now current_node is the last node in the set
  //but we didn't check it becuase the loop didn't run on it
  if (strcmp(current_node->key, key) == 0){ //we do that last check here
    return false;
  }
  //now we knwo current_node is the last node in the set and that the set doesn't have the key
  current_node->next = create_setnode(key,item);
  if (current_node->next==NULL){ return false; } //if there was an error creating the new node, we return false
  return true; //otherwise, creation was successful and we return true
}
 

void* set_find(set_t* set, const char* key){
  if (set==NULL || key==NULL){ //if input is bad
    return NULL;
  }
  if (set->head ==NULL){ return NULL; } //if the set exists but doesn't have anything in it

  setnode_t *current_node = set->head;
  while(strcmp(current_node->key, key) != 0){ //while the contents of the two string pointers are not equal (strcmp returns 0 if strings are equal)
    if (current_node->next != NULL){ //if we're not at the end of the linked list
    current_node = current_node->next;
    } else{ //if we're at the last node
      return NULL;
    }

  }

  //we only break out of the loop if the key is found, if we get all the way through the linked list without finding it, we will have already returned NULL 
  return current_node->item;
  
}
 

void set_print(set_t* set, FILE* fp, void (*itemprint)(FILE* fp, const char* key, void* item) ){
  if (fp==NULL){ return; }
  if (itemprint == NULL){
    fputs ("{}", fp);
    return;
  }

  if (set == NULL){ // if the set is NULL
    fputs ("(null)", fp);
    return;
  }

  setnode_t *current_node = set->head;
  
  fputc('{', fp);
  while(current_node != NULL){
    itemprint(fp, current_node->key, current_node->item);
    if (current_node->next != NULL){ //we don't want a trailing comma so we have to check if we're at the end before placing the comma
      fputs(",\n", fp);
    }
    current_node = current_node->next;
  }
  fputc('}', fp);

}
 


void set_iterate(set_t* set, void* arg, void (*itemfunc)(void* arg, const char* key, void* item) ){
  if (set == NULL || itemfunc == NULL){ //if we have a bad input
    return;
  }

  setnode_t *current_node = set->head;
  while(current_node != NULL){ //iterate through the linked list
    itemfunc(arg, current_node->key, current_node->item); //calling the function
    current_node = current_node->next; 
  }
}
 

void set_delete(set_t* set, void (*itemdelete)(void* item) ){
  if (set==NULL){ //if we have bad input
    return;
  }

  setnode_t *current_node = set->head;
  while (current_node != NULL){
    setnode_t *next_node = current_node->next; //saving the ponter to the next node
    
    //deleting the key, item, and current node in the set
    mem_free(current_node->key);

    if (itemdelete != NULL){ //if our item delete function is bad, we don't call it
      itemdelete(current_node->item);
    }

    mem_free(current_node);
    current_node = next_node;
  }
  mem_free(set);
  set=NULL;

  #ifdef MEMTEST
    mem_report(stdout, "End of set_delete");
  #endif
}
