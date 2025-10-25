/**
 * Header file for the batch structure
 * @file: batch.h
 * @author: ist1114657 (Diogo Gaspar)
 */

#ifndef BATCH
#define BATCH

#include "date.h"

#define MAXVACNAME		50				/**< max. len. of vaccine name		*/
#define MAXBATCHNAME	20				/**< max. len. of batch name		*/

typedef struct System System;

/** structure of a batch of vaccines */
typedef struct Batch {
    unsigned int doses;				    /**< number of doses left			*/
	unsigned int num_applications;      /**< number of applications done	*/

	char* batch_code;	                /**< hexadecimal batch code			*/
	char* vaccine_name;		            /**< vaccine name					*/

	Date expiration;				    /**< expiration date				*/

	struct Batch* next;				    /**< pointer to the next batch		*/
} Batch;

int is_hexadecimal(char character);

int is_valid_batch_name(char* batch);

int is_valid_vaccine_name(char* name);

int is_valid_quantity(int doses);

int is_valid_batch(System* sys, char* batch_code, char* vaccine_name,
	int doses, int day, int month, int year);

Batch* find_batch(System* sys, char* batch_code);

void print_batch(Batch* batch);

void print_all_batches(System* sys);

void print_given_batches(System* sys, char** vaccines, int num_vaccines);

Batch* create_batch(char* batch_code, char* vaccine_name,
	int doses, int day, int month, int year);

void add_batch(System* sys, Batch* new_batch);

Batch* find_first_valid_batch(System* sys, char* vaccine_name);

Batch* get_previous_batch(System* sys, char* batch_code);

char** get_vaccine_strings(char* input, int num_vaccines);

void free_batches(Batch* head);

void delete_batch(System* sys, Batch* batch);

#endif