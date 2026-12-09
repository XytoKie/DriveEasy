#include "customers.h"
#include "menus.h"
#include "input.h"
#include "errors.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Same power-of-two invariant as the fleet (see rental_agency.h). */
static int customer_capacity_for(int count)
{
    int cap = START_CAPACITY;
    while (cap < count) cap *= 2;
    return cap;
}

/* count is exactly at a power-of-two boundary >= START_CAPACITY */
static bool customer_capacity_is_full(int count)
{
    return count >= START_CAPACITY && (count & (count - 1)) == 0;
}

static int next_customer_id(const Customer *list, int count)
{
    int i, max = 0;
    for (i = 0; i < count; i++)
        if (list[i].id > max) max = list[i].id;
    return max + 1;
}

/* Reads a new customer and appends it, growing the array if needed.
 * Returns the (possibly moved) array, or NULL on memory failure
 * (the old array is still valid in that case). */
Customer *add_customer(Customer *list, int *count)
{
    Customer  c = {0};
    Customer *tmp;
    int       new_cap;

    if (count == NULL) return list;

    if (list == NULL) {
        list = calloc((size_t)START_CAPACITY, sizeof(Customer));
        if (list == NULL) {
            printf("Error: out of memory.\n");
            return NULL;
        }
    }

    if (!read_word("First name: ", c.first_name, MAX_WORD)) {
        printf("Invalid first name. Customer not added.\n");
        return list;
    }
    if (!read_word("Last name: ", c.last_name, MAX_WORD)) {
        printf("Invalid last name. Customer not added.\n");
        return list;
    }

    c.id = next_customer_id(list, *count);

    if (customer_capacity_is_full(*count)) {
        new_cap = customer_capacity_for(*count + 1);
        tmp = realloc(list, (size_t)new_cap * sizeof(Customer));
        if (tmp == NULL) {
            printf("Error: out of memory. Customer not added.\n");
            return NULL;
        }
        list = tmp;
    }

    list[*count] = c;
    (*count)++;

    printf("Customer #%d (%s %s) registered.\n",
           c.id, c.first_name, c.last_name);
    return list;
}

Customer *find_customer_by_id(Customer *list, int count, int id)
{
    int i;
    if (list == NULL) return NULL;
    for (i = 0; i < count; i++)
        if (list[i].id == id) return &list[i];
    return NULL;
}

void print_customer_header(void)
{
    printf("%-4s %-20s %-20s\n", "ID", "First name", "Last name");
    printf("---------------------------------------------\n");
}

void print_customer(const Customer *c)
{
    if (c == NULL) return;
    printf("%-4d %-20s %-20s\n", c->id, c->first_name, c->last_name);
}

void list_customers(const Customer *list, int count)
{
    int i;
    if (list == NULL || count == 0) {
        printf("There are no customers.\n");
        return;
    }
    print_customer_header();
    for (i = 0; i < count; i++) print_customer(&list[i]);
}

/* Runs the customer sub-menu until the user chooses 0. */
void customer_management(Customer **list, int *count)
{
    int choice;
    int id;
    Customer *tmp;
    Customer *c;

    if (list == NULL || count == NULL) return;

    do {
        choice = show_customer_menu();

        switch (choice) {
            case 1:
                tmp = add_customer(*list, count);
                if (tmp == NULL) {
                    printf("Error: %s.\n", error_message(ERR_MEMORY));
                } else {
                    *list = tmp;
                }
                break;

            case 2:
                list_customers(*list, *count);
                break;

            case 3:
                if (!read_int("Customer ID: ", &id)) {
                    printf("Error: %s.\n", error_message(ERR_INVALID));
                    break;
                }
                c = find_customer_by_id(*list, *count, id);
                if (c == NULL) {
                    printf("Error: %s (ID %d).\n",
                           error_message(ERR_NOT_FOUND), id);
                } else {
                    print_customer_header();
                    print_customer(c);
                }
                break;

            case 0:
                break;

            default:
                printf("Invalid choice.\n");
                break;
        }
    } while (choice != 0);
}