#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "validate.h"

bool is_an_string = true;
bool is_a_char = true;
bool is_a_name = true;
bool is_an_integer = true;

char buffer_string[BUFFER_SIZE];

bool validate_integer(char *string, int *integer)
{

    int i = 0;

    char integer_buffer[BUFFER_SIZE];

    int buffer_index = 0;

    while (isspace(string[i]))
    {
        i++;
    }

    int string_length = strlen(string);

    if (string_length == i)
    {
        return false;
    }

    if (string[i] == '-')
    {
        integer_buffer[buffer_index] = '-';

        buffer_index++;

        i++;

        if (!isdigit(string[i]))
        {
            return false;
        }
    }

    while (i < string_length && !isspace(string[i]))
    {
        if (!isdigit(string[i]))
        {
            return false;
        }

        integer_buffer[buffer_index] = string[i];

        buffer_index++;

        i++;
    }

    integer_buffer[buffer_index] = '\0';

    while (isspace(string[i]))
    {
        i++;
    }

    if (string[i] != '\0')
    {
        return false;
    }

    *integer = atoi(integer_buffer);

    return true;
}

bool validate_string(char *string, char *final_string)
{

    int start = 0;

    int end = strlen(string);

    int final_string_index = 0;

    while (isspace((unsigned char)string[start]))
    {
        start++;
    }

    while (end > start && isspace((unsigned char)string[end - 1]))
    {
        end--;
    }

    if (start == end)
    {
        return false;
    }

    for (int i = start; i < end; i++)
    {
        final_string[final_string_index] = string[i];

        final_string_index++;
    }

    final_string[final_string_index] = '\0';

    return true;
}

bool validate_char(char *string, char *final_char)
{
    int i = 0;

    char buffer_character;

    int length;

    while (isspace(string[i]))
    {
        i++;
    }

    length = strlen(string);

    if (i == length)
    {
        return false;
    }

    buffer_character = string[i];

    i++;

    if (string[i] != ' ' && string[i] != '\n' && string[i] != '\0')
    {
        return false;
    }

    while (i < length && string[i] != '\0')
    {
        if (string[i] != ' ' && string[i] != '\n')
        {
            return false;
        }

        i++;
    }

    *final_char = buffer_character;

    return true;
}

bool validate_name(char *string, char *final_string)
{

    int i = 0;

    int string_length;

    int buffer_index = 0;

    int end = strlen(string);

    char string_buffer[BUFFER_SIZE];

    while (isspace(string[i]))
    {
        i++;
    }

    while (end > i && isspace((unsigned char)string[end - 1]))
    {
        end--;
    }

    string_length = strlen(string);

    if (string_length == i)
    {
        return false;
    }

    while (i < end)
    {
        if ((string[i] < 'a' || string[i] > 'z') && (string[i] < 'A' || string[i] > 'Z'))
        {
            return false;
        }

        string_buffer[buffer_index] = string[i];

        buffer_index++;

        i++;
    }

    string_buffer[buffer_index] = '\0';

    strcpy(final_string, string_buffer);

    return true;
}