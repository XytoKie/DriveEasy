#ifndef VEHICLES_H
#define VEHICLES_H

#include "rental_agency.h"

/* Capacity that belongs to an element count (see the memory
 * invariant in rental_agency.h).  Exposed so that load_vehicles()
 * can allocate exactly the right amount of memory. */
int vehicle_capacity_for(int count);

/* Reads a new vehicle and appends it to the fleet.  Grows the array
 * with realloc (doubling) when it is full.
 * Returns the (possibly moved) array, or NULL if memory ran out
 * (the old array is then still valid). */
Vehicle *add_vehicle(Vehicle *fleet, int *count);

/* Linear search by ID. Returns a pointer into the fleet or NULL. */
Vehicle *find_vehicle_by_id(Vehicle *fleet, int count, int id);

/* Prints the table header used by list_vehicles(). */
void print_vehicle_header(void);

/* Prints one table row for a single vehicle. */
void print_vehicle(const Vehicle *v);

/* Prints the table header and all rows (optionally only the
 * available vehicles). Prints "The fleet is empty." if count == 0. */
void list_vehicles(const Vehicle *fleet, int count, bool only_available);

/* Changes the daily price of the vehicle with the given ID.
 * Returns OK, ERR_NOT_FOUND or ERR_INVALID. */
int update_price(Vehicle *fleet, int count, int id);

/* Removes a vehicle after a y/n confirmation.  Not allowed while the
 * vehicle is rented.  Returns OK, ERR_NOT_FOUND, ERR_UNAVAILABLE or
 * ERR_CANCELLED; *count is decreased on success. */
int remove_vehicle(Vehicle *fleet, int *count, int id);

/* Swaps the contents of two vehicles (used by sort_by_price). */
void swap_vehicles(Vehicle *a, Vehicle *b);

/* Sorts the fleet by daily price, cheapest first (insertion sort). */
void sort_by_price(Vehicle *fleet, int count);

/* switch on the category character: "Economy", "SUV", "Luxury",
 * "Van" or "Unknown". */
const char *category_name(char category);

/* switch on the category character: insurance price per day. */
float insurance_per_day(char category);

/* Runs the vehicle sub-menu in a loop until the user chooses 0.
 * Takes a pointer to the fleet pointer because add_vehicle() may
 * move the array with realloc. */
void vehicle_management(Vehicle **fleet, int *count);

#endif /* VEHICLES_H */