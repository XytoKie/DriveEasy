#include "files.h"
#include "vehicles.h"
#include "errors.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Same power-of-two rule as vehicles / customers. */
static int capacity_for(int count)
{
    int cap = START_CAPACITY;
    while (cap < count) cap *= 2;
    return cap;
}

/* -------------------------------------------------------------- */
/* Saving                                                         */
/* -------------------------------------------------------------- */

int save_all(const Vehicle *fleet, int vc,
             const Customer *cust, int cc,
             const Rental *head)
{
    FILE *fp;
    int i;
    const Rental *r;
    int rental_count = 0;

    /* -------- vehicles -------- */
    fp = fopen(VEHICLES_FILE, "w");
    if (fp == NULL) {
        fprintf(stderr, "Error: cannot write %s\n", VEHICLES_FILE);
        return ERR_FILE;
    }
    fprintf(fp, "%d\n", vc);
    for (i = 0; i < vc; i++) {
        fprintf(fp, "%d %s %s %s %c %d %.2f %d\n",
                fleet[i].id, fleet[i].brand, fleet[i].model,
                fleet[i].plate, fleet[i].category, fleet[i].year,
                fleet[i].price_per_day, fleet[i].available ? 1 : 0);
    }
    fclose(fp);

    /* -------- customers -------- */
    fp = fopen(CUSTOMERS_FILE, "w");
    if (fp == NULL) {
        fprintf(stderr, "Error: cannot write %s\n", CUSTOMERS_FILE);
        return ERR_FILE;
    }
    fprintf(fp, "%d\n", cc);
    for (i = 0; i < cc; i++)
        fprintf(fp, "%d %s %s\n",
                cust[i].id, cust[i].first_name, cust[i].last_name);
    fclose(fp);

    /* -------- rentals -------- */
    for (r = head; r != NULL; r = r->next) rental_count++;

    fp = fopen(RENTALS_FILE, "w");
    if (fp == NULL) {
        fprintf(stderr, "Error: cannot write %s\n", RENTALS_FILE);
        return ERR_FILE;
    }
    fprintf(fp, "%d\n", rental_count);
    for (r = head; r != NULL; r = r->next) {
        fprintf(fp, "%d %d %d %d %d %d %d %d %.2f %d %c ",
                r->id, r->vehicle_id, r->customer_id,
                r->start.day, r->start.month, r->start.year,
                r->days, r->insurance ? 1 : 0,
                r->total_cost, r->active ? 1 : 0,
                r->payment.method);
        if (r->payment.method == 'C')
            fprintf(fp, "%s\n", r->payment.details.card_number);
        else
            fprintf(fp, "%.2f\n", r->payment.details.cash_given);
    }
    fclose(fp);

    printf("Saved %d vehicles, %d customers and %d rentals.\n",
           vc, cc, rental_count);
    return OK;
}

/* -------------------------------------------------------------- */
/* Loading                                                        */
/* -------------------------------------------------------------- */

Vehicle *load_vehicles(const char *filename, int *count)
{
    FILE *fp;
    int   n, i, cap;
    Vehicle *arr;

    if (count == NULL) return NULL;
    *count = 0;

    fp = fopen(filename, "r");
    if (fp == NULL) return NULL;                  /* missing file: not an error */

    if (fscanf(fp, "%d", &n) != 1 || n < 0) {
        fprintf(stderr, "Error: bad header in %s\n", filename);
        fclose(fp);
        return NULL;
    }

    cap = capacity_for(n);
    arr = calloc((size_t)cap, sizeof(Vehicle));
    if (arr == NULL) { fclose(fp); return NULL; }

    for (i = 0; i < n; i++) {
        char cat;
        int  avail;
        int  rc = fscanf(fp, "%d %29s %29s %9s %c %d %f %d",
                         &arr[i].id, arr[i].brand, arr[i].model,
                         arr[i].plate, &cat, &arr[i].year,
                         &arr[i].price_per_day, &avail);
        if (rc != 8) {
            fprintf(stderr,
                    "Error: bad vehicle record on line %d of %s\n",
                    i + 2, filename);
            break;
        }
        arr[i].category  = cat;
        arr[i].available = (avail != 0);
    }
    fclose(fp);
    *count = i;
    return arr;
}

Customer *load_customers(const char *filename, int *count)
{
    FILE *fp;
    int   n, i, cap;
    Customer *arr;

    if (count == NULL) return NULL;
    *count = 0;

    fp = fopen(filename, "r");
    if (fp == NULL) return NULL;

    if (fscanf(fp, "%d", &n) != 1 || n < 0) {
        fprintf(stderr, "Error: bad header in %s\n", filename);
        fclose(fp);
        return NULL;
    }

    cap = capacity_for(n);
    arr = calloc((size_t)cap, sizeof(Customer));
    if (arr == NULL) { fclose(fp); return NULL; }

    for (i = 0; i < n; i++) {
        if (fscanf(fp, "%d %29s %29s",
                   &arr[i].id, arr[i].first_name, arr[i].last_name) != 3) {
            fprintf(stderr,
                    "Error: bad customer record on line %d of %s\n",
                    i + 2, filename);
            break;
        }
    }
    fclose(fp);
    *count = i;
    return arr;
}

Rental *load_rentals(const char *filename)
{
    FILE *fp;
    int   n, i;
    Rental *head = NULL;
    Rental  tmp;

    fp = fopen(filename, "r");
    if (fp == NULL) return NULL;

    if (fscanf(fp, "%d", &n) != 1 || n < 0) {
        fprintf(stderr, "Error: bad header in %s\n", filename);
        fclose(fp);
        return NULL;
    }

    for (i = 0; i < n; i++) {
        char      method;
        int       ins, act;
        Rental   *node;
        int       rc = fscanf(fp, "%d %d %d %d %d %d %d %d %f %d %c",
                              &tmp.id, &tmp.vehicle_id, &tmp.customer_id,
                              &tmp.start.day, &tmp.start.month, &tmp.start.year,
                              &tmp.days, &ins, &tmp.total_cost, &act, &method);
        if (rc != 11) {
            fprintf(stderr,
                    "Error: bad rental record on line %d of %s\n",
                    i + 2, filename);
            break;
        }
        tmp.insurance = (ins != 0);
        tmp.active    = (act != 0);
        tmp.payment.method = method;

        if (method == 'C') {
            char card[MAX_WORD];
            if (fscanf(fp, " %29s", card) != 1) {
                fprintf(stderr,
                        "Error: bad card number on line %d of %s\n",
                        i + 2, filename);
                break;
            }
            strncpy(tmp.payment.details.card_number, card, CARD_DIGITS);
            tmp.payment.details.card_number[CARD_DIGITS] = '\0';
        } else {
            float cash;
            if (fscanf(fp, " %f", &cash) != 1) {
                fprintf(stderr,
                        "Error: bad cash amount on line %d of %s\n",
                        i + 2, filename);
                break;
            }
            tmp.payment.details.cash_given = cash;
        }

        node = malloc(sizeof(Rental));
        if (node == NULL) break;
        *node = tmp;
        node->next = head;
        head = node;
    }
    fclose(fp);
    return head;
}