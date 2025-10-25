/**
 * Every function related to the batch structure
 * @file: batch.c
 * @author: ist1114657 (Diogo Gaspar)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "batch.h"
#include "errors.h"
#include "vaccination.h"
#include "system.h"

 /**
 * Checks if a character is hexadecimal
 * @param chr   character to be checked
 * @return      TRUE or FALSE based on the character
 */
int is_hexadecimal(char chr) {
	return (isdigit(chr) || (chr >= 'A' && chr <= 'F')) ? TRUE : FALSE;
}

/**
 * Checks if the batch name is valid (hexadecimal)
 * @param batch batch name
 * @return 		TRUE or FALSE based on the batch name
 */
int is_valid_batch_name(char* batch) {
	if (strlen(batch) > MAXBATCHNAME) {
		return FALSE;
	}

	for (int i = 0; batch[i] != '\0'; i++) {
        if (!is_hexadecimal(batch[i])) {
            return FALSE;
        }
    }

	return TRUE;
}

/**
 * Finds a batch based on its batch code
 * @param sys         pointer to the system database
 * @param batch_code  batch code
 * @return            pointer to the batch or NULL if it fails
 */
Batch* find_batch(System* sys, char* batch_code) {
    Batch* current = sys->head_batch;

    while (current) {
        if (strcmp(current->batch_code, batch_code) == 0) {
            return current;
        }

        current = current->next;
    }

    return NULL;
}

/**
 * Checks if the vaccine name is valid
 * @param name 	vaccine name to check
 * @return 		TRUE or FALSE based on the name
 */
int is_valid_vaccine_name(char* name) {
	if (strlen(name) > MAXVACNAME) {
		return FALSE;
	}

	return TRUE;
}

/**
 * Checks if the quantity of doses is valid
 * @param doses number of doses
 * @return 		TRUE or FALSE based on the quantity
 */
int is_valid_quantity(int doses) {
	return (doses > 0) ? TRUE : FALSE;
}

/**
 * Validates the data necessary to create a batch
 * Throws errors if needed
 * @param sys           pointer to the system database
 * @param batch_code    batch code to be checked
 * @param vaccine_name  vaccine name to be checked
 * @param doses         number of doses to be checked
 * @param day           expiration day to be checked
 * @param month         expiration month to be checked
 * @param year          expiration year to be checked
 * @return              TRUE or FALSE depending on the batch information
 */
int is_valid_batch(System* sys, char* batch_code, char* vaccine_name,
    int doses, int day, int month, int year) {

    if (too_many_vaccines(sys)) {
        throw_error(E2MANYVAC, sys->language, NULL);
        return FALSE;
    }

    if (find_batch(sys, batch_code)) {
        throw_error(EDUPBATCH, sys->language, NULL);
        return FALSE;
    }

    if (!is_valid_batch_name(batch_code)) {
        throw_error(EINVBATCH, sys->language, NULL);
        return FALSE;
    }

    if (!is_valid_vaccine_name(vaccine_name)) {
        throw_error(EINVNAME, sys->language, NULL);
        return FALSE;
    }

    if (!is_valid_date(day, month) ||
        !is_date_future(sys->date, create_date(day, month, year))) {
        throw_error(EINVDATE, sys->language, NULL);
        return FALSE;
    }

    if (!is_valid_quantity(doses)) {
        throw_error(EINVQUANT, sys->language, NULL);
        return FALSE;
    }

    return TRUE;
}

/**
 * Prints a batch
 * Format: vaccine_name batch_code expiration_date doses num_applications
 * @param batch     pointer to the batch to be printed
 */
void print_batch(Batch* batch) {
	printf("%s %s ", batch->vaccine_name, batch->batch_code);
	print_date(batch->expiration);
	printf(" %d %d\n", batch->doses, batch->num_applications);
}

/**
 * Prints all batches in the system
 * @param sys   pointer to the system database
 */
void print_all_batches(System* sys) {
	Batch* current = sys->head_batch;

	while (current) {
		print_batch(current);
		current = current->next;
	}
}

/**
 * Prints the vaccines with the given name(s)
 * @param sys           pointer to the system database
 * @param vaccines      vaccine name strings to be printed
 * @param num_vaccines  number of vaccine names given
 */
void print_given_batches(System* sys, char** vaccines, int num_vaccines) {
	int i;
	Batch* current;

	for (i = 0; i < num_vaccines; i++) {
		if (!vaccine_exists(sys, vaccines[i])) 
			throw_error(ENOVAC, sys->language, vaccines[i]);
		
		else {
			current = sys->head_batch;
		
			while (current) {
				if (strcmp(current->vaccine_name, vaccines[i]) == 0)
					print_batch(current);

				current = current->next;
			}
		}
	}
}

/**
 * Creates a new batch with the respective data
 * @param batch_code    batch code to be used
 * @param vaccine_name  name of the vaccine
 * @param doses         number of doses
 * @param day           expiration day
 * @param month         expiration month
 * @param year          expiration year
 * @return              returns a pointer to the newly created batch
 */
Batch* create_batch(char* batch_code, char* vaccine_name,
    int doses, int day, int month, int year) {

    Batch* new_batch = (Batch*)malloc(sizeof(Batch));

    if (!new_batch) {
        return NULL;
    }

    /* allocates memory for the batch and vaccine strings dynamically */
    new_batch->batch_code = strdup(batch_code);

    if (!new_batch->batch_code) {
        free(new_batch);
        return NULL;
    }

    new_batch->vaccine_name = strdup(vaccine_name);

    if (!new_batch->vaccine_name) {
        free(new_batch->batch_code);
        free(new_batch);
        return NULL;
    }

    new_batch->doses = (unsigned int)doses;
    new_batch->expiration = create_date(day, month, year);
    new_batch->num_applications = 0;
    new_batch->next = NULL;

    return new_batch;
}

/**
 * Adds a new batch to the system in the correct order
 * @param sys         pointer to the system database
 * @param new_batch   pointer to the new batch
 */
void add_batch(System* sys, Batch* new_batch) {
    Batch** current = &sys->head_batch;
    int date_cmp, batch_cmp;

    /* finds the correct place to add the batch in order */
    while (*current) {
        date_cmp = compare_dates(new_batch->expiration, (*current)->expiration);
        batch_cmp = strcmp(new_batch->batch_code, (*current)->batch_code);
        
        if (date_cmp < 0 || (date_cmp == 0 && batch_cmp < 0)) {
            break; 
        }

        current = &((*current)->next);
    }
    
    /* add the new batch */
    new_batch->next = *current;
    *current = new_batch;

    sys->number_batches++;
}

/**
 * Finds the first valid batch with doses for the given vaccine
 * @param sys           pointer to the system database
 * @param vaccine_name  name of the vaccine
 * @return              the first batch with doses left or NULL if none is found
 */
Batch* find_first_valid_batch(System* sys, char* vaccine_name) {
    Batch* current = sys->head_batch;

    while (current) {
        if (strcmp(current->vaccine_name, vaccine_name) == 0 && current->doses > 0) {
            return current;
        }

        current = current->next;
    }

    return NULL;
}

/**
 * Finds the batch that comes before another
 * @param sys          pointer to the system database
 * @param batch_code   batch code
 * @return             pointer to the previous batch or NULL if it doesn't exist
 */
Batch* get_previous_batch(System* sys, char* batch_code) {
    Batch* current = sys->head_batch;
    
    /* if given batch is the head */
    if (strcmp(current->batch_code, batch_code) == 0) {
        return NULL;
    }

    while (strcmp(current->next->batch_code, batch_code) != 0) {
        current = current->next;
    }

    return current;
}

/**
 * Separates a string into words (vaccines) ignoring the first letter (command)
 * @param input         string containing the command given
 * @param num_vaccines  number of vaccine names given
 */
char** get_vaccine_strings(char* input, int num_vaccines) {
	char** vaccines;
	char* token;
	int i;

	vaccines = malloc(num_vaccines * sizeof(char*));
	
	token = strtok(input, " "); 	/* first letter (l) will be ignored */
	
	/* adds every word to a vector */
	for (i = 0; i < num_vaccines; i++) {
		token = strtok(NULL, " ");

		/* removes '\n' from the last word */
		if (i == num_vaccines - 1) {
			token[strcspn(token, "\n")] = '\0';
		}
		
		vaccines[i] = strdup(token);
	}
	
	return vaccines;
}

/**
 * Frees the memory allocated for a batch
 * @param batch   pointer to the batch to free
 */
static void free_batch(Batch* batch) {
    free(batch->batch_code);
    free(batch->vaccine_name);
    free(batch);
}

/**
 * Frees all batch-related dynamically allocated memory from the system
 * @param head  pointer to the head of the linked list
 */
void free_batches(Batch* head) {
    Batch* current;
    
    while (head) {
        current = head;
        head = head->next;
        
        free_batch(current);
    }
}

/**
 * Deletes a batch from the system
 * @param sys   pointer to the system database
 * @param batch pointer to the batch to delete
 */
void delete_batch(System* sys, Batch* batch) {
    Batch* previous_batch = get_previous_batch(sys, batch->batch_code);

    if (previous_batch) {
        previous_batch->next = batch->next;
    }

    /* if it is the head batch */
    else {
        sys->head_batch = batch->next;
    }

    free_batch(batch);
    sys->number_batches--;
}