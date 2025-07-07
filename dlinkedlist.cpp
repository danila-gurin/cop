#include <iostream>
#include <vector>
#include <limits>
using namespace std;


struct dlinklist {
    struct dlinklist *left;
    int eventId;
    string eventName;
    string date;
    struct dlinklist *right;
};

typedef struct dlinklist node;
node *start = NULL;


// function to create a new node
node* getNode() {
    // allocate memory for a new node
    node* newnode;
    newnode = (node*)malloc(sizeof(node));

    // validate all inputs
    cout << "Enter event ID: ";
    while (!(cin >> newnode->eventId)) {
        cout << "Invalid ID. Enter a number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter event name: ";
    getline(cin, newnode->eventName);
    cout << "Enter event date: ";
    getline(cin, newnode->date);
    cout << "Event record created successfully!" << endl;   

    // initialize the left and right pointers
    newnode->left = NULL;
    newnode->right = NULL;
    return newnode;
}

// function to get the size of the linked list
int countNode(node *start) {
    node* temp = start;
    int count = 0;
    // increase count until temp is NULL
    while (temp != NULL) {
        count++;
        temp = temp->right;
    }
    return count;
}


// clean up function used when exiting the program
void cleanUp() {
    node* temp;
    while (start != NULL) {
        temp = start;
        start = start->right;
        free(temp);
    }
}   


// function to create a doubly linked list with 'n' nodes
void createList(int n) {
    node *newnode, *temp;
    // loop from 0 to n-1 to create 'n' nodes
    for (int i = 0; i < n; i++) {
        newnode = getNode();
        // if the list is empty, set the new node as the start
        if (start == NULL) {
            start = newnode;
        // if the list is not empty, traverse to the end and add the new node
        } else {
            temp = start;
            while (temp->right != NULL) {
                temp = temp->right;
            }
            temp->right = newnode;
            newnode->left = temp;
        }
    }
}


// function to traverse the linked list and display all event records
void traverseList(node *start) {
    node *temp = start;
    // if the list is empty, print a message
    if (temp == NULL) {
        cout << "No events have been recorded." << endl;
    // if the list is not empty, traverse the list and print each record
    } else {
        while (temp != NULL) {
            cout << "Event ID: " << temp->eventId 
                 << ", Event Name: " << temp->eventName 
                 << ", Date: " << temp->date << endl;
            temp = temp->right;
        }
        cout << endl;
    }
}


// function to add a new event record at the beginning of the linked list
void addToList() {
    node *newnode;
    newnode = getNode();
    // if the list is empty, set the new node as the start
    if (start == NULL) {
        start = newnode;
    // if the list is not empty, insert the new node at the beginning
    } else {
        newnode->right = start;
        start->left = newnode;
        start = newnode;
    }
}


// function to delete the most recent event record from the linked list
void deleteFromList() {
    node *temp;
    // if the list is empty, print a message
    if (start == NULL) {
        cout << "No events to delete." << endl;
        return;
    }

    // if there is only one node, delete it and set start to NULL
    if (countNode(start) == 1) {
        free(start);
        start = NULL;
        return;
    }

    // delete the most recent event record (the last node)
    temp = start; 
    while (temp->right) {
        temp = temp->right;
    }
    temp->left->right = NULL;
    free(temp);

}


int main() {

    int choice = 0;

    // menu loop
    menu:
        cout << "1. Add Event Record" << endl;
        cout << "2. Insert Event Record at the Beginning" << endl;
        cout << "3. Delete Most Recent Event Record" << endl;
        cout << "4. Display Event Records" << endl;
        cout << "5. Exit" << endl << endl;

    // make sure the choice is valid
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
        int n = 0;

        // validate the n value
        while (n <= 0) {
            cout << "Enter the number of events to register: ";
            cin >> n;
            if (n <= 0) {
                cout << "Please enter a positive number." << endl;
            }
        }

        createList(n);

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
        cout << "Most recent event record deleted successfully!" << endl;
        goto menu;
    }

    if (choice == 4) {
        choice = 0;
        traverseList(start);
        goto menu;
    }



    if (choice == 5) {
        cleanUp();
        cout << "Exiting the program. Goodbye!" << endl;
        return 0;
    }




    return 0;
}
