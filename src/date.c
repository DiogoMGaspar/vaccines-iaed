/**
 * Every function related to the data structure
 * @file: date.c
 * @author: ist1114657 (Diogo Gaspar)
 */

#include <stdio.h>

#include "date.h"
#include "errors.h"
#include "system.h"

/**
 * Returns the number of days in a given month
 * No leap years
 * @param month	given month (1-12)
 * @return 		number of days in the given month
 */
static int days_in_month(int month) {
	int days[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
	return days[month - 1];
}

/**
 * Checks if a date is valid
 * The year is always assumed to be valid
 * @param day       day of the month
 * @param month     month of the year
 * @return          TRUE or FALSE based on the dates
 */
int is_valid_date(int day, int month) {
	if (month < MINDAYMONTH || month > NUMMONTHS) {
        return FALSE;
	}

    if (day < MINDAYMONTH || day > days_in_month(month)) {
        return FALSE;
	}

	return TRUE;
}

/**
 * Checks if the second date is after the first one
 * @param first_date    reference date
 * @param second_date   date to check
 * @return              TRUE or FALSE based on the dates
 */
int is_date_future(Date first_date, Date second_date) {
    if (compare_dates(first_date, second_date) > 0) {
        return FALSE;
    }

    return TRUE;
}

/**
 * Creates a date
 * @param day   day of the month
 * @param month month of the year
 * @param year  year
 * @return      returns a new date structure
 */
Date create_date(int day, int month, int year) {
    Date date = { day, month, year };
    return date;
}

/**
 * Compares two dates and returns:
 * @param date1	first date
 * @param date2 second date
 * @return		negative value if date1 is earlier,
 * positive if date1 is after, else 0
 */
int compare_dates(Date date1, Date date2) {
    if (date1.year != date2.year) 
        return date1.year - date2.year;
        
    if (date1.month != date2.month) 
        return date1.month - date2.month;

    return date1.day - date2.day;
}

/**
 * Prints a date in the format DD-MM-YYYY
 * @param date  date to print.
 */
void print_date(Date date) {
	printf("%02d-%02d-%d", date.day, date.month, date.year);
}

/**
 * Advances the system date
 * @param sys	pointer to the system database
 * @param date  new system date
 */
void advance_time(System* sys, Date date) {
    sys->date = date;
}