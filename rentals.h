#ifndef RENTALS_H
#define RENTALS_H

#include "rental_agency.h"

/* Builds a Date from its parts and returns it BY VALUE.  Added
 * to cover the "struct returned by value" return type from the
 * project spec (page 10). */
Date make_date(int day, int month, int year);

/* price_per_day * days + insurance_per_day(category) * days */
float calculate_rental_cost(const Vehicle *v, int days, bool insurance);

/* (actual - booked) * price_per_day * LATE_FEE_FACTOR, or 0.0. */
float calculate_late_fee(const Vehicle *v, int booked, int actual);

/* Asks for the payment method, fills the matching union member and
 * returns OK or an error code. */
int process_payment(Payment *p, float amount_due);

/* mallocs a node, copies data, inserts it at the front.
 * Returns the new head, or NULL on memory failure. */
Rental *add_rental(Rental *head, Rental data);

/* Returns the active rental for a vehicle, or NULL. */
Rental *find_active_rental(Rental *head, int vehicle_id);

/* Prints all active rentals with the payment method and its detail. */
void print_active_rentals(const Rental *head,
                          const Vehicle *fleet, int vc,
                          const Customer *cust, int cc);

/* Frees every node of the list (saves next before free). */
void free_rentals(Rental *head);

void rental_management(Vehicle *fleet, int vc,
                       Customer *cust, int cc,
                       Rental **head);


#endif /* RENTALS_H */