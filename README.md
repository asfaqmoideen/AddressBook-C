# AddressBook-C

A simple, console-based **Address Book manager** written in C. It lets you create, search, edit, delete, and list contacts (name, phone, email), with input validation and persistent storage to a CSV file so your contacts survive between runs.

## Features

- **Create contact** — add a name, phone number, and email, each validated before it's accepted.
- **Search contact** — look up a contact by name, phone, or email (any one field).
- **Edit contact** — update any field of an existing contact; press Enter on a field to leave it unchanged.
- **Delete contact** — search for a contact and confirm before removing it.
- **List all contacts** — view every contact in a formatted table, with the option to sort by name, phone, or email.
- **Save & Exit** — persists all contacts to `contacts.csv` before quitting.
- **Exit without saving** — quits immediately, discarding any unsaved changes.
- **Input validation:**
  - Name — letters and spaces only
  - Phone — digits only, and must be unique across the address book
  - Email — must contain `@` followed later by a `.` (basic email shape check)
- Contacts are automatically loaded from `contacts.csv` on startup.

## Project structure

```
AddressBook-C/
├── main.c          # Entry point — displays the menu and dispatches user choices
├── contact.c        # Core logic: create/search/edit/delete/list contacts, validation, sorting
├── contact.h         # Contact & AddressBook struct definitions, function declarations
├── file.c            # Save/load contacts to/from contacts.csv
├── file.h             # Declarations for saveContactsToFile / loadContactsFromFile
├── populate.c          # Optional helper to bulk-populate the address book with sample data
├── populate.h           # Declaration for populateAddressBook
├── contacts.csv          # Persisted contact data (created/updated by the program)
├── contacts.txt            # Sample/alternate contact data
├── a.out, a.exe              # Precompiled binaries (Linux/Windows) — safe to delete and rebuild
└── contact.h.gch, file.h.gch  # Precompiled GCC header files (build artifacts)
```

## Requirements

- A C compiler (GCC or Clang)
- A terminal (Linux/macOS/WSL) or Windows with MinGW/GCC installed

## Building

From the project root, compile all the source files together:

```bash
gcc main.c contact.c file.c populate.c -o addressbook
```

This produces an executable named `addressbook` (feel free to rename it).

> **Note:** The repo already contains prebuilt binaries (`a.out` for Linux/macOS, `a.exe` for Windows) and precompiled header files (`.gch`). These are build artifacts from the author's machine — you can ignore or delete them and rebuild fresh with the command above. It's a good idea to add `a.out`, `a.exe`, and `*.gch` to a `.gitignore` going forward.

## Running

```bash
./addressbook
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
7. Exit
Enter your choice:
```

Enter the number corresponding to the action you want, and follow the on-screen prompts.

### Example: creating a contact

```
Enter your choice: 1
Enter the details to add a contact to the address book:
Enter the name: Jane Doe
Enter the phone number: 9876543210
Enter the email: jane.doe@example.com
A new contact was added with name Jane Doe
```

### Example: listing contacts (with sorting)

```
Enter your choice: 5
----------------------------------------------------------------------
S.No Name                Phone          Email
----------------------------------------------------------------------
1    Jane Doe            9876543210     jane.doe@example.com
----------------------------------------------------------------------
Enter the field option to sort[press any key to skip]
1.Name  2.Phone  3.Email
Option : 1
```

## Data persistence

Contacts are stored in **`contacts.csv`**, in the format:

```
<total contact count>
<index>,<name>,<phone>,<email>
<index>,<name>,<phone>,<email>
...
```

- On startup, the program automatically loads existing contacts from `contacts.csv`.
- Choosing **"6. Save and Exit"** from the menu writes the current in-memory contact list back to `contacts.csv`.
- Choosing **"7. Exit"** discards any changes made during the session.

## Limitations

- The address book has a fixed capacity of **100 contacts** (`MAX_CONTACTS` in `contact.h`); this would need to be changed (or switched to dynamic allocation) to store more.
- Email validation is a basic structural check (presence of `@` and a later `.`) rather than full RFC-compliant validation.
- No command-line arguments or config file — all interaction happens through the console menu.
