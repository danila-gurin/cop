#include <iostream>
#include <vector>
#include <limits>
#include <string>
using namespace std;


// struct for a queue to manage customer orders
struct CustomerQueue {
    int customerOrderId;
    string customerName;
    struct CustomerQueue *next;
};
typedef struct CustomerQueue node;
node *front = NULL;
node *rear = NULL;


// a getNode function to create a new node
node* getNode() {
    node* newnode;
    newnode = new node;

    // make sure to validate input for each data field
    cout << "Enter customer order ID: ";
    while (!(cin >> newnode->customerOrderId)) {
        cout << "Invalid ID. Enter a number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter customer name: ";
    getline(cin, newnode->customerName);
    newnode->next = NULL;
    return newnode;
}

// function to clean up the linked list and free memory
void cleanUp() {
    node* temp;
    while (front != NULL) {
        temp = front;
        front = front->next;
        delete temp;
    }
}

// function to insert a new customer order into the queue
void insertCustomer() {
    node *temp, *newnode;
    newnode = getNode();
    // if the queue is empty, set both front and rear to the new node
    if (front == NULL) {
        front = newnode;
        rear = newnode;
    } else {
        // if the queue is not empty, add the new node to the end of the queue
        rear->next = newnode;
        rear = newnode;
    }
}

// function to process and remove the front customer order from the queue
void deleteCustomer() {
    node *temp;
    // check if the queue is empty before processing
    if (front == NULL) {
        cout << "Queue is empty. No customer to process." << endl;
        return;
    } else {
        // if the queue is not empty, process the front customer order
        temp = front;
        cout << "Processing customer order ID: " << front->customerOrderId << ", Name: " << front->customerName << endl;
        front = front->next;
        delete temp;
    }

}

// function to display all customer orders in the queue
void displayCustomers() {
    node *temp;
    if (front == NULL) {
        cout << endl << "No customer orders in the queue." << endl << endl;
        return;
    } else {
        temp = front;
        cout << endl << "Customer Orders in the Queue:" << endl;
        while (temp != NULL) {
            cout << "Order ID: " << temp->customerOrderId << ", Name: " << temp->customerName << endl;
            temp = temp->next;
        }
    }
    cout << endl;
}



int main() {
    int choice = 0;
  
    // main loop to display menu and handle user choices
    while (true) {
        cout << "1. Insert a customer/order to the queue" << endl;
        cout << "2. Process and remove the customer/order" << endl;
        cout << "3. Display all customer orders in the queue" << endl;
        cout << "4. Exit" << endl;

        cout << "Enter your choice (1-4): ";
        cin >> choice;

        switch (choice) {
            case 1:
                insertCustomer();
                break;
            case 2:
                deleteCustomer();
                break;
            case 3:
                displayCustomers();
                break;
            case 4:
                cleanUp();
                cout << "Exiting the program. Goodbye!" << endl;
                return 0;
            default:
                cout << "Invalid choice. Please try again." << endl;
                break;
        }
    }


}
