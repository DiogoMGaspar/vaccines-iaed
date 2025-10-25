/**
 * Every function related to throwing errors
 * @file: errors.c
 * @author: ist1114657 (Diogo Gaspar)
 */

#include <stdio.h>
#include <string.h>

#include "errors.h"
#include "system.h"

/** Matrix with all the error message strings in every language */
const char* error_messages[NUM_LANGUAGES][NUM_ERRORS] = {
    {   /* English messages */
        "too many vaccines",
        "duplicate batch number",
        "invalid batch",
        "invalid name",
        "invalid date",
        "invalid quantity",
        "no such vaccine",
        "no stock",
        "already vaccinated",
        "no such batch",
        "no such user",
        "no memory"
    },
    {   /* Portuguese messages */
        "demasiadas vacinas",
        "número de lote duplicado",
        "lote inválido",
        "nome inválido",
        "data inválida",
        "quantidade inválida",
        "vacina inexistente",
        "esgotado",
        "já vacinado",
        "lote inexistente",
        "utente inexistente",
        "sem memória"
    }
};

/** Prints an error message
 * @param error     error code for the message
 * @param language  language in use
 * @param prefix    optional prefix for some error messages
 */
void throw_error(ErrorCode error, int language, char* prefix) {
    if (prefix)
        printf("%s: %s\n", prefix, error_messages[language][error]);
    else
        puts(error_messages[language][error]);
}

/**
 * Sets the program's language
 * Supports multiple languages altough only 2 are used
 * @param argc 		number of command-line arguments
 * @param argv 		array with the argument strings
 * @return 			returns the selected language's index
 */
int set_language(int argc, char* argv[]) {
    int i, j;
    int language = ENGLISH;  /* default language */

    /** Vector with every language string code */
    static const char* languages[NUM_LANGUAGES] = { "en", "pt" };

    for (i = 1; i < argc; i++) {
        for (j = 0; j < NUM_LANGUAGES; j++) {
            if (strcmp(argv[i], languages[j]) == 0) {
                language = j;
                return language;
            }
        }
    }

    return language;
}