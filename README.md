# AddressBookC — Address Book Manager in C

A command-line **Address Book application** written in C that lets you create, search, edit, delete, and list contacts — with built-in input validation for names, phone numbers, and email addresses — and persists all contacts to a CSV file between sessions.

## Overview

AddressBookC is a menu-driven contact manager built using structures in C. Each contact stores a **name**, **mobile number**, and **email address**, and all input is validated against a set of rules (e.g., alphabetic-only names, 10-digit mobile numbers starting with 6–9, properly formatted `.com` email addresses) before being saved. Contacts persist across runs via a `contacts.csv` file that's loaded on startup and saved on exit.

## Features

- **Create Contact** — add a new contact with validated name, phone, and email.
- **Search Contact** — look up contacts by name, mobile number, or email (supports multiple matches for name search).
- **Edit Contact** — update a contact's name, phone, or email after finding it via search.
- **Delete Contact** — remove a contact after finding it via search, with a confirmation prompt.
- **List Contacts** — display all saved contacts in a formatted table.
- **Save & Exit** — persist all contacts to `contacts.csv` before quitting.
- **Input Validation** — enforces rules on names (alphabetic, min length), phone numbers (10 digits, starts with 6–9, unique), and emails (lowercase, valid `@`/`.com` format, unique), with up to 3 retry attempts before the program exits.

## Project Structure

```
.
├── main.c        # Entry point, menu loop and option routing
├── contact.c      # Core contact operations: create, search, edit, delete, list, validation
├── contact.h      # Contact/AddressBook structs and function prototypes
├── file.c         # Load/save contacts to and from contacts.csv
├── file.h         # File I/O function prototypes
├── contacts.csv    # Persisted contact data (auto-created/updated by the program)
└── a.out          # Compiled binary (optional, can be rebuilt)
```

## Building

Compile using `gcc`:

```bash
gcc main.c contact.c file.c -o a.out
```

This produces an executable named `a.out`.

## Usage

Run the program:

```bash
./a.out
```

You'll see a menu:

```
Address Book Menu:
1. Create contact
2. Search contact
3. Edit contact
4. Delete contact
5. List all contacts
6. Save and Exit
Enter your choice:
```

Enter the number corresponding to the action you want, and follow the on-screen prompts.

### Validation Rules

| Field | Rules |
|-------|-------|
| **Name** | Alphabetic characters and spaces only, minimum 4 characters |
| **Mobile Number** | Exactly 10 digits, must start with a digit between 6–9, must be unique |
| **Email** | Must start with a lowercase letter, lowercase/digits only, exactly one `@` and one `.`, must end in `.com` with a domain of at least 5 characters, must be unique |

Invalid entries get up to **3 retry attempts**; exceeding that terminates the program.

## Data Persistence

On startup, the program loads existing contacts from `contacts.csv` (if present). On choosing **"Save and Exit"**, all current contacts are written back to `contacts.csv` in the format:

```
#<contact_count>
name,phone,email
name,phone,email
...
```

## Notes / Limitations

- Maximum capacity is 100 contacts (`MAX_CONTACTS`).
- Contacts are only persisted when explicitly exiting via option 6 — closing the program another way will lose unsaved changes.
- Email validation requires a `.com` domain specifically; other TLDs (`.org`, `.net`, etc.) are not accepted.

## Author

Chandeesh K M
