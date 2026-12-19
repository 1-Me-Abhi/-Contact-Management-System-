# Contact Management System

A modular command-line contact manager written in C.

## Build and run

```sh
make
./contact-manager
```

Or compile directly:

```sh
cc -std=c11 -Wall -Wextra -Wpedantic main.c contacts.c storage.c -o contact-manager
```

## Features

- Add, view, search, update, and delete contacts
- Dynamically grow the contact list as needed
- Sort contacts alphabetically by name
- Validate required fields, phone characters, and email format
- Load contacts from `contacts.txt` at startup and save on exit

Each stored line uses `name|phone|email`. The `|` character and line breaks are rejected in fields so the file remains readable.
