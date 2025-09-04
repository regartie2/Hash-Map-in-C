#include "strmap.h"
#include <stdlib.h>

//Citations:
        //Was used for general information about Hash Maps in C: https://www.geeksforgeeks.org/implementation-of-hash-table-in-c-using-separate-chaining/
        //David Eliassen helped with debugging my strmap_put function.
        //This video was used to help me with memory allocation https://www.youtube.com/watch?v=2CdUg4lVjzc

/* Create a new hashtab, initialized to empty. */
strmap_t *strmap_create(int numbuckets)
{
    //Insures that numbuckets is within range
    if(numbuckets > MAX_BUCKETS) numbuckets = MAX_BUCKETS;
    if(numbuckets < MIN_BUCKETS) numbuckets = MIN_BUCKETS;

    strmap_t *temp = (strmap_t *) malloc(sizeof(strmap_t));
    
    temp->strmap_buckets = (smel_t **)calloc(numbuckets,sizeof(smel_t*));

    temp->strmap_nbuckets = numbuckets;
    temp->strmap_size = 0;   

    return temp;
}

/*
 *Insert an element with the given key and value.
 * Return the previous value associated with that key, or null if none.
*/
void *strmap_put(strmap_t *m, char *key, void *value)
{
    if(!m || !key) return NULL;

    unsigned int index = hash(key, m->strmap_nbuckets);
    //Create a smel_t struct at each index of the arrayArt
    smel_t* current_node = m->strmap_buckets[index];
    smel_t* previous_node = NULL;
    while(current_node != NULL)
    {
        if(strcmp(current_node->sme_key, key) == 0)
        {
            
            void * previous_value = current_node->sme_value;
            current_node->sme_value = value;
            return previous_value;
        }
        if(strcmp(current_node->sme_key, key) > 0)
        {
            
            printf("1\n");
           smel_t  *new_entry_in_current_node = (smel_t *) malloc(sizeof(smel_t));
            if(previous_node == NULL)
            {
                //First node
                new_entry_in_current_node->sme_key = key;
                new_entry_in_current_node->sme_value = value; 
                new_entry_in_current_node->sme_next = current_node; 
                m->strmap_buckets[index] = new_entry_in_current_node;  
            }
            else
            {
                //Middle or final node
                new_entry_in_current_node->sme_next = current_node;
                previous_node->sme_next = new_entry_in_current_node;
                new_entry_in_current_node->sme_key = key;
                new_entry_in_current_node->sme_value = value;
            }
            m->strmap_size ++;
            return NULL;
        }
        previous_node = current_node;
        current_node = current_node->sme_next;
        
    }

        //Create new node
        smel_t *new = (smel_t *) malloc(sizeof(smel_t));
        if(new == NULL)
        {
            printf("Failed to allocate memory");
            return NULL;
        }
        //Assign the value/key pair to the variables in the struct
        new->sme_key = key;
        new->sme_value = value; 
        new->sme_next = current_node; 
        if(previous_node == NULL)
            m->strmap_buckets[index] = new;   
        else
        previous_node->sme_next = new;  

    m->strmap_size ++;
    return NULL;
}

/* remove the element with the given key and return its value.
   Return null if the hashtab contains no element with the given key */
void *strmap_remove(strmap_t *m, char *key)
{
    unsigned int index = hash(key, m->strmap_nbuckets);
    
    //Create a smel_t struct at each index of the array
    smel_t* current_node = m->strmap_buckets[index];
    smel_t* previous_node = NULL;

    while(current_node != NULL)
    {
       if(strcmp(current_node->sme_key, key) == 0)
        {
            if(previous_node == NULL)
            {
                m->strmap_buckets[index] = current_node->sme_next;

            }
            else
            {               
                previous_node->sme_next = current_node->sme_next;
            }            
            void * previous_value = current_node->sme_value;
            m->strmap_size--;
            return previous_value;
        }

        previous_node = current_node;
        current_node = current_node->sme_next; 
    }
    
    return NULL;

    
}
/* return the value associated with the given key, or null if none */

void *strmap_get(strmap_t *m, char *key)
{
    unsigned int index = hash(key, m->strmap_nbuckets);
    
    //Create a smel_t struct at each index of the array
    smel_t* current_node = m->strmap_buckets[index];

    while(current_node != NULL)
    {
       if(strcmp(current_node->sme_key, key) == 0)
        {
            return current_node->sme_value;
        }
        current_node = current_node->sme_next; 
    }    
    return NULL;    
}

/*Hash funciton*/
int hash(char* string, int numbuckets)
{   
    unsigned long hash = 10019; 
    const unsigned int const_odd= 19;
    for(int i = 0; i < strlen(string); i++)
    {
        hash = (hash * const_odd) ^ string[i];
    }
    return hash % numbuckets;
}

/* return the # of elements in the hashtab */
int strmap_getsize(strmap_t *m)
{
    return m->strmap_size;
}

/* return the # of buckets in the hashtab */
int strmap_getnbuckets(strmap_t *m)
{
    return m->strmap_nbuckets;
}

/* print out the contents of each bucket */
void strmap_dump(strmap_t *m)
{
    printf("total number of elements = %d\n", m->strmap_size);

    
    for (int i=0; i < m->strmap_nbuckets; i++) 
    {
        smel_t* current_bucket = m->strmap_buckets[i];
        if(current_bucket != NULL)
        {
            printf("bucket %d:\n", i);
            while(current_bucket != NULL)
            {
                printf("   %s -> %p\n", current_bucket->sme_key, current_bucket->sme_value);
                current_bucket = current_bucket->sme_next;
            }
        }
    }
}
