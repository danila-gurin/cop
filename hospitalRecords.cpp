#include <iostream>
#include <vector>
#include <limits>
using namespace std;

struct slinklist {
    int patientId;
    string name;
    string disease;
    struct slinklist  *next;
};
typedef struct slinklist node;
node *start = NULL;

node* getNode() {
    node* newnode;
    newnode = (node*)malloc(sizeof(node));
    if (newnode == NULL) {
        cout << "Memory allocation failed" << endl;
        exit(1);
    }
    cout << "Enter patient ID: ";
    cin >> newnode->patientId;
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear the input buffer
    cout << "Enter patient name: ";
    getline(cin, newnode->name);
    cout << "Enter disease: ";
    getline(cin, newnode->disease);
    cout << "Patient record created successfully!" << endl;

    newnode->next = NULL;
    return newnode;
}

int countnode(node *start) {
    node* temp = start;
    int count = 0;
    while (temp != NULL) {
        count++;
        temp = temp->next;
    }
    return count;
}

int main() {

    int choice = 0;
    
    cout << "1. Register 'n' patients" << endl;
    cout << "2. Insert a new patient in the middle" << endl;
    cout << "3. Delete a patient record from the middle" << endl;
    cout << "4. Display all patient records" << endl;
    cout << "5. Exit" << endl;

    while (choice < 1 || choice > 5) {
        cout << "Enter your choice (1-5): ";
        cin >> choice;
        if (choice < 1 || choice > 5) {
            cout << "Invalid choice. Please try again." << endl;
        }
    }

    if (choice == 1) {
            choice = 0;
            int n = 0;
            while (n <= 0) {
                cout << "Enter the number of patients to register: ";
                cin >> n;
                if (n <= 0) {
                    cout << "Please enter a positive number." << endl;
                }
            }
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


            while (choice < 1 || choice > 5) {
            cout << "1. Register 'n' patients" << endl;
            cout << "2. Insert a new patient in the middle" << endl;
            cout << "3. Delete a patient record from the middle" << endl;
            cout << "4. Display all patient records" << endl;
            cout << "5. Exit" << endl;
            cout << "Enter your choice (1-5): ";
            cin >> choice;
            if (choice < 1 || choice > 5) {
                cout << "Invalid choice. Please try again." << endl;
            }
        }

        }

        if (choice == 2) {
            choice = 0;
            node *newnode, *temp, *prev;
            int pos, nodectr, ctr =1;
            cout << "Enter the position to insert the new patient record: ";
            cin >> pos;
            newnode = getNode();
            nodectr = countnode(start);
            if (pos > 1 && pos < nodectr) {
                temp = prev = start;
                while (ctr < pos) {
                    prev = temp;
                    temp = temp->next;
                    ctr++;
                }
                prev->next = newnode;
                newnode->next = temp;
            }
            else {
                cout << "Invalid position. Please enter a position between 1 and " << nodectr + 1 << "." << endl;
            }

            while (choice > 1) {
            cout << "1. Register 'n' patients" << endl;
            cout << "2. Insert a new patient in the middle" << endl;
            cout << "3. Delete a patient record from the middle" << endl;
            cout << "4. Display all patient records" << endl;
            cout << "5. Exit" << endl;
            cout << "Enter your choice (1-5): ";
            cin >> choice;
            if (choice < 1 || choice > 5) {
                cout << "Invalid choice. Please try again." << endl;
            }
        }


        }


   


    return 0;
}