/**
 * Header file for the date structure
 * @file: date.h
 * @author: ist1114657 (Diogo Gaspar)
 */

#ifndef DATE
#define DATE

#define MINDAYMONTH		1			/**< min. value for day and month	    */
#define NUMMONTHS		12			/**< total number of months			    */


typedef struct System System;

/** structure of a date */
typedef struct Date {
	int day, month, year;			/**< day, month and year    			*/
} Date;


int is_valid_date(int day, int month);

int is_date_future(Date first_date, Date second_date);

Date create_date(int day, int month, int year);

int compare_dates(Date date1, Date date2);

void print_date(Date date);

void advance_time(System* sys, Date date);

#endif