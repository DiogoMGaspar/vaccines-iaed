/**
 * Header file for the system structure and commands from main
 * @file: system.h
 * @author: ist1114657 (Diogo Gaspar)
 */

#ifndef SYSTEM
#define SYSTEM

#include "date.h"

#define BUFMAX      65536			        /**< max. len. of input line    */
#define MAXVACCINES 1000			        /**< max. number of vaccines    */

#define TRUE        1				        /**< value of "true"            */
#define FALSE       0				        /**< value of "false"           */

#define DEFAULTDATE create_date(1, 1, 2025) /**< initial system date        */


typedef struct Batch Batch;
typedef struct User User;
typedef struct Vaccination Vaccination;

/** all information stored by the system */
typedef struct System {
    int language;                   /**< language being used				*/
	unsigned int number_batches;    /**< number of batches					*/
    unsigned int number_users;      /**< number of users   					*/
    unsigned int hash_map_size;     /**< size of the user hash map          */

	Date date;                      /**< current system date				*/

    Batch* head_batch;              /**< pointer to the first batch         */
    
    User** user_hashmap;            /**< pointer to the hash map of users   */

    Vaccination* head_vaccination;  /**< pointer to the first vaccination   */
    Vaccination* tail_vaccination;  /**< pointer to the last vaccination    */
} System;


void system_init(System* sys, int argc, char* argv[]);

void time_processor(System* sys, char* input);

void batch_creator_processor(System* sys, char* input);

void list_batches(System* sys, char* input);

void vaccine_application_processor(System* sys, char* input);

void list_vaccinations(System* sys, char* input);

void remove_vaccine(System* sys, char* input);

void vaccination_deletion_processor(System* sys, char* input);

void free_all(System* sys);

#endif