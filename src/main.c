// Develop a menu-driven Library Management System in C using structures and file handling to manage books, track issued and returned books, and maintain library records permanently.

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#include "books.h"
#include "students.h"
#include "validate.h"

int calculate_max_width(FILE *file, int max_width[9]);

int main()
{

    int choice;

    int want_to_continue;

    char string[BUFFER_SIZE];

    printf("===========================================================\n");
    printf("                 LIBRARY MANAGEMENT SYSTEM\n");
    printf("===========================================================\n\n");

    do
    {

        do
        {

            display_menu();

            fgets(string, BUFFER_SIZE, stdin);

            printf("\n");

            is_an_integer = validate_integer(string, &choice);

            if (!is_an_integer)
            {
                printf("\nERROR : Incorrect Input!!!\n\nPlease enter a valid integer.\n\n");
            }

            if ((choice < 1 || choice > 8) && is_an_integer)
            {
                printf("\nERROR : Input is out of range!!!\n\n");

                is_an_integer = false;
            }

        } while (!is_an_integer);

        if (choice == 8)
        {
            printf("Exiting...\n\n");

            return 0;
        }

        switch (choice)
        {
        case 1:

            if (add_book() == 1)
            {
                return 1;
            }

            break;

        case 2:

            if (view_book() == 1)
            {
                return 1;
            }

            break;

        case 3:

            if (search_book() == 1)
            {
                return 1;
            }

            break;

        case 4:

            if (update_book())
            {
                return 1;
            }

            break;

        case 5:

            if (delete_book())
            {
                return 1;
            }

            break;

        case 6:
            if (issue_book())
            {
                return 1;
            }
            break;

        case 7:
            if (return_book())
            {
                return 1;
            }

            break;

        default:

            break;
        }

        char want_to_continue_buffer[BUFFER_SIZE];

        do
        {
            printf("Do you want to go back to the main menu (Yes - 1 / No - 0) : ");

            fgets(want_to_continue_buffer, BUFFER_SIZE, stdin);

            printf("\n");

            is_an_integer = validate_integer(want_to_continue_buffer, &want_to_continue);

            if (!is_an_integer)
            {
                printf("ERROR : Invalid Input!!!\n\n");
                printf("Please enter a vaild input.\n\n");
            }

            if ((want_to_continue != 1 && want_to_continue != 0) && is_an_integer)
            {
                printf("ERROR : Invalid Input!!!\n\n");
                printf("Please enter a valid input.\n\n");

                is_an_integer = false;
            }

        } while (!is_an_integer);

    } while (want_to_continue);

    printf("Exiting...\n\n");

    return 0;
}

bool close_file(FILE *file)
{

    if (fclose(file) != 0)
    {
        printf("ERROR : Unable to close the file!!!\n\n");

        return false;
    }

    return true;
}