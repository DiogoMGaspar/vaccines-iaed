/**
 * A program to manage vaccines and their usage
 * @file: project.c
 * @author: ist1114657 (Diogo Gaspar)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "system.h"


/**
 * Reads the input and applies every command accordingly
 * @return always returns 0
 */
int main(int argc, char* argv[]) {
    char buf[BUFMAX];
	char command;
	System sys;
	
	system_init(&sys, argc, argv);

	/* main loop */
	while (fgets(buf, BUFMAX, stdin)) {
		command = buf[0];
		switch (command) {
			case 'q': free_all(&sys); return 0;
			case 'c': batch_creator_processor(&sys, buf); break;
			case 'l': list_batches(&sys, buf); break;
			case 'a': vaccine_application_processor(&sys, buf); break;
			case 'r': remove_vaccine(&sys, buf); break;
			case 'd': vaccination_deletion_processor(&sys, buf); break;
			case 'u': list_vaccinations(&sys, buf); break;
			case 't': time_processor(&sys, buf); break;
			default : break;
		}
	}

    return 0;
}