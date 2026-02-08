/* 
 * hastable.c implmenets the hastable.h - header file for CS50 set module
 *
 * A *hashtable* is a set of (key,item) pairs.  It acts just like a set, 
 * but is far more efficient for large collections.
 *
 * Charles Lowney;  CS 50; 2/6/26
 */

#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "hashtable.h"
#include "hash.h"
#include "mem.h"


//structs

typedef struct hashnode {
  char *key;                     
  void *item;                    
  struct hashnode *next;
} hashnode_t;


struct hashtable{
    int num_slots;                
    int size;                      
    hashnode_t **slots;

} ; 


static hashnode_t* create_hashnode(const char* key, void* item);

//local functions
static hashnode_t* create_hashnode(const char* key, void* item){
  /*
  creates a hash node with key and item values and NULL as the pointer to the next node
  */
  hashnode_t *new_node = mem_malloc(sizeof(hashnode_t));
  if(new_node==NULL){return NULL;}// if there was an error creating the new node struct

  // allocate memory and copy the key string into the nodes key
  new_node->key = mem_malloc(strlen(key) + 1);
  if (new_node->key == NULL) { //if memory error
    mem_free(new_node);
    return NULL;
  }
  strcpy(new_node->key, key); //copying in key

  new_node->item = item;
  new_node->next = NULL;

  #ifdef MEMTEST
    mem_report(stdout, "Hashnode Created");
  #endif

  return new_node;
}


// module functions 

hashtable_t* hashtable_new(const int num_slots){
    if (num_slots<=0){ //if bad input
        return NULL;
    }

    hashtable_t *new_hashtable = mem_malloc(sizeof(hashtable_t));
    if (new_hashtable==NULL){ //memory error
        return NULL;
    }

    new_hashtable->num_slots = num_slots; //assigning number of slots
    new_hashtable->size = 0;
    new_hashtable->slots = mem_malloc(sizeof(hashnode_t *) * (size_t)num_slots);
    if (new_hashtable->slots == NULL){ //memory error
        return NULL;
    }
    //making each element of the slots array null
    for (int i=0; i < num_slots; i++) {
        new_hashtable->slots[i] = NULL;
    }

    return new_hashtable;

}


bool hashtable_insert(hashtable_t* ht, const char* key, void* item){
    if (ht==NULL || key==NULL || item==NULL){ //if bad input
        return false;
    }

    //getting the index of our array by calling the hash_jenkins function
    unsigned long index = hash_jenkins(key, (unsigned long)ht->num_slots);
    
    hashnode_t *current_node = ht->slots[index];

    if (current_node==NULL){//if the bucket is empty
        ht->slots[index] = create_hashnode(key, item);
        if(ht->slots[index]==NULL){return false;} //if memory error
        ht->size++;
        return true;
    }

    hashnode_t *last_node = NULL;
    while (current_node!=NULL){
        if (strcmp(current_node->key, key) == 0){ //if the key already exists
            return false;
        }
        last_node = current_node;
        current_node = current_node->next;
    }
    //after loop exit, we know the key doesn't already exist
    //we create a new hashnode and add it at the end of the linked list
    last_node->next = create_hashnode(key, item);
    if(last_node->next==NULL){return false;} //if memory error
    ht->size++;//updating recorded size of hashtable
    return true;

}


void* hashtable_find(hashtable_t* ht, const char* key){
    if (ht==NULL || key==NULL){ //if bad input
        return NULL;
    }

    //getting the index of our array by calling the hash_jenkins function
    unsigned long index = hash_jenkins(key, (unsigned long)ht->num_slots);
    
    hashnode_t *current_node = ht->slots[index];

    while (current_node!=NULL){
        if (strcmp(current_node->key, key) == 0){ //if the key exists
            return current_node->item;
        }
        current_node = current_node->next;
    }
    //after loop exit, we know the key doesn't exist
    return NULL;
}


void hashtable_print(hashtable_t* ht, FILE* fp, void (*itemprint)(FILE* fp, const char* key, void* item)){
    if (fp == NULL){//on bad fp
        return;
    }
    if (ht == NULL){
        fprintf(fp, "(null)");
        return;
    }

    fprintf(fp, "{\n");
    for (int i=0; i<ht->num_slots; i++){ //for each bucket
        hashnode_t *current_node = ht->slots[i];
        while (current_node!=NULL){ //iterating through linked list
            if(itemprint==NULL){ //printing with no items
                fprintf(fp, "(%s, )", current_node->key);
            }else{ //printing using itemprint (assuming itemprint prints '(key, item)')
                itemprint(fp, current_node->key, current_node->item);
            }

            current_node = current_node->next;
            if (current_node!=NULL){
                fprintf(fp, ", ");
            }
        }
        fprintf(fp, "\n");

    }
    fprintf(fp, "\n}");


}


void hashtable_iterate(hashtable_t* ht, void* arg, void (*itemfunc)(void* arg, const char* key, void* item) ){
    if (ht == NULL || itemfunc==NULL){//bad input
        return;
    }

    for (int i=0; i<ht->num_slots; i++){ //for each bucket
        hashnode_t *current_node = ht->slots[i];
        while (current_node!=NULL){ //iterating through linked list
            itemfunc(arg, current_node->key, current_node->item); //calling the function
            current_node = current_node->next;
        }

    }


}


void hashtable_delete(hashtable_t* ht, void (*itemdelete)(void* item) ){
    if (ht == NULL){//bad input
        return;
    }

    for (int i=0; i<ht->num_slots; i++){ //for each bucket
        hashnode_t *current_node = ht->slots[i];
        while (current_node!=NULL){ //iterating through linked list
            hashnode_t *next_node =current_node->next;
            mem_free(current_node->key);
            if (itemdelete != NULL){
                itemdelete(current_node->item);
            }
            mem_free(current_node);
            current_node = next_node;
        }

    }
    mem_free(ht->slots);
    mem_free(ht);
    ht=NULL;

    #ifdef MEMTEST
        mem_report(stdout, "End of hashtable_delete");
    #endif
    
}