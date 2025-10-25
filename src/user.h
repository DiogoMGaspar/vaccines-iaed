/**
 * Header file for the user structure
 * @file: user.h
 * @author: ist1114657 (Diogo Gaspar)
 */

#ifndef USER
#define USER

#define MINHASH_SIZE    32          /**< initial size for the hash map      */
#define GROWTH_FACTOR   2           /**< increase hash map size by this     */
#define LOAD_FACTOR     0.75        /**< when to grow the hash map          */
#define SHRINK_FACTOR   0.25        /**< when to shrink the hash map        */


typedef struct System System;
typedef struct Vaccination Vaccination;

/* structure of a user */
typedef struct User {
    char* user_name;                /**< name of the user       			*/
    Vaccination* head_vaccination;  /**< pointer to the first vaccination   */
    Vaccination* tail_vaccination;  /**< pointer to the last vaccination    */
    struct User* next;              /**< pointer to the next user           */
} User;


User* create_user(char* user_name);

unsigned int hash_function(const char* user_name, unsigned int hash_size);

int is_vaccinated(System* sys, User* user, char* vaccine_name);

void add_user(User** hashmap, unsigned int size, User* new_user);

User* find_user(System* sys, char* user_name);

User* get_or_create_user(System* sys, char* user_name);

void free_user(User* user);

void free_users(System* sys);

void delete_user(System* sys, User* user);

#endif