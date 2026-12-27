1. **PROJECT OVERVIEW**
-> The Address Book is a console-based contact management application developed in C. It allows users to    create, search, edit, delete, and view contact information through a menu-driven interface.
-> The project stores contact records permanently in a text file, ensuring that saved contacts remain       available after the application is restarted.
   
3. **PROJECT OBJECTIVES**
-> Manage contact information using a simple command-line interface
-> Provide basic contact CRUD operations
-> Validate user-entered names, phone numbers, and email addresses
-> Prevent duplicate contact names, phone numbers, and email addresses
-> Maintain contact records using file-based persistent storage
->Demonstrate the use of structures, arrays, functions, pointers, string operations, and file handling    in C.

3. **PROJECT SCOPE**
-> Included Features
-> Create new contacts
-> Search contacts by name, phone number, or email address
-> Edit existing contact details
-> Delete contacts after confirmation
-> Display all saved contacts
-> Automatically load contacts when the application starts
-> Save contacts when the user exits
-> Validate contact fields before adding or modifying records
-> Limit the address book to a maximum of 100 contacts



4. System Features

Contact Data
Each contact contains:
Name
10-digit phone number
Gmail address

Create Contact
Users can enter a name, phone number, and email address. The application:

Requires a name of at least three characters
Requires a 10-digit numeric phone number
Accepts Gmail addresses in the format username@gmail.com
Rejects duplicate names, numbers, and email addresses
Allows only three validation attempts for each field
Stores valid contact details in memory

Search Contact
Contacts can be searched using:
Name
Phone number
Email address
Name searches are case-insensitive, while phone number and email searches use exact matching.

Edit Contact
Users can locate a contact by name and choose to modify:

Name
Phone number
Email address
Updated values are checked before replacing the existing information.

Delete Contact

The application:

Finds the contact by name
Requests confirmation using yes or no
Removes the contact and shifts subsequent records in the array
Decreases the stored contact count
List Contacts
The application displays all available contacts in a tabular format containing:

Serial number
Name
Phone number
Email address
Persistent Storage
Contacts are stored in contacts.txt using comma-separated values: Name, PhoneNumber, Email.

