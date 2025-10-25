/**
 * Every function related to the vaccination structure
 * @file: vaccination.c
 * @author: ist1114657 (Diogo Gaspar)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "vaccination.h"
#include "errors.h"
#include "batch.h"
#include "user.h"
#include "system.h"

/**
 * Checks if there are too many doses
 * @param sys   pointer to the system database
 * @return 		TRUE or FALSE based on the number of doses
 */
int too_many_vaccines(System* sys) {
	return (sys->number_batches >= MAXVACCINES) ? TRUE : FALSE;
}

/**
 * Creates a new vaccination
 * @param sys           pointer to the system database
 * @param user          pointer to the user
 * @param batch         batch used to vaccinate
 * @return              a pointer to the new vaccination or NULL
 */
Vaccination* create_vaccination(System* sys, User* user, Batch* batch) {
    Vaccination* new_vaccination = (Vaccination*)malloc(sizeof(Vaccination));

    if (!new_vaccination) {
        return NULL;
    }

    new_vaccination->user = user;
    new_vaccination->batch = batch;
    new_vaccination->date = sys->date;
    new_vaccination->sys_next = NULL;
    new_vaccination->user_next = NULL;

    return new_vaccination;
}

/**
 * Adds a new vaccination to both the user and the system at the end
 * @param sys               pointer to the system database
 * @param user              pointer to the user
 * @param new_vaccination   pointer to the new vaccination
 */
void add_vaccination(System* sys, User* user, Vaccination* new_vaccination) {
    /* add to system */
    if (!sys->head_vaccination)
        sys->head_vaccination = new_vaccination;

    else
        sys->tail_vaccination->sys_next = new_vaccination;
    
    sys->tail_vaccination = new_vaccination;

    /* add to user */
    if (!user->head_vaccination)
        user->head_vaccination = new_vaccination;

    else
        user->tail_vaccination->user_next = new_vaccination;
    
    user->tail_vaccination = new_vaccination;
}

/**
 * Checks if a vaccine with the same name already exists
 * @param sys           pointer to the system database
 * @param vaccine_name  name of the vaccine
 * @return              TRUE or FALSE based on the vaccine name
 */
int vaccine_exists(System* sys, char* vaccine_name) {
	Batch* current = sys->head_batch;

    while (current) {
        if (strcmp(current->vaccine_name, vaccine_name) == 0) {
            return TRUE;
        }

        current = current->next;
    }

	return FALSE;
}

/**
 * Vaccinates a user with a specific vaccine from a given batch
 * @param sys       pointer to the system database
 * @param user      user to be vaccinated
 * @param batch     vaccine batch to be used
 */
void apply_vaccination(System* sys, User* user, Batch* batch) {
    Vaccination* vaccination = create_vaccination(sys, user, batch);

    add_vaccination(sys, user, vaccination);
    batch->doses--;
    batch->num_applications++;
}

/**
 * Prints a vaccination
 * Format: user_name batch_code date
 * @param vaccination   vaccination to print
 */
void print_vaccination(Vaccination* vaccination) {
    printf("%s %s ", vaccination->user->user_name, vaccination->batch->batch_code);
    print_date(vaccination->date);
    putchar('\n');
}

/**
 * Prints all vaccinations in the system
 * @param sys   pointer to the system database
 */
void print_all_vaccinations(System* sys) {
    Vaccination* current = sys->head_vaccination;

	while (current) {
		print_vaccination(current);
		current = current->sys_next;
	}
}

/**
 * Prints a user's vaccinations
 * @param user  pointer to the user to print
 */
void print_user_vaccinations(User* user) {
    Vaccination* current = user->head_vaccination;

	while (current) {
		print_vaccination(current);
		current = current->user_next;
	}
}

/**
 * Frees all the memory allocated for the vaccinations
 * @param sys   pointer to the system database
 */
void free_vaccinations(System* sys) {
    Vaccination* current = sys->head_vaccination;
    Vaccination* temp;

    while (current) {
        temp = current;
        current = current->sys_next;

        free(temp);
    }
}

/**
 * Deletes a vaccination record from the system and user list
 * @param sys          pointer to the system database
 * @param user         pointer to the user who was vaccinated
 * @param vaccination  pointer to the vaccination
 */
void delete_vaccination(System* sys, User* user, Vaccination* vaccination) {
    Vaccination** previous_user_vac = &user->head_vaccination;
    Vaccination** previous_system_vac = &sys->head_vaccination;

    /* delete from user list */
    while (*previous_user_vac != vaccination) {
        previous_user_vac = &(*previous_user_vac)->user_next;
    }

    *previous_user_vac = vaccination->user_next;

    /* delete from system list */
    while (*previous_system_vac != vaccination) {
        previous_system_vac = &((*previous_system_vac)->sys_next);
    }
    
    *previous_system_vac = vaccination->sys_next;

    free(vaccination);
}