# C Console Address Book Manager 📘

A robust command-line application for managing contacts, developed entirely in the C programming language. This project demonstrates core C concepts, structured programming, and file persistence for a functional utility.

## ✨ Features

* **Core CRUD Operations:** Complete functionality to **Create**, **Search**, **Edit**, and **Delete** contacts.
* **Data Validation:** Implements strict validation for:
    * **Phone Number:** Must be 10 digits and unique.
    * **Email ID:** Checks for the presence of `@` and `.com`, no uppercase letters, and uniqueness.
* **File Persistence:** Contacts are automatically loaded from and saved to a **`contact.csv`** file using standard C file I/O.
* **Modular Design:** Separates logic into distinct files (`contact.c`, `file.c`, `main.c`) using header files for clear organization and maintainability.
* **Dummy Data Population:** Includes a `populate.c` file to easily load initial test data.

## 🛠️ Technologies Used

* **C Programming Language**
* **Standard C Libraries** (`stdio.h`, `stdlib.h`, `string.h`, `ctype.h`)
* **Custom Structs** for `Contact` and `AddressBook` data models.
* **File I/O** (using `fopen`, `fprintf`, `fscanf`)

## 🚀 How to Compile and Run

This project is compiled from multiple source files and requires a C compiler like GCC.

1.  **Clone the repository:**
    ```bash
    git clone [https://github.com/yourusername/C-AddressBook-Manager.git](https://github.com/yourusername/C-AddressBook-Manager.git)
    cd C-AddressBook-Manager
    ```

2.  **Compile all source files:**
    You must compile all `.c` files together to create a single executable:
    ```bash
    gcc main.c contact.c file.c populate.c -o addressbook
    ```

3.  **Run the application:**
    ```bash
    ./addressbook
    ```

## 📂 Project Structure

| File | Description |
| :--- | :--- |
| `main.c` | Contains the primary menu (`Address Book Menu:`) and the main game loop. |
| `contact.c` / `contact.h` | Implements core contact logic (Create, Search, Edit, Delete, List) and data validation functions (`validate_phone`, `validate_email`). |
| `file.c` / `file.h` | Handles persistent data storage, including saving contacts (`saveContactsToFile`) and loading contacts (`loadContactsFromFile`) from the `contact.csv` file. |
| `populate.c` / `populate.h` | Contains static dummy contact data and the function (`populateAddressBook`) to initialize the address book with test entries. |
