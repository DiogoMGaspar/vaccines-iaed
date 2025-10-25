/**
 * Every function related to the user structure
 * @file: user.c
 * @author: ist1114657 (Diogo Gaspar)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "user.h"
#include "vaccination.h"
#include "system.h"

/**
 * Creates a new user
 * @param user_name name of the user
 * @return          a pointer to the new user or NULL if it fails
 */
User* create_user(char* user_name) {
    User* user = (User*)malloc(sizeof(User));

    if (!user) {
        return NULL;
    }

    user->user_name = strdup(user_name);

    if (!user->user_name) {
        free(user);
        return NULL;
    }
    
    user->head_vaccination = NULL;
    user->tail_vaccination = NULL;
    user->next = NULL;

    return user;
}

/**
 * Converts a user name into an index to be stored in the hash map
 * DJB2 algorithm
 * @param user_name name of the user
 * @param hash_size the size of our hash map
 * @return          the index to store our user in
 */
unsigned int hash_function(const char* user_name, unsigned int hash_size) {
    unsigned int hash = 5381;
    int c;

    while ((c = *user_name++)) {
        hash = ((hash << 5) + hash) + c;
    }

    return hash % (hash_size - 1);
}

/**
 * Checks if a user was vaccinated TODAY with a specific vaccine
 * @param sys           pointer to the system database
 * @param user          name of the user
 * @param vaccine_name  name of the vaccine
 */
int is_vaccinated(System* sys, User* user, char* vaccine_name) {
    Vaccination* current = user->head_vaccination;

    while (current) {
        if (strcmp(current->batch->vaccine_name, vaccine_name) == 0 &&
            compare_dates(current->date, sys->date) == 0) {
                return TRUE;
            }

        current = current->user_next;
    }

    return FALSE;
}

/**
 * Adds a new user to the hash map
 * If collision, adds it as the new head of a linked list of users
 * @param hashmap   pointer to the hash map of users
 * @param size      size of the hash map
 * @param new_user  the user to add
 */
void add_user(User** hashmap, unsigned int size, User* new_user) {
    unsigned int index = hash_function(new_user->user_name, size);

    new_user->next = hashmap[index];  
    hashmap[index] = new_user;
}

/**
 * Finds the user based on their name
 * @param sys       pointer to the system database
 * @param user_name name of the user
 * @return          the user that was found or NULL
 */
User* find_user(System* sys, char* user_name) {
    unsigned int index = hash_function(user_name, sys->hash_map_size);
    User* current = sys->user_hashmap[index];

    /* traverse the list in case of collisions */
    while (current) {
        if (strcmp(current->user_name, user_name) == 0) {
            return current;
        }

        current = current->next;
    }

    return NULL;
}

/**
 * Resizes the system's hashmap and reassigns every user a new index
 * @param sys       pointer to the system database
 * @param new_size  size of the new hashmap
 */
static void resize_hashmap(System* sys, unsigned int new_size) {
    User** new_hashmap = (User**)calloc(new_size, sizeof(User*));
    unsigned int i;
    User* next;
    User* user;

    if (!new_hashmap) {
        throw_error(ENOMEMORY, sys->language, NULL);
        return;
    }

    for (i = 0; i < sys->hash_map_size; i++) {
        user = sys->user_hashmap[i];

        /* if there is more than one user add it to a list */
        while (user) {
            next = user->next;

            add_user(new_hashmap, new_size, user);

            user = next;
        }
    }

    /* update the system */
    free(sys->user_hashmap);
    sys->user_hashmap = new_hashmap;
    sys->hash_map_size = new_size;
}

/**
 * Gets the user if it exists, otherwise creates it
 * @param sys       pointer to the system database
 * @param user_name name of the user
 * @return          pointer to the new user
 */
User* get_or_create_user(System* sys, char* user_name) {
    int new_size;
    User* user = find_user(sys, user_name);

    if (!user) {
        user = create_user(user_name);
        
        if (!user)
            return NULL;

        add_user(sys->user_hashmap, sys->hash_map_size, user);
        sys->number_users++;

        /* resize hashmap if we get to a certain threshold */
        if (sys->number_users > sys->hash_map_size * LOAD_FACTOR) {
            /* new size will always be GROWTH_FACTOR^n - 1 (2^n - 1) */
            new_size = ((sys->hash_map_size + 1) * GROWTH_FACTOR) - 1;
            resize_hashmap(sys, new_size);
        }
    }

    return user;
}

/**
 * Frees the memory allocated for a user (not the vaccinations)
 * @param user  pointer to the user to free
 */
void free_user(User* user) {
    free(user->user_name);
    free(user);
}

/**
 * Frees all the memory allocated for the users
 * @param sys   pointer to the system database
 */
void free_users(System* sys) {
    unsigned int i;
    User* current;
    User* temp;

    for (i = 0; i < sys->hash_map_size; i++) {
        current = sys->user_hashmap[i];

        /* Traverse linked list in case of collision */
        while (current) {
            temp = current;
            current = current->next;

            free_user(temp);
        }
    }

    free(sys->user_hashmap);
}

/** Deletes a user from the system
 * @param sys   pointer to the system database
 * @param user  pointer to the user to delete
 */
void delete_user(System* sys, User* user) {
    unsigned int index = hash_function(user->user_name, sys->hash_map_size);
    int new_size;
    User** current = &sys->user_hashmap[index];

    while (*current != user) {
        current = &(*current)->next;
    }

    *current = user->next;
    free_user(user);
    sys->number_users--;

    /* resize hashmap if we get to a certain threshold */
    if (sys->number_users < sys->hash_map_size * SHRINK_FACTOR) {
        /* new size will always be GROWTH_FACTOR^n - 1 (2^n - 1) */
        new_size = ((sys->hash_map_size + 1) / GROWTH_FACTOR) - 1;
        resize_hashmap(sys, new_size);
    }
}