/**
 * Every function related to the system structure, executes commands from main
 * @file: system.c
 * @author: ist1114657 (Diogo Gaspar)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "errors.h"
#include "batch.h"
#include "user.h"
#include "vaccination.h"
#include "system.h"

/** 
 * Counts all words in a string
 * @param string    words to be counted
 * @return          returns the number of words counted
 */
static int count_words(const char* string) {
    int counter = 0, in_word = 0;

    while (*string) {
        if (!isspace((unsigned char)*string)) {
            if (!in_word) {
                counter++;
                in_word = 1;
            }
        }

        else
            in_word = 0;

        string++;
    }
    
    return counter;
}

/**
 * Initialises the system
 * @param sys   pointer to the system database
 * @param argc 		number of command-line arguments
 * @param argv 		array with the argument strings
 */
void system_init(System* sys, int argc, char* argv[]) {
    sys->number_batches = 0;
    sys->number_users = 0;
    
    sys->date = DEFAULTDATE;
    
    sys->head_batch = NULL;
    sys->head_vaccination = NULL;

    sys->hash_map_size = MINHASH_SIZE;
    sys->user_hashmap = (User**)calloc(sys->hash_map_size, sizeof(User*));
        
    sys->language = set_language(argc, argv);
}

/**
 * Handles the "t" command process
 * Updates the system time and prints it
 * Prints current date if no arguments are given
 * @param sys       pointer to the system database
 * @param input     string containing the command given
 */
void time_processor(System* sys, char* input) {
    int num_arguments, day, month, year;
    Date date;

    num_arguments = sscanf(input, "t %d-%d-%d", &day, &month, &year);

    /* prints current date if none is given */
    if (num_arguments != 3) {
        print_date(sys->date);
        putchar('\n');
        return;
    }

    /* check if date is valid and in the future */
	if (!is_valid_date(day, month) ||
        !is_date_future(sys->date, create_date(day, month, year))) {
		throw_error(EINVDATE, sys->language, NULL);
		return;
	}

    /* update and print the new system date*/
    date = create_date(day, month, year);
    advance_time(sys, date);
    print_date(sys->date);
    putchar('\n');
}

/**
 * Handles the "c" command process
 * Creates a new batch and adds it to the system
 * @param sys       pointer to the system database
 * @param input     string containing the command given
 */
void batch_creator_processor(System* sys, char* input) {
    int day, month, year, doses;
    char temp_batch[BUFMAX], temp_vaccine[BUFMAX];
    Batch* new_batch;
    
    sscanf(input, "c %s %d-%d-%d %d %s",
        temp_batch, &day, &month, &year, &doses, temp_vaccine);

    if (!is_valid_batch(sys, temp_batch, temp_vaccine, doses, day, month, year)) {
        return;
    }

    new_batch = create_batch(temp_batch, temp_vaccine, doses, day, month, year);
    
    if (!new_batch) {
        throw_error(ENOMEMORY, sys->language, NULL);
        return;
    }

    add_batch(sys, new_batch);

    printf("%s\n", new_batch->batch_code);
}

/**
 * Handles the "l" command process
 * Lists either specific batches or all batches based on input
 * @param sys       pointer to the system database
 * @param input     string containing the command given
 */
void list_batches(System* sys, char* input) {
	int i, num_vaccines = count_words(input) - 1; 	/* ignore first letter */
	char** vaccines;

	/* prints all batches if none is given */
	if (num_vaccines == 0) {
		print_all_batches(sys);
		return;
	}
    
	/* if given vaccines */
	vaccines = get_vaccine_strings(input, num_vaccines);

	/* prints provided batches only */
	print_given_batches(sys, vaccines, num_vaccines);

	/* free memory */
    for (i = 0; i < num_vaccines; i++) {
        free(vaccines[i]);
    }
    free(vaccines);
}

/**
 * Reads the input for the "a" command (vaccine application)
 * @param input         string given as the input
 * @param user_name     string to store user name
 * @param vaccine_name  string to store vaccine name
 */
static void read_a_input(char* input, char* user_name, char* vaccine_name) {
    if (input[2] == '\"')
        /* [] defines the string; ^ means "not"*/
        sscanf(input, "a \"%[^\"]\" %s", user_name, vaccine_name);
        
    else
        sscanf(input, "a %s %s", user_name, vaccine_name);
}

/**
 * Handles the "a" command process
 * Verifies the input and vaccinates the given user
 * @param sys       pointer to the system database
 * @param input     string containing the command given
 */
void vaccine_application_processor(System* sys, char* input) {
    char user_name[BUFMAX], vaccine_name[BUFMAX];
    Batch* batch;
    User* user;

    read_a_input(input, user_name, vaccine_name);

    batch = find_first_valid_batch(sys, vaccine_name);

    if (!batch) {
        throw_error(ENOSTOCK, sys->language, NULL);
        return;
    }

    /* adds the vaccination to an existing user or creates a new one */
    user = get_or_create_user(sys, user_name);

    if (is_vaccinated(sys, user, vaccine_name)) {
        throw_error(EVACCINATED, sys->language, NULL);
        return;
    }

    apply_vaccination(sys, user, batch);

    printf("%s\n", batch->batch_code);
}

/**
 * Reads the input for the "u" command (list vaccinations)
 * @param input         string given as the input
 * @param user_name     string to store user name
 */
static void read_u_command(char* input, char* user_name) {
    if (input[2] == '\"')
        /* [] defines the string; ^ means "not"*/
        sscanf(input, "u \"%[^\"]\"", user_name);

    else
        sscanf(input, "u %s", user_name);
}

/**
 * Handles the "u" command
 * Prints all vaccinations or a specific user's vaccinations
 * @param sys       pointer to the system database
 * @param input     string containing the command given
 */
void list_vaccinations(System* sys, char* input) {
    int length;
    char user_name[BUFMAX];
    User* user;
    
    length = strlen(input);
    
    /* prints all vaccinations if no user is given*/
    if (length <= 2) {
        print_all_vaccinations(sys);
        return;
    }

    read_u_command(input, user_name);
    
    user = find_user(sys, user_name);

    if (!user) {
        throw_error(ENOUSER, sys->language, user_name);
        return;
    }

    print_user_vaccinations(user);
    return;
}

/**
 * Handles the "r" command
 * Deletes a batch from the system or removes its doses
 * @param sys       pointer to the system database
 * @param input     string containing the command given
 */
void remove_vaccine(System* sys, char* input) {
    char batch_code[BUFMAX];
    Batch* batch;

    sscanf(input, "r %s", batch_code);

    batch = find_batch(sys, batch_code);

    if (!batch) {
        throw_error(ENOBATCH, sys->language, batch_code);
        return;
    }

    /* print early because we might free the batch */
    printf("%d\n", batch->num_applications);

    /* deletes the batch if it hasn't been used */
    if (batch->num_applications == 0)
        delete_batch(sys, batch);

    /* else remove all remaining doses */
    else
        batch->doses = 0;
}

/**
 * Reads the input for the "d" command (delete vaccine registry)
 * @param input         string given as the input
 * @param user_name     string to store the user name
 * @param date          pointer to store the date
 * @param batch_code    string to store the batch code
 * @param date_filter   pointer to store the date filter
 * @param batch_filter  pointer to store the batch filter
 */
static void read_d_command(char* input, char* user_name,
    Date* date, char* batch_code, int* date_filter, int* batch_filter) {

    int day, month, year, num_arguments = 0;

    if (input[2] == '\"')
    /* [] defines the string; ^ means "not"*/
        num_arguments = sscanf(input, "d \"%[^\"]\" %d-%d-%d %s",
                            user_name, &day, &month, &year, batch_code);
    else
        num_arguments = sscanf(input, "d %s %d-%d-%d %s",
                            user_name, &day, &month, &year, batch_code);

    /* flags to guarantee we delete the correct vaccinations (filter) */
    *date_filter = (num_arguments >= 4);
    *batch_filter = (num_arguments == 5);

    if (*date_filter) {
        *date = create_date(day, month, year);
    }
}

/**
 * Validates the data necessary to delete a vaccination
 * Throws errors if needed
 * @param sys           pointer to the system database
 * @param user          pointer to store the user
 * @param user_name     user name to be checked
 * @param date          date to be checked
 * @param batch_code    batch code to be checked
 * @param date_filter   if input had a date
 * @param batch_filter  if input had a batch
 * @return              TRUE or FALSE based on the data
 */
static int is_valid_deletion(System* sys, User** user, char* user_name,
    Date date, char* batch_code, int date_filter, int batch_filter) {

    *user = find_user(sys, user_name);

    if (!*user) {
        throw_error(ENOUSER, sys->language, user_name);
        return FALSE;
    }

    if (date_filter && (!is_valid_date(date.day, date.month) ||
        !is_date_future(date, sys->date))) {
        throw_error(EINVDATE, sys->language, NULL);
        return FALSE;
    }

    if (batch_filter && !find_batch(sys, batch_code)) {
        throw_error(ENOBATCH, sys->language, batch_code);
        return FALSE;
    }

    return TRUE;
}

/**
 * Handles the "d" command
 * Deletes vaccination registries according to the input
 * Also deletes the user if it has no vaccinations at the end
 * @param sys       pointer to the system database
 * @param input     string containing the command given
 */
void vaccination_deletion_processor(System* sys, char* input) {
    int num_deletions = 0, date_filter, batch_filter;
    char user_name[BUFMAX], batch_code[BUFMAX];
    Date date;
    Vaccination* current;
    Vaccination* temp;
    User* user;

    read_d_command(input, user_name, &date, batch_code, &date_filter, &batch_filter);
    
    if (!is_valid_deletion(sys, &user, user_name,
        date, batch_code, date_filter, batch_filter)) {
        return;
    }

    current = user->head_vaccination;

    while (current) {
        temp = current;
        current = current->user_next;

        /* check the filters */
        if (date_filter && compare_dates(temp->date, date) != 0)
            continue;
        
        if (batch_filter && (strcmp(temp->batch->batch_code, batch_code) != 0))
            continue;
        
        delete_vaccination(sys, user, temp);
        num_deletions++;
    }

    /* if user has no vaccinations, delete it */
    if (user->head_vaccination == NULL) {
        delete_user(sys, user);
    }
    
    printf("%d\n", num_deletions);
}

/**
 * Handles the "q" command process
 * Frees all the memory allocated in the system
 * @param sys    pointer to the system database
 */
void free_all(System* sys) {
    free_batches(sys->head_batch);
    free_vaccinations(sys);
    free_users(sys);
}