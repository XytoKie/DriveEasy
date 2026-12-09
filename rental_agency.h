#ifndef RENTAL_AGENCY_H
#define RENTAL_AGENCY_H

/* ---------------------------------------------------------------
 * DriveEasy - Vehicle Rental Agency
 * Shared data model, constants and status codes.
 *
 * NOTE ON HEADERS: <stdbool.h> is included because the given data model uses `bool`.
 * --------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

/* ------------------------- constants ------------------------- */
#define MAX_WORD 30        /* brand, model, names */
#define MAX_PLATE 10       /* licence plate */
#define CARD_DIGITS 16     /* card number length */
#define START_CAPACITY 4   /* first malloc size of arrays */
#define MIN_YEAR 1990
#define CURRENT_YEAR 2026
#define MIN_PRICE 10.0f
#define MAX_PRICE 1000.0f
#define MAX_RENTAL_DAYS 30
#define LATE_FEE_FACTOR 1.5f

#define VEHICLES_FILE  "vehicles.txt"
#define CUSTOMERS_FILE "customers.txt"
#define RENTALS_FILE   "rentals.txt"

/* status codes returned by functions */
#define OK               0
#define ERR_NOT_FOUND   -1
#define ERR_INVALID     -2
#define ERR_UNAVAILABLE -3
#define ERR_MEMORY      -4
#define ERR_FILE        -5
#define ERR_CANCELLED   -6   /* added by us: user answered 'n' to a
                                confirmation question */
#define ERR_NO_RENTAL   -7   /* added by us: no active rental for this
                                vehicle (used by return_vehicle) */

/* ------------------------- structures ------------------------ */

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    int   id;                    /* unique, assigned by the program */
    char  brand[MAX_WORD];
    char  model[MAX_WORD];
    char  plate[MAX_PLATE];      /* unique */
    char  category;              /* 'E' Economy, 'S' SUV,
                                    'L' Luxury, 'V' Van */
    int   year;
    float price_per_day;         /* in EUR */
    bool  available;
} Vehicle;

typedef struct {
    int  id;                     /* unique, assigned by the program */
    char first_name[MAX_WORD];
    char last_name[MAX_WORD];
} Customer;

typedef union {
    char  card_number[CARD_DIGITS + 1];
    float cash_given;
} PaymentDetails;

typedef struct {
    char method;                 /* 'C' card, 'H' cash */
    PaymentDetails details;
} Payment;

/* A rental is a node of a singly linked list */
typedef struct Rental {
    int      id;
    int      vehicle_id;
    int      customer_id;
    Date     start;              /* nested structure */
    int      days;               /* booked number of days */
    bool     insurance;
    float    total_cost;         /* rental price + any late fee */
    Payment  payment;            /* nested structure with a union */
    bool     active;             /* true while the car is still out */
    struct Rental *next;
} Rental;

/* ---------------------------------------------------------------
 * MEMORY INVARIANT -important for add_vehicle / load_vehicles-
 * The capacity of the fleet / customer array is ALWAYS
 *     capacity = smallest power of two >= max(count, START_CAPACITY)
 * The array starts with START_CAPACITY elements, add_vehicle() doubles
 * it when it is full, and load_vehicles()/load_customers() must
 * allocate exactly that many elements.  add_vehicle() relies on this
 * invariant because its prototype does not receive a capacity value.
 * --------------------------------------------------------------- */

#endif /* RENTAL_AGENCY_H */
