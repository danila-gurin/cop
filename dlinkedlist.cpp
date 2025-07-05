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

node* getNode() {
    node* newnode;
    newnode = (node*)malloc(sizeof(node));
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
    newnode->left = NULL;
    newnode->right = NULL;
    return newnode;
}

int countNode(node *start) {
    node* temp = start;
    int count = 0;
    while (temp != NULL) {
        count++;
        temp = temp->right;
    }
    return count;
}

void cleanUp() {
    node* temp;
    while (start != NULL) {
        temp = start;
        start = start->right;
        free(temp);
    }
}   

void createList(int n) {
    int i;
    node *newnode, *temp;
    for (int i = 0; i < n; i++) {
        newnode = getNode();
        if (start == NULL) {
            start = newnode;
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

void traverseList(node *start) {
    node *temp = start;
    if (temp == NULL) {
        cout << "No events have been recorded." << endl;
    } else {
        while (temp != NULL) {
            cout << "Event ID: " << temp->eventId 
                 << ", Event Name: " << temp->eventName 
                 << ", Date: " << temp->date << endl;
            temp = temp->right;
        }
    }
}

void addToList(node *start) {
    node *newnode, *temp, *prev;
    if (start == NULL) {
        cout << "No events have been recorded yet." << endl;
        return;
    }

    int pos = 0, nodectr, ctr = 1;
        while (pos <= 1 || pos > nodectr) {
            cout << "Enter the position to insert the event record: ";
            cin >> pos;
            nodectr = countNode(start);
            if (pos <= 1 || pos > nodectr + 1) {
                cout << "Invalid position. Please enter a position between 1 and " << nodectr + 1 << "." << endl;
            }
        }
    temp = start;
    prev = start;

    while (ctr < pos) {
        prev = temp;
        temp = temp->right;
        ctr++;
    }
    newnode->left = prev;
    newnode->right = temp;
    prev->right = newnode;
    temp->left = newnode;
    

}


int main() {

    int choice = 0;


    menu:
        cout << "Welcome to the Event Management System!" << endl;
        cout << "1. Add Event Record" << endl;
        cout << "2. Insert Event Record" << endl;
        cout << "3. Delete Event Record" << endl;
        cout << "4. Display Event Records" << endl;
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
        node* newnode = getNode();
        addToList(newnode);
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
