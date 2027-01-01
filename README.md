# Library Management System (C)

A menu-driven Library Management System written in C using structures, functions and file handling. It allows users to manage book records and track books issued to and returned by students.

## Features

- **Add Books:** Add new books with details such as Book ID, title, author, ISBN, publisher, category and number of copies.
- **Duplicate ID Check:** Prevents adding a book if its Book ID already exists.
- **View Books:** Display all stored book records in a formatted table, including total, available and issued copies.
- **Search Books:** Find a book using its unique Book ID.
- **Update Book Records:** Modify the details of an existing book.
- **Delete Book Records:** Remove an existing book record.
- **Issue Books:** Issue available books to students and store their details.
- **Return Books:** Return issued books and update the available book count.
- **File Handling:** Store book and issue records permanently in text files.
- **Input Validation:** Validate user inputs to handle invalid entries and reduce input-related errors.

## Project Structure

```text
Library_Management_System/
│
├── data/
│   ├── books_info.txt
│   └── issue_info.txt
│
├── include/
│   ├── books.h
│   ├── students.h
│   └── validate.h
│
├── src/
│   ├── main.c
│   ├── books.c
│   ├── students.c
│   └── validate.c
│
├── .gitignore
├── LICENSE
└── README.md
```

## Requirements

- GCC Compiler
- A C compiler supporting the C11 standard
- Windows, Linux or another environment that supports GCC

## How to Run

**1. Clone the repository**

```bash
git clone https://github.com/yuvraj-817/Library-Management-System-C.git
```

**2. Move into the project directory**

```bash
cd Library-Management-System-C
```

**3. Compile the program**

```bash
gcc -Wall -Wextra -std=c11 -Iinclude src/main.c src/books.c src/students.c src/validate.c -o Library.exe
```

**4. Run the program**

```bash
.\Library.exe
```

**Note:** Run the executable from the project root directory because the program uses relative paths to access files inside the `data` folder.

## Concepts Used

This project uses several fundamental concepts of C programming:

- Structures
- Functions and modular programming
- File handling (`fopen`, `fscanf`, `fprintf`, `fclose`)
- Conditional statements and loops
- Arrays and strings
- Pointers
- Input validation
- String manipulation
- Reading, writing and updating records in text files

## License

This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for details.