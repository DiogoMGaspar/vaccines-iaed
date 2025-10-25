/**
 * Header file for the vaccination strucure
 * @file: vaccination.h
 * @author: ist1114657 (Diogo Gaspar)
 */

#ifndef VACCINATION
#define VACCINATION

#include "date.h"
#include "batch.h"
#include "errors.h"

typedef struct System System;
typedef struct User User;

/* structure of a vaccination */
typedef struct Vaccination {
    User* user;                     /**< pointer to the vaccinated user     */
    Batch* batch;                   /**< pointer to the batch used          */
    Date date;                      /**< date of the vaccination            */
    struct Vaccination* user_next;  /**< next user vaccination              */
    struct Vaccination* sys_next;   /**< next system vaccination            */
} Vaccination;


int too_many_vaccines(System* sys);

Vaccination* create_vaccination(System* sys, User* user, Batch* batch);

void add_vaccination(System* sys, User* user, Vaccination* new_vaccination);

int vaccine_exists(System* sys, char* vaccine_name);

void apply_vaccination(System* sys, User* user, Batch* batch);

void print_vaccination(Vaccination* vaccination);

void print_all_vaccinations(System* sys);

void print_user_vaccinations(User* user);

void free_vaccinations(System* sys);

void delete_vaccination(System* sys, User* user, Vaccination* vaccination);

#endif