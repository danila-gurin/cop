#include <iostream>
#include <vector>
#include <limits>
#include <string>
#include <stack>
using namespace std;


struct binaryTree {
    int productId;
    string productName;
    double productPrice;
    struct binaryTree *left;
    struct binaryTree *right;
};
typedef struct binaryTree node;
node *root = NULL;



// Function to create a new node
node* getNode() {
    node* newnode = new node;
    if (newnode == NULL) {
        cout << "Memory allocation failed" << endl;
        exit(1);
    }
    cout << "Enter the product ID for the node: ";
    while (!(cin >> newnode->productId)) {
        cout << "Invalid input. Please enter a number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear the newline character from the input buffer

    cout << "Enter the product name for the node: ";
    getline(cin, newnode->productName);
    cout << "Enter the product price for the node: ";
    while (!(cin >> newnode->productPrice)) {
        cout << "Invalid input. Please enter a number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    newnode->left = NULL;
    newnode->right = NULL;
    return newnode;
}

// Function to insert 'n' products

void insertProducts() {
    int n = 0;
    cout << "Enter the number of products to insert: ";
    while (!(cin >> n)) {
        cout << "Invalid input. Please enter a number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
      for (int i = 0; i < n; i++) {
        node* newnode = getNode();
        if (root == NULL) {
            root = newnode;
        } else {
            node* current = root;
            node* parent = NULL;
            while (current != NULL) {
                parent = current;
                if (newnode->productPrice < current->productPrice) {
                    current = current->left;
                } else {
                    current = current->right;
                }
                if (current == NULL) {
                    if (newnode->productPrice < parent->productPrice) {
                        parent->left = newnode;
                    } else {
                        parent->right = newnode;
                    }
                }
            }
        }
    }
}

void displayProducts() {
    if (root == NULL) {
        cout << endl << "No products in the catalog." << endl;
    } else {
        cout << endl << "Products in the catalog (sorted by price):" << endl;
        stack<node*> s;
        node* current = root;

        while (current != NULL || !s.empty()) {
            while (current != NULL) {
                s.push(current);
                current = current->left;
            }
            current = s.top();
            s.pop();
            cout << "Product ID: " << current->productId 
                 << ", Name: " << current->productName 
                 << ", Price: $" << current->productPrice << endl;
            current = current->right;
        }
    }
}


int main() {

    int choice = 0;
    while (true) {
        cout << "1. Insert products into the catalog" << endl;
        cout << "2. Sort and display products" << endl;
        cout << "3. Exit" << endl;

        cout << "Enter your choice (1-3): ";
        cin >> choice;

        switch (choice) {
            case 1:
                insertProducts();
                break;
            case 2:
                displayProducts();
                break;
            case 3:
                cout << "Exiting the program. Goodbye!" << endl;
                return 0;
            default:
                cout << "Invalid choice. Please try again." << endl;
                break;
        }
    }

    return 0;
}
