#include <iostream>
#include <vector>
#include <limits>
#include <string>
using namespace std;


// struct for a single linked list
struct slinklist {
    string location;
    float temperature;
    string timestamp;
    struct slinklist  *next;
};
typedef struct slinklist node;
node *start = NULL;


// a getNode function to create a new node
node* getNode() {
    node* newnode;
    newnode = new node;
    if (newnode == NULL) {
        cout << "Memory allocation failed" << endl;
        exit(1);
    }

    // make sure to validate input for each data field
   
    cout << "Enter location name: ";
    getline(cin, newnode->name);
    cout << "Enter temperature: ";
    while (!(cin >> newnode->patientId)) {
        cout << "Invalid Temperature. Enter a number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter disease: ";
    getline(cin, newnode->disease);
    cout << "Patient record created successfully!" << endl;
    newnode->next = NULL;
    return newnode;
}


// function to get the size of the linked list
int countnode(node *start) {
    node* temp = start;
    int count = 0;
    // add to count while the next node is not NULL
    while (temp != NULL) {
        count++;
        temp = temp->next;
    }
    return count;
}


// function to clean up the linked list and free memory
void cleanUp() {
    node* temp;
    while (start != NULL) {
        temp = start;
        start = start->next;
        delete temp;
    }
}


// function for choice 1, to register 'n' patients
void registerRecords() {
    int n = 0;

    // make sure we get a valid 'n' value
    while (n <= 0) {
        cout << "Enter the number of records to register: ";
        cin >> n;
        if (n <= 0) {
            cout << "Please enter a positive number." << endl;
        }
    }

    // create 'n' nodes and add them to the linked list
    node *newnode, *temp;
    for (int i = 0; i < n; i++) {
        newnode = getNode();
        if (start == NULL) {
                start = newnode;
        } else {
            temp = start;
            while (temp->next != NULL) {
                temp = temp->next;
            }
            temp->next = newnode;
        }
    }
}


// function to add a new patient record in the middle of the linked list
void addToList() {
    node *newnode, *temp, *prev;
    int pos = 0, nodectr, ctr =1;

    // get the current size of the linked list
    nodectr = countnode(start);

    // if there is less than 2 records, we cannot add a new record in the middle
    if (nodectr < 2) {
        cout << "Cannot add a record. There are not enough records." << endl;
        return;
    }

    // if the position is invalid, prompt the user to enter a valid position
    while (pos <= 1 || pos > nodectr) {
        cout << "Enter the position to insert the new patient record: ";
        cin >> pos;
        if (pos <= 1 || pos > nodectr) {
            cout << "Invalid position. Please enter a position between 1 and " << countnode(start) + 1 << "." << endl;
                
            }
        }

    newnode = getNode();
    

    // if the position is valid, insert the new node at the specified position
    if (pos > 1 && pos <= nodectr) {
        temp = prev = start;
        // traverse the list to find the position to insert the new node
        while (ctr < pos) {
            prev = temp;
            temp = temp->next;
            ctr++;
        }
        // insert the new node at the specified position
        prev->next = newnode;
        newnode->next = temp;
    } else {
        cout << "Invalid position. Please enter a position between 1 and " << nodectr + 1 << "." << endl;
        }
}


// function to delete a patient record from the middle of the linked list
void deleteFromList() {
    node *temp, *prev;
    int pos, nodectr, ctr =1;
    // get the current size of the linked list
    nodectr = countnode(start);

    // if there are less than 2 records, we cannot delete a record in the middle
    if (nodectr <= 2) {
        cout << "Cannot remove a record in the middle. There are not enough records." << endl;
        return;
    }
    // if the position is invalid, prompt the user to enter a valid position
    while ((pos <= 1 || pos > nodectr) ) {
        cout << "Enter the position to delete the patient record: ";
        cin >> pos;
        if (pos <= 1 || pos > nodectr) {
            cout << "Invalid position. Please enter a position between 1 and " << countnode(start) << "." << endl;
        }
    }

    // if the position is valid, delete the node at the specified position  
    if (pos > 1 && pos < nodectr) {
        temp = prev = start;

        // traverse the list to find the position to delete the node
        while (ctr < pos) {
            prev = temp;
            temp = temp->next;
            ctr++;
        }

    // if the position is valid, delete the node at the specified position
        prev->next = temp->next;
        delete temp;
    } else {
        cout << "Invalid position. Please enter a position between 1 and " << nodectr + 1 << "." << endl;
        }
}


// function to display all patient records in the linked list
void displayList() {
    node *temp = start;

    // if the list is empty, print a message
    if (temp == NULL) {
        cout << "No patient records found." << endl;

    // if the list is not empty, traverse the list and print each record
    } else {
        cout << "Patient Records:" << endl;
        while (temp != NULL) {
            cout << "Patient ID: " << temp->patientId << ", Name: " << temp->name 
            << ", Disease: " << temp->disease << endl;
            temp = temp->next;
        }
        cout << endl;
    }
}

int main() {

    int choice = 0;
    
    // display the menu
    menu:
        cout << "1. Register 'n' records" << endl;
        cout << "2. Insert a new patient in the middle" << endl;
        cout << "3. Delete a patient record from the middle" << endl;
        cout << "4. Display all patient records" << endl;
        cout << "5. Exit" << endl;

    // prompt the user to enter a choice and validate it
    while (choice < 1 || choice > 5) {
        cout << "Enter your choice (1-5): ";
        cin >> choice;
        if (choice < 1 || choice > 5) {
            cout << "Invalid choice. Please try again." << endl;
        }
    }


    // execute each choice
    if (choice == 1) {
            choice = 0;
            registerRecords();
            goto menu;

    }

    if (choice == 2) {
        choice = 0;
        addToList();
        goto menu;

    }

    if (choice == 3) {
        choice = 0;
        deleteFromList();
        goto menu;
    }

    if (choice == 4) {
        displayList();
        choice = 0;
        goto menu;  // Return to the menu after displaying records
    }

    if (choice == 5) {
        cleanUp();
        cout << "Exiting the program." << endl;
        return 0;
    }

    
    return 0;
}