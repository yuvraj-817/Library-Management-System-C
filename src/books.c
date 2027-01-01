#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include "books.h"
#include "validate.h"
#include "students.h"

#define BUFFER_SIZE 4096
#define INFO_SIZE 500

int max(int x, int y);

void display_menu()
{

    printf("Select one of the following options : \n\n");

    printf("1. Add a Book\n");
    printf("2. View Books\n");
    printf("3. Search a Book\n");
    printf("4. Update an existing Record of a Book\n");
    printf("5. Delete a Book Record\n");
    printf("6. Issue a Book\n");
    printf("7. Return a Book\n");
    printf("8. Exit\n\n");

    printf("===========================================================\n");
    printf("Enter your choice : ");
}

int add_book()
{

    FILE *file = NULL;

    Book book;

    bool found;

    printf("\nEnter the following details : \n\n");

    do
    {

        found = false;

        int temp_book_id;

        file = fopen("data/books_info.txt", "r");

        if (file == NULL)
        {
            printf("ERROR : Unable to open the file!!!\n\n");

            return 1;
        }

        do
        {

            char buffer_book_id[INFO_SIZE];

            printf("Enter the Id of the Book : ");

            fgets(buffer_book_id, INFO_SIZE, stdin);

            printf("\n");

            is_an_integer = validate_integer(buffer_book_id, &book.book_id);

            if (!is_an_integer)
            {
                printf("ERROR : Invalid Input!!!\n\n");

                printf("Please Enter a valid Book Id.\n\n");
            }

            if (book.book_id < 1 && is_an_integer)
            {
                printf("ERROR : Book Id can't be Negative!!!\n\n");

                is_an_integer = false;
            }

        } while (!is_an_integer);

        while (fscanf(file, "%d|%499[^|]|%499[^|]|%499[^|]|%499[^|]|%499[^|]|%d|%d",
                      &temp_book_id,
                      book.title,
                      book.author,
                      book.isbn,
                      book.publisher,
                      book.category,
                      &book.total_copies,
                      &book.available_copies) == 8)
        {
            if (temp_book_id == book.book_id)
            {
                found = true;

                break;
            }
        }

        if (found)
        {
            printf("ERROR : Book ID already present in the records.\n\n");

            printf("Please enter a unique Book Id\n\n");
        }

        if (!close_file(file))
        {
            return 1;
        }

    } while (found);

    do
    {

        char buffer_book_title[INFO_SIZE];

        printf("Enter the Title of the Book : ");

        fgets(buffer_book_title, INFO_SIZE, stdin);

        printf("\n");

        is_an_string = validate_string(buffer_book_title, book.title);

        if (!is_an_string)
        {
            printf("ERROR : Invalid Input!!!\n\n");

            printf("Please enter a valid input.\n\n");
        }

    } while (!is_an_string);

    do
    {

        char buffer_book_author[INFO_SIZE];

        printf("Enter the Author of the Book : ");

        fgets(buffer_book_author, INFO_SIZE, stdin);

        printf("\n");

        is_an_string = validate_string(buffer_book_author, book.author);

        if (!is_an_string)
        {
            printf("ERROR : Invalid Input!!!\n\n");

            printf("Please enter a valid input.\n\n");
        }

    } while (!is_an_string);

    do
    {

        char buffer_book_isbn[INFO_SIZE];

        printf("Enter the ISBN number of the Book : ");

        fgets(buffer_book_isbn, INFO_SIZE, stdin);

        printf("\n");

        is_an_string = validate_string(buffer_book_isbn, book.isbn);

        if (!is_an_string)
        {
            printf("ERROR : Invalid Input!!!\n\n");

            printf("Please enter a valid input.\n\n");
        }

    } while (!is_an_string);

    do
    {

        char buffer_book_publisher[INFO_SIZE];

        printf("Enter the Publisher of the Book : ");

        fgets(buffer_book_publisher, INFO_SIZE, stdin);

        printf("\n");

        is_an_string = validate_string(buffer_book_publisher, book.publisher);

        if (!is_an_string)
        {
            printf("ERROR : Invalid Input!!!\n\n");

            printf("Please enter a valid input.\n\n");
        }

    } while (!is_an_string);

    do
    {

        char buffer_book_category[INFO_SIZE];

        printf("Enter the Category of the Book : ");

        fgets(buffer_book_category, INFO_SIZE, stdin);

        printf("\n");

        is_an_string = validate_string(buffer_book_category, book.category);

        if (!is_an_string)
        {
            printf("ERROR : Invalid Input!!!\n\n");

            printf("Please enter a valid input.\n\n");
        }

    } while (!is_an_string);

    do
    {
        char buffer_total_copies[INFO_SIZE];

        printf("Enter the total copies of the Book : ");

        fgets(buffer_total_copies, INFO_SIZE, stdin);

        printf("\n");

        is_an_integer = validate_integer(buffer_total_copies, &book.total_copies);

        if (!is_an_integer)
        {
            printf("ERROR : Invalid Input!!!\n\n");

            printf("Please Enter a valid amount of total copies.\n\n");
        }

        if (book.total_copies < 1 && is_an_integer)
        {
            printf("ERROR : Total Copies can't be Negative!!!\n\n");

            is_an_integer = false;
        }

    } while (!is_an_integer);

    file = fopen("data/books_info.txt", "a");

    if (file == NULL)
    {
        printf("ERROR : Unable to open the file!!!\n\n");

        return 1;
    }

    if (fprintf(file, "%d|%s|%s|%s|%s|%s|%d|%d\n",
                book.book_id,
                book.title,
                book.author,
                book.isbn,
                book.publisher,
                book.category,
                book.total_copies,
                book.total_copies) < 0)
    {
        printf("ERROR : File writing unsuccessful!!!\n\n");

        if (!close_file(file))
        {
            return 1;
        }

        return 1;
    }

    printf("Book Details added successfully.\n\n");

    if (!close_file(file))
    {
        return 1;
    }

    return 0;
}

int view_book()
{

    FILE *file = NULL;

    FILE *issue_file = NULL;

    struct Book book;

    int digit_count;

    file = fopen("data/books_info.txt", "r");

    if (file == NULL)
    {
        printf("ERROR : Unable to open the file");

        return 1;
    }

    issue_file = fopen("data/issue_info.txt", "r");

    if (issue_file == NULL)
    {
        printf("ERROR : Unable to open the file.\n\n");

        return 1;
    }

    int table_width[9];

    int total_rows = calculate_max_width(file, table_width);

    if (total_rows == 0)
    {
        printf("No Records Available.\n\n");

        if (!close_file(file))
        {
            return 1;
        }

        return 0;
    }

    rewind(file);

    char heading[9][100] = {
        "Book ID",
        "Title",
        "Author",
        "ISBN",
        "Publisher",
        "Category",
        "Total Copies",
        "Available Copies",
        "Issued Copies"};

    int max_width[9];

    for (int i = 0; i < 9; i++)
    {
        max_width[i] = max(table_width[i], strlen(heading[i])) + 2;
    }

    printf("+");

    for (int i = 0; i < 9; i++)
    {

        for (int j = 0; j < max_width[i]; j++)
        {
            printf("-");
        }

        printf("+");
    }

    printf("\n");

    printf("|");

    for (int i = 0; i < 9; i++)
    {
        int left_padding = (max_width[i] - strlen(heading[i])) / 2;

        int right_padding = max_width[i] - strlen(heading[i]) - left_padding;

        printf("%*s%s%*s|", left_padding, "", heading[i], right_padding, "");
    }

    printf("\n");

    printf("+");

    for (int i = 0; i < 9; i++)
    {

        for (int j = 0; j < max_width[i]; j++)
        {
            printf("-");
        }

        printf("+");
    }

    printf("\n");

    int row_count = 0;

    while (row_count < total_rows)
    {
        if (fscanf(file, "%d|%499[^|]|%499[^|]|%499[^|]|%499[^|]|%499[^|]|%d|%d",
                   &book.book_id,
                   book.title,
                   book.author,
                   book.isbn,
                   book.publisher,
                   book.category,
                   &book.total_copies,
                   &book.available_copies) != 8)
        {
            break;
        }

        printf("|");

        digit_count = 0;

        int temp_book_id = book.book_id;

        while (temp_book_id > 0)
        {
            digit_count++;

            temp_book_id = temp_book_id / 10;
        }

        int left_padding = (max_width[0] - digit_count) / 2;

        int right_padding = max_width[0] - digit_count - left_padding;

        printf("%*s%d%*s|", left_padding, "", book.book_id, right_padding, "");

        printf(" %-*s|", max_width[1] - 1, book.title);

        printf(" %-*s|", max_width[2] - 1, book.author);

        left_padding = (max_width[3] - strlen(book.isbn)) / 2;

        right_padding = max_width[3] - strlen(book.isbn) - left_padding;

        printf("%*s%s%*s|", left_padding, "", book.isbn, right_padding, "");

        printf(" %-*s|", max_width[4] - 1, book.publisher);

        printf(" %-*s|", max_width[5] - 1, book.category);

        digit_count = 0;

        int temp_total_copies = book.total_copies;

        while (temp_total_copies > 0)
        {
            digit_count++;

            temp_total_copies = temp_total_copies / 10;
        }

        if (book.total_copies == 0)
        {
            digit_count = 1;
        }

        left_padding = (max_width[6] - digit_count) / 2;

        right_padding = max_width[6] - digit_count - left_padding;

        printf("%*s%d%*s|", left_padding, "", book.total_copies, right_padding, "");

        digit_count = 0;

        int temp_available_copies = book.available_copies;

        while (temp_available_copies > 0)
        {
            digit_count++;

            temp_available_copies = temp_available_copies / 10;
        }

        if (book.available_copies == 0)
        {
            digit_count = 1;
        }

        left_padding = (max_width[7] - digit_count) / 2;

        right_padding = max_width[7] - digit_count - left_padding;

        printf("%*s%d%*s|", left_padding, "", book.available_copies, right_padding, "");

        left_padding = (max_width[8] - digit_count) / 2;

        right_padding = max_width[8] - digit_count - left_padding;

        printf("%*s%d%*s|", left_padding, "", (book.total_copies - book.available_copies), right_padding, "");

        printf("\n");

        row_count++;
    }

    printf("+");

    for (int i = 0; i < 9; i++)
    {

        for (int j = 0; j < max_width[i]; j++)
        {
            printf("-");
        }

        printf("+");
    }

    printf("\n\n");

    if (!close_file(file))
    {
        return 1;
    }

    return 0;
}

int search_book()
{

    FILE *file = NULL;

    int temp_book_id;

    struct Book book;

    file = fopen("data/books_info.txt", "r");

    if (file == NULL)
    {
        printf("ERROR : Unable to open the file!!!\n\n");

        return 1;
    }

    do
    {

        char buffer_book_id[INFO_SIZE];

        printf("Enter the Id of the Book : ");

        fgets(buffer_book_id, INFO_SIZE, stdin);

        is_an_integer = validate_integer(buffer_book_id, &temp_book_id);

        if (!is_an_integer)
        {
            printf("ERROR : Invalid Input!!!\n\n");

            printf("Please Enter a valid Book Id.\n\n");
        }

        if (temp_book_id < 1 && is_an_integer)
        {
            printf("ERROR : Book Id can't be Negative!!!\n\n");

            is_an_integer = false;
        }

    } while (!is_an_integer);

    bool found = false;

    while (fscanf(file, "%d|%499[^|]|%499[^|]|%499[^|]|%499[^|]|%499[^|]|%d|%d",
                  &book.book_id,
                  book.title,
                  book.author,
                  book.isbn,
                  book.publisher,
                  book.category,
                  &book.total_copies,
                  &book.available_copies) == 8)
    {
        if (temp_book_id == book.book_id)
        {
            printf("Book Found.\n\n");

            printf("Book Details : \n\n");

            found = true;

            break;
        }
    }

    if (!found)
    {
        printf("\nNo records available of this book.\n\n");

        if (!close_file(file))
        {
            return 1;
        }

        return 0;
    }

    printf("Book ID : %d\n", book.book_id);
    printf("Title : %s\n", book.title);
    printf("Author : %s\n", book.author);
    printf("ISBN : %s\n", book.isbn);
    printf("Publisher : %s\n", book.publisher);
    printf("Category : %s\n", book.category);
    printf("Total Copies of the Book : %d\n", book.total_copies);
    printf("Available Copies of the Book : %d\n\n", book.available_copies);

    if (!close_file(file))
    {
        return 1;
    }

    return 0;
}

int update_book()
{

    FILE *file1 = NULL;
    FILE *file2 = NULL;

    struct Book book;

    int temp_book_id;

    int found = 0;

    int choice;

    file1 = fopen("data/books_info.txt", "r");

    if (file1 == NULL)
    {
        printf("ERROR :  Unable to open the file.\n\n");

        return 1;
    }

    file2 = fopen("data/temporary_info.txt", "w");

    if (file2 == NULL)
    {
        printf("ERROR : Unable to open the file.\n\n");

        if (!close_file(file1))
        {
            return 1;
        }

        return 1;
    }

    do
    {
        printf("Enter the Id of the Book : ");

        fgets(buffer_string, BUFFER_SIZE, stdin);

        is_an_integer = validate_integer(buffer_string, &temp_book_id);

        if (!is_an_integer)
        {
            printf("ERROR : Invalid Input!!!\n\n");

            printf("Please enter a valid input.\n\n");

            continue;
        }

        if (is_an_integer && temp_book_id < 1)
        {
            printf("Book Id can't be negative or zero.\n\n");

            printf("Please enter a valid input.\n\n");

            is_an_integer = false;
        }

    } while (!is_an_integer);

    printf("\n");

    while (fscanf(file1, "%d|%499[^|]|%499[^|]|%499[^|]|%499[^|]|%499[^|]|%d|%d",
                  &book.book_id,
                  book.title,
                  book.author,
                  book.isbn,
                  book.publisher,
                  book.category,
                  &book.total_copies,
                  &book.available_copies) == 8)
    {
        if (book.book_id == temp_book_id)
        {
            found = 1;

            break;
        }

        if (fprintf(file2, "%d|%s|%s|%s|%s|%s|%d|%d\n",
                    book.book_id,
                    book.title,
                    book.author,
                    book.isbn,
                    book.publisher,
                    book.category,
                    book.total_copies,
                    book.available_copies) < 0)
        {
            printf("ERROR : File writing unsuccessful!!!\n\n");

            if (!close_file(file1))
            {
                return 1;
            }

            if (!close_file(file2))
            {
                return 1;
            }

            remove("data/temporary_info.txt");

            return 1;
        }
    }

    if (found == 0)
    {
        printf("Book Id not found.\n\n");

        remove("data/temporary_info.txt");

        if (!close_file(file1))
        {
            return 1;
        }

        if (!close_file(file2))
        {
            return 1;
        }

        return 0;
    }

    do
    {
        printf("What do you want to change : \n\n");
        printf("1. Title\n");
        printf("2. Author\n");
        printf("3. ISBN\n");
        printf("4. Publisher\n");
        printf("5. Category\n");
        printf("6. Total Copies\n");
        printf("7. Available Copies\n");
        printf("8. Nothing\n\n");
        printf("Enter Your Choice : ");

        fgets(buffer_string, BUFFER_SIZE, stdin);

        is_an_integer = validate_integer(buffer_string, &choice);

        if (!is_an_integer)
        {
            printf("ERROR : Invalid Input!!!\n\n");

            printf("Please enter a valid input.\n\n");

            continue;
        }

        if (is_an_integer && (choice < 1 || choice > 8))
        {
            printf("ERROR : Input is Out of Bounded Range.\n\n");

            printf("Please enter a valid input.\n\n");

            is_an_integer = false;
        }

    } while (!is_an_integer);

    printf("\n");

    if (choice == 8)
    {
        printf("Exiting...\n\n");

        if (!close_file(file1))
        {
            return 1;
        }

        if (!close_file(file2))
        {
            return 1;
        }

        return 0;
    }

    switch (choice)
    {
    case 1:

        do
        {

            char temp_book_title[INFO_SIZE];

            printf("Enter the Modified Title of the Book : ");

            fgets(temp_book_title, INFO_SIZE, stdin);

            is_an_string = validate_string(temp_book_title, book.title);

            if (!is_an_string)
            {
                printf("ERROR : Invalid Input!!!\n\n");

                printf("Please enter a valid input.\n\n");
            }

        } while (!is_an_string);

        break;

    case 2:

        do
        {

            char temp_book_author[INFO_SIZE];

            printf("Enter the modified Author's name of the Book : ");

            fgets(temp_book_author, INFO_SIZE, stdin);

            is_an_string = validate_string(temp_book_author, book.author);

            if (!is_an_string)
            {
                printf("ERROR : Invalid Input!!!\n\n");

                printf("Please enter a valid input.\n\n");
            }

        } while (!is_an_string);

        break;

    case 3:

        do
        {

            char temp_book_isbn[INFO_SIZE];

            printf("Enter the Modified ISBN Number of the Book : ");

            fgets(temp_book_isbn, INFO_SIZE, stdin);

            is_an_string = validate_string(temp_book_isbn, book.isbn);

            if (!is_an_string)
            {
                printf("ERROR : Invalid Input!!!\n\n");

                printf("Please enter a valid input.\n\n");
            }

        } while (!is_an_string);

        break;

    case 4:

        do
        {

            char temp_book_publisher[INFO_SIZE];

            printf("Enter the Modified Publisher of the Book : ");

            fgets(temp_book_publisher, INFO_SIZE, stdin);

            is_an_string = validate_string(temp_book_publisher, book.publisher);

            if (!is_an_string)
            {
                printf("ERROR : Invalid Input!!!\n\n");

                printf("Please enter a valid input.\n\n");
            }

        } while (!is_an_string);

        break;

    case 5:

        do
        {

            char temp_book_category[INFO_SIZE];

            printf("Enter the Modofied Category of the Book : ");

            fgets(temp_book_category, INFO_SIZE, stdin);

            is_an_string = validate_string(temp_book_category, book.category);

            if (!is_an_string)
            {
                printf("ERROR : Invalid Input!!!\n\n");

                printf("Please enter a valid input.\n\n");
            }

        } while (!is_an_string);

        break;

    case 6:

        do
        {
            printf("Enter the Modified Amount of total copies of the Book : ");

            fgets(buffer_string, BUFFER_SIZE, stdin);

            is_an_integer = validate_integer(buffer_string, &book.total_copies);

            if (!is_an_integer)
            {
                printf("ERROR : Invalid Input!!!\n\n");

                printf("Please enter a valid input.\n\n");

                continue;
            }

            if (is_an_integer && book.total_copies < 1)
            {
                printf("Total copies can't be negative or zero.\n\n");

                printf("Please enter a valid input.\n\n");

                is_an_integer = false;
            }

        } while (!is_an_integer);

        break;

    case 7:

        do
        {
            printf("Enter the Modified Amount of Available copies of the Book : ");

            fgets(buffer_string, BUFFER_SIZE, stdin);

            is_an_integer = validate_integer(buffer_string, &book.available_copies);

            if (!is_an_integer)
            {
                printf("ERROR : Invalid Input!!!\n\n");

                printf("Please enter a valid input.\n\n");

                continue;
            }

            if (is_an_integer && (book.available_copies < 0 || book.available_copies > book.total_copies))
            {
                printf("Available copies can't be negative.\n\n");

                printf("Please enter a valid input.\n\n");

                is_an_integer = false;
            }

        } while (!is_an_integer);

        break;

    default:
        break;
    }

    if (fprintf(file2, "%d|%s|%s|%s|%s|%s|%d|%d\n",
                book.book_id,
                book.title,
                book.author,
                book.isbn,
                book.publisher,
                book.category,
                book.total_copies,
                book.available_copies) < 0)
    {
        printf("ERROR : File writing unsuccessful!!!\n\n");

        if (!close_file(file1))
        {
            return 1;
        }

        if (!close_file(file2))
        {
            return 1;
        }

        remove("data/temporary_info.txt");

        return 1;
    }

    while (fscanf(file1, "%d|%499[^|]|%499[^|]|%499[^|]|%499[^|]|%499[^|]|%d|%d",
                  &book.book_id,
                  book.title,
                  book.author,
                  book.isbn,
                  book.publisher,
                  book.category,
                  &book.total_copies,
                  &book.available_copies) == 8)
    {
        if (fprintf(file2, "%d|%s|%s|%s|%s|%s|%d|%d\n",
                    book.book_id,
                    book.title,
                    book.author,
                    book.isbn,
                    book.publisher,
                    book.category,
                    book.total_copies,
                    book.available_copies) < 0)
        {
            printf("ERROR : File writing unsuccessful!!!\n\n");

            if (!close_file(file1))
            {
                return 1;
            }

            if (!close_file(file2))
            {
                return 1;
            }

            remove("data/temporary_info.txt");

            return 1;
        }
    }

    if (!close_file(file1))
    {
        return 1;
    }

    if (!close_file(file2))
    {
        return 1;
    }

    if (remove("data/books_info.txt") != 0)
    {
        printf("ERROR : Unable to update the record.\n\n");

        return 1;
    }

    if (rename("data/temporary_info.txt", "data/books_info.txt") != 0)
    {
        printf("ERROR : Unable to update the record.\n\n");

        return 1;
    }

    printf("Book record updated Successfully.\n\n");

    return 0;
}

int delete_book()
{

    FILE *file1 = NULL;

    FILE *file2 = NULL;

    struct Book book;

    int temp_book_id;

    int found = 0;

    file1 = fopen("data/books_info.txt", "r");

    if (file1 == NULL)
    {
        printf("ERROR : Unable to open the file.\n\n");

        return 1;
    }

    file2 = fopen("data/temporary_info.txt", "w");

    if (file2 == NULL)
    {
        printf("ERROR : Unable to open the file.\n\n");

        if (!close_file(file1))
        {
            return 1;
        }

        return 1;
    }

    do
    {
        printf("Enter the Id of the Book : ");

        fgets(buffer_string, BUFFER_SIZE, stdin);

        is_an_integer = validate_integer(buffer_string, &temp_book_id);

        if (!is_an_integer)
        {
            printf("ERROR : Invalid Input!!!\n\n");

            printf("Please enter a valid input.\n\n");

            continue;
        }

        if (is_an_integer && temp_book_id < 1)
        {
            printf("Book Id can't be negative.\n\n");

            printf("Please enter a valid input.\n\n");

            is_an_integer = false;
        }

    } while (!is_an_integer);

    while (fscanf(file1, "%d|%499[^|]|%499[^|]|%499[^|]|%499[^|]|%499[^|]|%d|%d",
                  &book.book_id,
                  book.title,
                  book.author,
                  book.isbn,
                  book.publisher,
                  book.category,
                  &book.total_copies,
                  &book.available_copies) == 8)
    {
        if (book.book_id == temp_book_id)
        {
            found = 1;

            continue;
        }

        if (fprintf(file2, "%d|%s|%s|%s|%s|%s|%d|%d\n",
                    book.book_id,
                    book.title,
                    book.author,
                    book.isbn,
                    book.publisher,
                    book.category,
                    book.total_copies,
                    book.available_copies) < 0)
        {
            printf("ERROR : File writing unsuccessful!!!\n\n");

            if (!close_file(file1))
            {
                return 1;
            }

            if (!close_file(file2))
            {
                return 1;
            }

            remove("data/temporary_info.txt");

            return 1;
        }
    }

    if (found == 0)
    {
        printf("Book Id not found.\n\n");

        remove("data/temporary_info.txt");

        if (!close_file(file1))
        {
            return 1;
        }

        if (!close_file(file2))
        {
            return 1;
        }

        return 0;
    }

    if (!close_file(file1))
    {
        return 1;
    }

    if (!close_file(file2))
    {
        return 1;
    }

    if (remove("data/books_info.txt") != 0)
    {
        printf("ERROR : Unable to delete the record.\n\n");

        return 1;
    }

    if (rename("data/temporary_info.txt", "data/books_info.txt") != 0)
    {
        printf("ERROR : Unable to delete the record.\n\n");

        return 1;
    }

    printf("Book record deleted Successfully.\n\n");

    return 0;
}

int issue_book()
{
    FILE *issue_file = NULL;

    FILE *info_file = NULL;

    FILE *temporary_issue = NULL;

    FILE *temporary_info = NULL;

    struct Book book;

    struct Student student;

    int temporary_book_id;

    int found = 0;

    issue_file = fopen("data/issue_info.txt", "r");

    if (issue_file == NULL)
    {
        printf("ERROR : Unable to open the file.\n\n");

        return 1;
    }

    info_file = fopen("data/books_info.txt", "r");

    if (info_file == NULL)
    {
        printf("ERROR : Unable to open the file.\n\n");

        if (!close_file(issue_file))
        {
            return 1;
        }

        return 1;
    }

    temporary_issue = fopen("data/temporary_issue.txt", "w");

    if (temporary_issue == NULL)
    {
        printf("ERROR : Unable to open the file.\n\n");

        if (!close_file(issue_file))
        {
            return 1;
        }

        if (!close_file(info_file))
        {
            return 1;
        }

        return 1;
    }

    temporary_info = fopen("data/temporary_info.txt", "w");

    if (temporary_info == NULL)
    {
        printf("ERROR : Unable to open the file.\n\n");

        if (!close_file(issue_file))
        {
            return 1;
        }

        if (!close_file(info_file))
        {
            return 1;
        }

        if (!close_file(temporary_issue))
        {
            return 1;
        }

        remove("data/temporary_issue.txt");

        return 1;
    }

    do
    {
        printf("Enter the Id of the Book : ");

        fgets(buffer_string, BUFFER_SIZE, stdin);

        is_an_integer = validate_integer(buffer_string, &temporary_book_id);

        if (!is_an_integer)
        {
            printf("\nERROR : Invalid Input!!!\n\n");

            printf("Please enter a valid input.\n\n");

            continue;
        }

        if (is_an_integer && temporary_book_id < 1)
        {
            printf("\nBook Id can't be negative.\n\n");

            printf("Please enter a valid input.\n\n");

            is_an_integer = false;
        }

    } while (!is_an_integer);

    printf("\n");

    while (fscanf(info_file, "%d|%499[^|]|%499[^|]|%499[^|]|%499[^|]|%499[^|]|%d|%d",
                  &book.book_id,
                  book.title,
                  book.author,
                  book.isbn,
                  book.publisher,
                  book.category,
                  &book.total_copies,
                  &book.available_copies) == 8)
    {
        if (temporary_book_id == book.book_id)
        {
            found = 1;

            if (book.available_copies == 0)
            {
                printf("Book isn't available to issue.\n\n");

                if (!close_file(info_file))
                {
                    return 1;
                }

                if (!close_file(issue_file))
                {
                    return 1;
                }

                if (!close_file(temporary_info))
                {
                    return 1;
                }

                if (!close_file(temporary_issue))
                {
                    return 1;
                }

                remove("data/temporary_info.txt");

                remove("data/temporary_issue.txt");

                return 0;
            }
            break;
        }

        if (fprintf(temporary_info, "%d|%s|%s|%s|%s|%s|%d|%d\n",
                    book.book_id,
                    book.title,
                    book.author,
                    book.isbn,
                    book.publisher,
                    book.category,
                    book.total_copies,
                    book.available_copies) < 0)
        {
            printf("ERROR : File writing unsuccessful!!!\n\n");

            if (!close_file(info_file))
            {
                return 1;
            }

            if (!close_file(issue_file))
            {
                return 1;
            }

            if (!close_file(temporary_info))
            {
                return 1;
            }

            if (!close_file(temporary_issue))
            {
                return 1;
            }

            remove("data/temporary_info.txt");

            remove("data/temporary_issue.txt");

            return 1;
        }
    }

    while (fscanf(issue_file, "%d|%49[^|]|%d|%d|%c",
                  &book.book_id,
                  student.name,
                  &student.roll_no,
                  &student.class,
                  &student.section) == 5)
    {

        if (fprintf(temporary_issue, "%d|%s|%d|%d|%c\n",
                    book.book_id,
                    student.name,
                    student.roll_no,
                    student.class,
                    student.section) < 0)
        {
            printf("ERROR : File writing unsuccessful!!!\n\n");

            if (!close_file(info_file))
            {
                return 1;
            }

            if (!close_file(issue_file))
            {
                return 1;
            }

            if (!close_file(temporary_info))
            {
                return 1;
            }

            if (!close_file(temporary_issue))
            {
                return 1;
            }

            remove("data/temporary_info.txt");

            remove("data/temporary_issue.txt");

            return 1;
        }
    }

    if (found == 0)
    {
        printf("Unable to find the Book Id.\n\n");

        if (!close_file(info_file))
        {
            return 1;
        }

        if (!close_file(issue_file))
        {
            return 1;
        }

        if (!close_file(temporary_info))
        {
            return 1;
        }

        if (!close_file(temporary_issue))
        {
            return 1;
        }

        remove("data/temporary_info.txt");

        remove("data/temporary_issue.txt");

        return 0;
    }

    book.book_id = temporary_book_id;

    if (fprintf(temporary_info, "%d|%s|%s|%s|%s|%s|%d|%d\n",
                book.book_id,
                book.title,
                book.author,
                book.isbn,
                book.publisher,
                book.category,
                book.total_copies,
                --book.available_copies) < 0)
    {
        printf("ERROR : File writing unsuccessful!!!\n\n");

        if (!close_file(info_file))
        {
            return 1;
        }

        if (!close_file(issue_file))
        {
            return 1;
        }

        if (!close_file(temporary_info))
        {
            return 1;
        }

        if (!close_file(temporary_issue))
        {
            return 1;
        }

        remove("data/temporary_info.txt");

        remove("data/temporary_issue.txt");

        return 1;
    }

    while (fscanf(info_file, "%d|%499[^|]|%499[^|]|%499[^|]|%499[^|]|%499[^|]|%d|%d",
                  &book.book_id,
                  book.title,
                  book.author,
                  book.isbn,
                  book.publisher,
                  book.category,
                  &book.total_copies,
                  &book.available_copies) == 8)
    {

        if (fprintf(temporary_info, "%d|%s|%s|%s|%s|%s|%d|%d\n",
                    book.book_id,
                    book.title,
                    book.author,
                    book.isbn,
                    book.publisher,
                    book.category,
                    book.total_copies,
                    book.available_copies) < 0)
        {
            printf("ERROR : File writing unsuccessful!!!\n\n");

            if (!close_file(info_file))
            {
                return 1;
            }

            if (!close_file(issue_file))
            {
                return 1;
            }

            if (!close_file(temporary_info))
            {
                return 1;
            }

            if (!close_file(temporary_issue))
            {
                return 1;
            }

            remove("data/temporary_info.txt");

            remove("data/temporary_issue.txt");

            return 1;
        }
    }

    printf("Enter the following details : \n\n");

    do
    {
        printf("Enter the Roll Number of the Student : ");

        fgets(buffer_string, BUFFER_SIZE, stdin);

        is_an_integer = validate_integer(buffer_string, &student.roll_no);

        if (!is_an_integer)
        {
            printf("\nERROR : Invalid Input!!!\n\n");

            printf("Please enter a valid input.\n\n");

            continue;
        }

        if (is_an_integer && student.roll_no < 1)
        {
            printf("\nRoll Number can't be negative.\n\n");

            printf("Please enter a valid input.\n\n");

            is_an_integer = false;
        }

    } while (!is_an_integer);

    printf("\n");

    do
    {
        printf("Enter the name of the student : ");

        fgets(buffer_string, BUFFER_SIZE, stdin);

        if (strlen(buffer_string) > 50)
        {
            printf("ERROR : Maximum 50 characters are allowed.\n\n");

            return false;
        }

        is_a_name = validate_name(buffer_string, student.name);

        if (!is_an_string)
        {
            printf("ERROR : Invalid Input!!!\n\n");

            printf("Please enter a valid input.\n\n");
        }

    } while (!is_a_name);

    printf("\n");
    do
    {
        printf("Enter the Class of the Student : ");

        fgets(buffer_string, BUFFER_SIZE, stdin);

        is_an_integer = validate_integer(buffer_string, &student.class);

        if (!is_an_integer)
        {
            printf("\nERROR : Invalid Input!!!\n\n");

            printf("Please enter a valid input.\n\n");

            continue;
        }

        if (is_an_integer && student.class < 1)
        {
            printf("\nClass can't be negative.\n\n");

            printf("Please enter a valid input.\n\n");

            is_an_integer = false;
        }

    } while (!is_an_integer);

    printf("\n");

    do
    {
        printf("Enter the Section of the Student : ");

        fgets(buffer_string, BUFFER_SIZE, stdin);

        is_a_char = validate_char(buffer_string, &student.section);

        if (!is_a_char)
        {
            printf("\nERROR : Invalid Input!!!\n\n");

            printf("Please enter a valid input.\n\n");

            continue;
        }

        if (is_a_char && ((student.section < 'a' || student.section > 'z') && (student.section < 'A' || student.section > 'Z')))
        {
            printf("\nERROR : Invalid Character!!!\n\n");

            printf("Please enter a valid character.\n\n");

            is_a_char = false;
        }

    } while (!is_a_char);

    printf("\n");

    if (fprintf(temporary_issue, "%d|%s|%d|%d|%c\n",
                temporary_book_id,
                student.name,
                student.roll_no,
                student.class,
                toupper(student.section)) < 0)
    {
        printf("ERROR : File writing unsuccessful!!!\n\n");

        if (!close_file(info_file))
        {
            return 1;
        }

        if (!close_file(issue_file))
        {
            return 1;
        }

        if (!close_file(temporary_info))
        {
            return 1;
        }

        if (!close_file(temporary_issue))
        {
            return 1;
        }

        remove("data/temporary_info.txt");

        remove("data/temporary_issue.txt");

        return 1;
    }

    if (!close_file(info_file))
    {
        return 1;
    }

    if (!close_file(issue_file))
    {
        return 1;
    }

    if (!close_file(temporary_info))
    {
        return 1;
    }

    if (!close_file(temporary_issue))
    {
        return 1;
    }

    if (remove("data/books_info.txt") != 0)
    {
        printf("ERROR : Unable to Issue the Book.\n\n");

        return 1;
    }

    if (remove("data/issue_info.txt") != 0)
    {
        printf("ERROR : Unable to Issue the Book.\n\n");

        return 1;
    }

    if (rename("data/temporary_info.txt", "data/books_info.txt") != 0)
    {
        printf("ERROR : Unable to Issue the Book.\n\n");

        return 1;
    }

    if (rename("data/temporary_issue.txt", "data/issue_info.txt") != 0)
    {
        printf("ERROR : Unable to Issue the Book.\n\n");

        return 1;
    }

    printf("Book Issued Successfully.\n\n");

    return 0;
}

int return_book()
{
    FILE *issue_file = NULL;

    FILE *info_file = NULL;

    FILE *temporary_issue = NULL;

    FILE *temporary_info = NULL;

    struct Book book;

    struct Student student;

    int temporary_book_id;

    int temporary_roll_no;

    char temporary_name[50];

    int temporary_class;

    char temporary_section;

    int found = 0;

    issue_file = fopen("data/issue_info.txt", "r");

    if (issue_file == NULL)
    {
        printf("ERROR : Unable to open the file.\n\n");

        return 1;
    }

    info_file = fopen("data/books_info.txt", "r");

    if (info_file == NULL)
    {
        printf("ERROR : Unable to open the file.\n\n");

        if (!close_file(issue_file))
        {
            return 1;
        }

        return 1;
    }

    temporary_issue = fopen("data/temporary_issue.txt", "w");

    if (temporary_issue == NULL)
    {
        printf("ERROR : Unable to open the file.\n\n");

        if (!close_file(issue_file))
        {
            return 1;
        }

        if (!close_file(info_file))
        {
            return 1;
        }

        return 1;
    }

    temporary_info = fopen("data/temporary_info.txt", "w");

    if (temporary_info == NULL)
    {
        printf("ERROR : Unable to open the file.\n\n");

        if (!close_file(issue_file))
        {
            return 1;
        }

        if (!close_file(info_file))
        {
            return 1;
        }

        if (!close_file(temporary_issue))
        {
            return 1;
        }

        remove("data/temporary_issue.txt");

        return 1;
    }

    do
    {
        printf("Enter the Id of the Book : ");

        fgets(buffer_string, BUFFER_SIZE, stdin);

        is_an_integer = validate_integer(buffer_string, &temporary_book_id);

        if (!is_an_integer)
        {
            printf("\nERROR : Invalid Input!!!\n\n");

            printf("Please enter a valid input.\n\n");

            continue;
        }

        if (is_an_integer && temporary_book_id < 1)
        {
            printf("\nBook Id can't be negative.\n\n");

            printf("Please enter a valid input.\n\n");

            is_an_integer = false;
        }

    } while (!is_an_integer);

    printf("\n");

    do
    {
        printf("Enter the Roll Number of the Student : ");

        fgets(buffer_string, BUFFER_SIZE, stdin);

        is_an_integer = validate_integer(buffer_string, &temporary_roll_no);

        if (!is_an_integer)
        {
            printf("\nERROR : Invalid Input!!!\n\n");

            printf("Please enter a valid input.\n\n");

            continue;
        }

        if (is_an_integer && temporary_roll_no < 1)
        {
            printf("\nRoll Number can't be negative.\n\n");

            printf("Please enter a valid input.\n\n");

            is_an_integer = false;
        }

    } while (!is_an_integer);

    printf("\n");

    do
    {
        printf("Enter the name of the student : ");

        fgets(buffer_string, BUFFER_SIZE, stdin);

        if (strlen(buffer_string) > 50)
        {
            printf("ERROR : Maximum 50 characters are allowed.\n\n");

            return false;
        }

        is_a_name = validate_name(buffer_string, temporary_name);

        if (!is_an_string)
        {
            printf("ERROR : Invalid Input!!!\n\n");

            printf("Please enter a valid input.\n\n");
        }

    } while (!is_a_name);

    printf("\n");

    do
    {
        printf("Enter the Class of the Student : ");

        fgets(buffer_string, BUFFER_SIZE, stdin);

        is_an_integer = validate_integer(buffer_string, &temporary_class);

        if (!is_an_integer)
        {
            printf("\nERROR : Invalid Input!!!\n\n");

            printf("Please enter a valid input.\n\n");

            continue;
        }

        if (is_an_integer && temporary_class < 1)
        {
            printf("\nClass can't be negative.\n\n");

            printf("Please enter a valid input.\n\n");

            is_an_integer = false;
        }

    } while (!is_an_integer);

    printf("\n");

    do
    {
        printf("Enter the Section of the Student : ");

        fgets(buffer_string, BUFFER_SIZE, stdin);

        is_a_char = validate_char(buffer_string, &temporary_section);

        if (!is_a_char)
        {
            printf("\nERROR : Invalid Input!!!\n\n");

            printf("Please enter a valid input.\n\n");

            continue;
        }

        if (is_a_char && ((temporary_section < 'a' || temporary_section > 'z') && (temporary_section < 'A' || temporary_section > 'Z')))
        {
            printf("\nERROR : Invalid Character!!!\n\n");

            printf("Please enter a valid character.\n\n");

            is_a_char = false;
        }

    } while (!is_a_char);

    printf("\n");

    while (fscanf(issue_file, "%d|%49[^|]|%d|%d|%c",
                  &book.book_id,
                  student.name,
                  &student.roll_no,
                  &student.class,
                  &student.section) == 5)
    {
        if ((book.book_id == temporary_book_id) && (student.roll_no == temporary_roll_no) && (strcmp(temporary_name, student.name) == 0) && (student.class == temporary_class) && (student.section == toupper(temporary_section)))
        {
            found = 1;

            continue;
        }

        if (fprintf(temporary_issue, "%d|%s|%d|%d|%c\n",
                    book.book_id,
                    student.name,
                    student.roll_no,
                    student.class,
                    student.section) < 0)
        {

            printf("File Writing Unsuccessful!!!\n\n");

            if (!close_file(info_file))
            {
                return 1;
            }

            if (!close_file(issue_file))
            {
                return 1;
            }

            if (!close_file(temporary_info))
            {
                return 1;
            }

            if (!close_file(temporary_issue))
            {
                return 1;
            }

            remove("data/temporary_info.txt");

            remove("data/temporary_issue.txt");

            return 1;
        }
    }

    if (found == 0)
    {
        printf("No Record Found.\n\n");

        if (!close_file(info_file))
        {
            return 1;
        }

        if (!close_file(issue_file))
        {
            return 1;
        }

        if (!close_file(temporary_info))
        {
            return 1;
        }

        if (!close_file(temporary_issue))
        {
            return 1;
        }

        remove("data/temporary_info.txt");

        remove("data/temporary_issue.txt");

        return 0;
    }

    while (fscanf(info_file, "%d|%499[^|]|%499[^|]|%499[^|]|%499[^|]|%499[^|]|%d|%d",
                  &book.book_id,
                  book.title,
                  book.author,
                  book.isbn,
                  book.publisher,
                  book.category,
                  &book.total_copies,
                  &book.available_copies) == 8)
    {
        if (temporary_book_id == book.book_id)
        {
            book.available_copies++;
        }

        if (fprintf(temporary_info, "%d|%s|%s|%s|%s|%s|%d|%d\n",
                    book.book_id,
                    book.title,
                    book.author,
                    book.isbn,
                    book.publisher,
                    book.category,
                    book.total_copies,
                    book.available_copies) < 0)
        {
            printf("ERROR : File writing unsuccessful!!!\n\n");

            if (!close_file(info_file))
            {
                return 1;
            }

            if (!close_file(issue_file))
            {
                return 1;
            }

            if (!close_file(temporary_info))
            {
                return 1;
            }

            if (!close_file(temporary_issue))
            {
                return 1;
            }

            remove("data/temporary_info.txt");

            remove("data/temporary_issue.txt");

            return 1;
        }
    }

    if (!close_file(info_file))
    {
        return 1;
    }

    if (!close_file(issue_file))
    {
        return 1;
    }

    if (!close_file(temporary_info))
    {
        return 1;
    }

    if (!close_file(temporary_issue))
    {
        return 1;
    }

    if (remove("data/books_info.txt") != 0)
    {
        printf("ERROR : Unable to Return the Book.\n\n");

        return 1;
    }

    if (remove("data/issue_info.txt") != 0)
    {
        printf("ERROR : Unable to Return the Book.\n\n");

        return 1;
    }
    if (rename("data/temporary_info.txt", "data/books_info.txt") != 0)
    {
        printf("ERROR : Unable to Return the Book.\n\n");

        return 1;
    }

    if (rename("data/temporary_issue.txt", "data/issue_info.txt") != 0)
    {
        printf("ERROR : Unable to Return the Book.\n\n");

        return 1;
    }

    printf("Book Returned Successfully.\n\n");

    return 0;
}

int max(int x, int y)
{

    if (x > y)
    {
        return x;
    }
    else
    {
        return y;
    }
}

int calculate_max_width(FILE *file, int max_width[9])
{

    struct Book book;

    int width_array[INFO_SIZE][8];

    int i = 0;

    while (fscanf(file, "%d|%499[^|]|%499[^|]|%499[^|]|%499[^|]|%499[^|]|%d|%d",
                  &book.book_id,
                  book.title,
                  book.author,
                  book.isbn,
                  book.publisher,
                  book.category,
                  &book.total_copies,
                  &book.available_copies) == 8)
    {

        int digit_count = 0;

        int book_id = book.book_id;

        int issue_copies = (book.total_copies - book.available_copies);

        while (book_id > 0)
        {
            digit_count++;

            book_id = book_id / 10;
        }

        width_array[i][0] = digit_count;

        width_array[i][1] = strlen(book.title);
        width_array[i][2] = strlen(book.author);
        width_array[i][3] = strlen(book.isbn);
        width_array[i][4] = strlen(book.publisher);
        width_array[i][5] = strlen(book.category);

        int book_total_copies = book.total_copies;

        digit_count = 0;

        while (book_total_copies > 0)
        {
            digit_count++;

            book_total_copies = book_total_copies / 10;
        }

        if (book.total_copies == 0)
        {
            digit_count = 1;
        }

        width_array[i][6] = digit_count;

        int book_available_copies = book.available_copies;

        digit_count = 0;

        while (book_available_copies > 0)
        {
            digit_count++;

            book_available_copies = book_available_copies / 10;
        }

        if (book.available_copies == 0)
        {
            digit_count = 1;
        }

        width_array[i][7] = digit_count;

        int temp_issue_copies = issue_copies;

        digit_count = 0;

        while (temp_issue_copies > 0)
        {
            digit_count++;

            temp_issue_copies = temp_issue_copies / 10;
        }

        if (temp_issue_copies == 0)
        {
            digit_count = 1;
        }

        width_array[i][8] = digit_count;

        i++;
    }

    if (i == 0)
    {
        return 0;
    }

    for (int j = 0; j < 9; j++)
    {

        int largest_number = width_array[0][j];

        for (int k = 1; k < i; k++)
        {

            if (width_array[k][j] > largest_number)
            {
                largest_number = width_array[k][j];
            }
        }

        max_width[j] = largest_number;
    }

    return i;
}