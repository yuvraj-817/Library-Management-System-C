#ifndef VALIDATE_H
#define VALIDATE_H

#define BUFFER_SIZE 4096

bool validate_integer(char *string, int *integer);
bool validate_string(char *string, char *final_string);
bool validate_char(char *string, char *final_char);
bool validate_name(char *string, char *final_string);
bool close_file(FILE *file);

extern bool is_an_string;
extern bool is_a_char;
extern bool is_a_name;
extern bool is_an_integer;

extern char buffer_string[BUFFER_SIZE];

#endif