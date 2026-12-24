# Library Management System (C)

A simple command-line Library Management System written in C. The project is built to practise core C programming concepts while managing basic book records through a text file.

## Features

- **Add Books:** Add new books with details such as Book ID, title, author, ISBN, publisher, category and number of copies.
- **Duplicate ID Check:** Prevents adding a book if its Book ID already exists.
- **View Books:** Display all stored book records in a formatted table.
- **Search Books:** Find a book using its unique Book ID.
- **File Handling:** Store book records permanently in a text file, so the data remains available even after the program is closed.
- **Input Validation:** Basic validation to avoid invalid entries.

## Project Structure

```text
Library_Management_System/
│
├── data/
│   └── books_info.txt 
│
├── src/
│   └── main.c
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

Clone the repository:

```bash
git clone https://github.com/yuvraj-817/Library-Management-System-C.git
```

Move into the project directory:

```bash
cd Library-Management-System-C
```

Compile the program:

```bash
gcc -D_CRT_SECURE_NO_WARNINGS -Wall -Wextra -std=c11 src/main.c -o main.exe
```

Run the program:

```bash
./main.exe
```

**Note:** Run the executable from the project root directory because the program uses relative paths to access files inside the `data` folder.

## Concepts Used

This project uses several fundamental concepts of C programming:

- Structures
- Functions and modular programming
- File handling (`fopen`, `fscanf`, `fprintf`, `fclose`)
- Conditional statements and loops
- Arrays and strings
- Input validation
- String manipulation
- Reading and writing records in text files

## Current Scope

The current version focuses on adding, viewing and searching book records. The project is being developed step by step, so additional library operations can be introduced in future updates.

## License

This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for details.