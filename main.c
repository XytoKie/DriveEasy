#include "rental_agency.h"
#include "vehicles.h"
#include "customers.h"
#include "rentals.h"
#include "menus.h"
#include "input.h"
#include "errors.h"
#include "files.h"

int main(void)
{
    /* --------------------------------------------
     * Team members:
     * 1. Efe Dagli, Student ID: 100011973
     *    Responsible for: Vehicle management (V1-V7)
     * 2. Abigael Kieru, Student ID: 100012082
     *    Responsible for: Customer management (C1-C3),
     *    saving and loading
     * 3. Vasyl Khomenko, Student ID: 100011724
     *    Responsible for: Renting, returning and payment
     * -------------------------------------------- */

    Vehicle  *fleet        = NULL;
    int       vehicle_count = 0;
    Customer *customers    = NULL;
    int       customer_count = 0;
    Rental   *rentals      = NULL;

    int choice;

    /* -------- load on start -------- */
    fleet = load_vehicles(VEHICLES_FILE, &vehicle_count);
    if (fleet == NULL) {
        printf("No saved vehicles found - starting with an empty fleet.\n");
        fleet = calloc((size_t)START_CAPACITY, sizeof(Vehicle));
        if (fleet == NULL) {
            printf("Error: could not allocate memory.\n");
            return 1;
        }
        vehicle_count = 0;
    }

    customers = load_customers(CUSTOMERS_FILE, &customer_count);
    if (customers == NULL) {
        printf("No saved customers found - starting with an empty list.\n");
        customers = calloc((size_t)START_CAPACITY, sizeof(Customer));
        if (customers == NULL) {
            free(fleet);
            printf("Error: could not allocate memory.\n");
            return 1;
        }
        customer_count = 0;
    }

    rentals = load_rentals(RENTALS_FILE);
    if (rentals == NULL)
        printf("No saved rentals found - starting with an empty list.\n");

    /* -------- main loop -------- */
    do {
        choice = show_main_menu(fleet, vehicle_count);

        switch (choice) {
            case 1:
                vehicle_management(&fleet, &vehicle_count);
                break;

            case 2:
                customer_management(&customers, &customer_count);
                break;

            case 3:
                rental_management(fleet, vehicle_count,
                                  customers, customer_count,
                                  &rentals);
                break;

            case 4:
                if (save_all(fleet, vehicle_count,
                             customers, customer_count,
                             rentals) == OK)
                    printf("All data saved.\n");
                else
                    printf("Error: could not save data.\n");
                break;

            case 5: {
                Vehicle  *nv;
                Customer *nc;
                Rental   *nr;
                int       nvc = 0, ncc = 0;

                nv = load_vehicles(VEHICLES_FILE, &nvc);
                if (nv == NULL) {
                    printf("Could not load vehicles - keeping current fleet.\n");
                } else {
                    free(fleet); fleet = nv; vehicle_count = nvc;
                }

                nc = load_customers(CUSTOMERS_FILE, &ncc);
                if (nc == NULL) {
                    printf("Could not load customers - keeping current list.\n");
                } else {
                    free(customers); customers = nc; customer_count = ncc;
                }

                nr = load_rentals(RENTALS_FILE);
                if (nr == NULL) {
                    printf("Could not load rentals - keeping current list.\n");
                } else {
                    free_rentals(rentals); rentals = nr;
                }

                printf("Data loaded.\n");
                break;
            }

            case 0:
                if (read_yes_no("Save changes before exit? (y/n): ")) {
                    if (save_all(fleet, vehicle_count,
                                 customers, customer_count,
                                 rentals) == OK)
                        printf("All data saved.\n");
                    else
                        printf("Error: could not save data.\n");
                }
                break;

            default:
                printf("Invalid choice.\n");
                break;
        }
    } while (choice != 0);

    free_rentals(rentals);
    free(customers);
    free(fleet);

    printf("Goodbye.\n");
    return 0;
}
