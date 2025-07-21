#include <iostream>
#include <vector>
#include <limits>
#include <string>
#include <stack>
using namespace std;


// struct for a binary tree to manage product catalog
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
   
    // Input validation for product ID, name, and price
    cout << "Enter the product ID for the node: ";
    while (!(cin >> newnode->productId)) {
        cout << "Invalid input. Please enter a number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); 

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
    // validate input for number of products
    while (!(cin >> n)) {
        cout << "Invalid input. Please enter a number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
      for (int i = 0; i < n; i++) {
        node* newnode = getNode();
        // if the tree is empty, set the new node as the root
        if (root == NULL) {
            root = newnode;
        } else {
            // if the tree is not empty, find the correct position for the new node
            node* current = root;
            node* parent = NULL;
            while (current != NULL) {
                parent = current;
                // if the new node's price is less than the current node's price, go left. otherwise, go right.
                if (newnode->productPrice < current->productPrice) {
                    current = current->left;
                } else {
                    current = current->right;
                }
            }
            // if we reach a NULL pointer, we found the position to insert the new node. final check to insert either at the left or right.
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

// Function to display products in sorted order (in-order traversal)
void displayProducts() {
    if (root == NULL) {
        cout << endl << "No products in the catalog." << endl;
    } else {
        cout << endl << "Products in the catalog (sorted by price):" << endl;

        // using a stack to perform in-order traversal iteratively
        stack<node*> s;
        node* current = root;

        while (current != NULL || !s.empty()) {

            // go to the leftmost node
            while (current != NULL) {
                s.push(current);
                current = current->left;
            }
            // process the node at the top of the stack
            current = s.top();
            s.pop();
            cout << "Product ID: " << current->productId 
                 << ", Name: " << current->productName 
                 << ", Price: $" << current->productPrice << endl;

            // go to the right node
            current = current->right;
        }
    }
}

// recursive function to clean up the binary tree
void cleanUp(node* root) {
    if (root == NULL) {
        return;
    }
    cleanUp(root->left);
    cleanUp(root->right);
    delete root;
}


int main() {

    int choice = 0;

    // main menu loop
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
                cleanUp(root);
                return 0;
            default:
                cout << "Invalid choice. Please try again." << endl;
                break;
        }
    }

    return 0;
}
