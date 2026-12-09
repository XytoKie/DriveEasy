#ifndef FILES_H
#define FILES_H

#include "rental_agency.h"

/* Writes the three text files. Returns OK or ERR_FILE. */
int save_all(const Vehicle *fleet, int vc,
             const Customer *cust, int cc,
             const Rental *head);

/* Loads the fleet. Returns a NEW array (capacity
 * vehicle_capacity_for(count), see rental_agency.h) or NULL if the
 * file is missing / memory ran out. *count is set to the number of
 * records read successfully. */
Vehicle *load_vehicles(const char *filename, int *count);

/* Same for the customers. */
Customer *load_customers(const char *filename, int *count);

/* Rebuilds the linked list of rentals. Returns its head (may be NULL). */
Rental *load_rentals(const char *filename);

#endif /* FILES_H */