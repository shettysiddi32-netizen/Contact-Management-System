#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <limits>
#include <algorithm>
#include <cctype>

using namespace std;

// Structure to store contact details
struct Contact {
    string name;
    string phone;
    string email;
    string address;
};

// Vector to store contacts dynamically
vector<Contact> contacts;

// File name for permanent storage
const string FILE_NAME = "contacts.txt";

// Convert text to lowercase for searching
string toLowerCase(string text) {
    transform(text.begin(), text.end(), text.begin(),
              [](unsigned char c) {
                  return tolower(c);
              });
    return text;
}

// Save contacts to file
void saveContacts() {
    ofstream file(FILE_NAME);

    if (!file) {
        cout << "Error saving contacts!\n";
        return;
    }

    for (const Contact &c : contacts) {
        file << c.name << "|"
             << c.phone << "|"
             << c.email << "|"
             << c.address << "\n";
    }

    file.close();
}

// Load contacts from file
void loadContacts() {
    ifstream file(FILE_NAME);

    if (!file) {
        return;
    }

    string line;

    while (getline(file, line)) {
        Contact c;

        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        size_t p3 = line.find('|', p2 + 1);

        if (p1 == string::npos ||
            p2 == string::npos ||
            p3 == string::npos) {
            continue;
        }

        c.name = line.substr(0, p1);
        c.phone = line.substr(p1 + 1, p2 - p1 - 1);
        c.email = line.substr(p2 + 1, p3 - p2 - 1);
        c.address = line.substr(p3 + 1);

        contacts.push_back(c);
    }

    file.close();
}

// Add a new contact
void addContact() {
    Contact c;

    cout << "\nEnter Name: ";
    getline(cin, c.name);

    cout << "Enter Phone: ";
    getline(cin, c.phone);

    cout << "Enter Email: ";
    getline(cin, c.email);

    cout << "Enter Address: ";
    getline(cin, c.address);

    contacts.push_back(c);

    saveContacts();

    cout << "\nContact added successfully!\n";
}

// Display all contacts
void displayContacts() {
    if (contacts.empty()) {
        cout << "\nNo contacts available.\n";
        return;
    }

    cout << "\n------ CONTACT LIST ------\n";

    for (int i = 0; i < contacts.size(); i++) {
        cout << "\nContact " << i + 1 << endl;
        cout << "Name: " << contacts[i].name << endl;
        cout << "Phone: " << contacts[i].phone << endl;
        cout << "Email: " << contacts[i].email << endl;
        cout << "Address: " << contacts[i].address << endl;
    }
}

// Search contacts by name or phone
void searchContact() {
    string search;

    cout << "\nEnter name or phone to search: ";
    getline(cin, search);

    string searchText = toLowerCase(search);
    bool found = false;

    for (const Contact &c : contacts) {
        if (toLowerCase(c.name).find(searchText) != string::npos ||
            c.phone.find(search) != string::npos) {

            cout << "\nContact Found!\n";
            cout << "Name: " << c.name << endl;
            cout << "Phone: " << c.phone << endl;
            cout << "Email: " << c.email << endl;
            cout << "Address: " << c.address << endl;

            found = true;
        }
    }

    if (!found) {
        cout << "\nContact not found.\n";
    }
}

// Edit an existing contact
void editContact() {
    string search;

    cout << "\nEnter phone number of contact to edit: ";
    getline(cin, search);

    for (Contact &c : contacts) {
        if (c.phone == search) {
            cout << "\nContact found. Enter new details:\n";

            cout << "Enter Name: ";
            getline(cin, c.name);

            cout << "Enter Phone: ";
            getline(cin, c.phone);

            cout << "Enter Email: ";
            getline(cin, c.email);

            cout << "Enter Address: ";
            getline(cin, c.address);

            saveContacts();

            cout << "\nContact updated successfully!\n";
            return;
        }
    }

    cout << "\nContact not found.\n";
}

// Delete a contact
void deleteContact() {
    string search;

    cout << "\nEnter phone number of contact to delete: ";
    getline(cin, search);

    for (int i = 0; i < contacts.size(); i++) {
        if (contacts[i].phone == search) {
            contacts.erase(contacts.begin() + i);

            saveContacts();

            cout << "\nContact deleted successfully!\n";
            return;
        }
    }

    cout << "\nContact not found.\n";
}

// Main function
int main() {
    loadContacts();

    int choice;

    do {
        cout << "\n===== CONTACT MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Contact\n";
        cout << "2. Display All Contacts\n";
        cout << "3. Search Contact\n";
        cout << "4. Edit Contact\n";
        cout << "5. Delete Contact\n";
        cout << "6. Exit\n";

        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "\nInvalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                addContact();
                break;

            case 2:
                displayContacts();
                break;

            case 3:
                searchContact();
                break;

            case 4:
                editContact();
                break;

            case 5:
                deleteContact();
                break;

            case 6:
                saveContacts();
                cout << "\nContacts saved. Exiting program...\n";
                break;

            default:
                cout << "\nInvalid choice. Try again.\n";
        }

    } while (choice != 6);

    return 0;
}