#ifndef BOOKS_H
#define BOOKS_H

#define INFO_SIZE 500

void display_menu();

int add_book();
int view_book();
int search_book();
int update_book();
int delete_book();
int issue_book();
int return_book();

int calculate_max_width(FILE *file, int max_width[9]);

typedef struct Book
{
    int book_id;
    char title[INFO_SIZE];
    char author[INFO_SIZE];
    char isbn[INFO_SIZE];
    char publisher[INFO_SIZE];
    char category[INFO_SIZE];
    int total_copies;
    int available_copies;
} Book;

#endif