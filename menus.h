#ifndef MENUS_H
#define MENUS_H

#include "rental_agency.h"

/* Prints the main menu with the live status line and returns the
 * validated choice (0..5). */
int show_main_menu(const Vehicle *fleet, int count);

/* Print their sub-menu and return the validated choice. */
int show_vehicle_menu(void);
int show_customer_menu(void);
int show_rental_menu(void);

#endif /* MENUS_H */