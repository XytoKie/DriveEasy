#include "rental_agency.h"
#include "vehicles.h"
#include "menus.h"
#include "input.h"
#include "errors.h"

int main(void)
{
    /* --------------------------------------------
     * Team members:
     * 1. Efe Dagli, Student ID: 100011973
     *    Responsible for: Vehicle management (V1-V7)
     * 2. <Name Surname>, Student ID: <id>
     *    Responsible for: Customer management (C1-C3),
     *    saving and loading
     * 3. <Name Surname>, Student ID: <id>
     *    Responsible for: Renting, returning and payment
     * --------------------------------------------
     */

    Vehicle  *fleet = NULL;
    int       vehicle_count = 0;

    /* The other two parts will use these once their .c files exist: */
    Customer *customers = NULL;
    int       customer_count = 0;
    Rental   *rentals = NULL;

    int choice;

    /* On start: try to load the three data files.
     * (load_vehicles() etc. are written by the files/rentals members;
     *  until then the program simply starts with an empty fleet.) */
    fleet = calloc((size_t)START_CAPACITY, sizeof(Vehicle));
    if (fleet == NULL) {
        printf("Error: could not allocate memory.\n");
        return 1;
    }

    do {
        choice = show_main_menu(fleet, vehicle_count);

        switch (choice) {
            case 1:
                vehicle_management(&fleet, &vehicle_count);
                break;

            case 2:
                printf("Customer management is not implemented yet.\n");
                break;

            case 3:
                printf("Rentals & returns are not implemented yet.\n");
                break;

            case 4:
                printf("Saving is not implemented yet.\n");
                break;

            case 5:
                printf("Loading is not implemented yet.\n");
                break;

            case 0:
                if (read_yes_no("Save changes before exit? (y/n): "))
                    printf("Saving is not implemented yet.\n");
                break;

            default:
                printf("Invalid choice.\n");
                break;
        }
    } while (choice != 0);

    /* No global variables: all memory is freed here in main. */
    free(customers);
    free(fleet);
    /* Once rentals.c exists, also call: free_rentals(rentals);
     * (the list is still empty / NULL at the moment) */
    (void)customer_count;
    (void)rentals;

    printf("Goodbye.\n");
    return 0;
}
