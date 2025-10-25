/**
 * Header file for the errors functionality
 * @file: errors.h
 * @author: ist1114657 (Diogo Gaspar)
 */

#ifndef ERRORS
#define ERRORS

#define NUM_LANGUAGES   2       /**< number of supported languages		    */
#define NUM_ERRORS      12      /**< number of error messages			    */
#define ENGLISH			0       /**< english errors index (default)         */


typedef struct System System;

/** Assigns an index to every error */
typedef enum {
    E2MANYVAC,
    EDUPBATCH,
    EINVBATCH,
    EINVNAME,
    EINVDATE,
    EINVQUANT,
    ENOVAC,
    ENOSTOCK,
    EVACCINATED,
    ENOBATCH,
    ENOUSER,
    ENOMEMORY
} ErrorCode;


int set_language(int argc, char* argv[]);

void throw_error(ErrorCode error, int language, char* prefix);

#endif