#include <iostream>
#include <vector>
#include <limits>
using namespace std;


class Person {
    string name;
    double kilograms;
    double heightMeters;
    double BMI;

public:
    void Greeting() {
        cout << "Hello, my name is " << name << endl;
    }

    void calculateBMI() {
        if (heightMeters > 0) {
            BMI = kilograms / (heightMeters * heightMeters);
            if (BMI < 18.5) {
                cout << name << "'s " << "BMI is " << BMI << endl;
                cout << name << "'s risk category is " << "Underweight" << endl;
            } else if (BMI >= 18.5 && BMI < 24.9) {
                cout << name << "'s " << "BMI is " << BMI << endl;
                cout << name << "'s risk category is " << "Normal weight" << endl;
            } else if (BMI >= 25 && BMI < 29.9) {
                cout << name << "'s " << "BMI is " << BMI << endl;
                cout << name << "'s risk category is " << "Overweight" << endl;
            } else {
                cout << name << "'s " << "BMI is " << BMI << endl;
                cout << name << "'s risk category is " << "Obese" << endl;
            }
        } else {
            cout << "Height must be greater than zero." << endl;
            BMI = -1; // Indicating an error
        }
    }

    // Adding getters and setters for private members
    void setName(const string& newName) { name = newName; }
    void setKilograms(double kg) { kilograms = kg; }
    void setHeightMeters(double height) { heightMeters = height; }
    double getBMI() const { return BMI; }
    string getName() const { return name; }
};

    void selectionSort(vector<double>& arr) {
        int n = arr.size();
        for (int i = 0; i < n - 1; i++) {
            int minIndex = i;
            for (int j = i + 1; j < n; j++) {
                if (arr[j] < arr[minIndex]) {
                    minIndex = j;
                }
            }
            swap(arr[i], arr[minIndex]);
        }
    }

    
    int main() {
        vector<Person> people;
        vector<double> numbers;
    


        cout << "Welcome to the BMI Program!" << endl;  
        cout << "Please select an option:"  << endl;
        cout << "1. Calculate BMI" << endl;
        cout << "2. Sort people by BMI" << endl;
        cout << "3. Exit" << endl;
        int choice = 0;
        cout << "Enter your choice: ";
        while (choice < 1 || choice > 3) {
            cin >> choice;
            if (choice < 1 || choice > 3) {
                cout << "Invalid choice. Please enter a number between 1 and 3: ";
            }
        }


        while (choice == 1 || choice == 2) {
                 if (choice == 1) {
            Person person;
            string name;
            double kilograms;
            double heightMeters;
            cout << "Enter name: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
            getline(cin, name);
            person.setName(name);
            
            cout << "Enter weight (kg): ";
            cin >> kilograms;
            person.setKilograms(kilograms);

            cout << "Enter height (m): ";
            cin >> heightMeters;
            person.setHeightMeters(heightMeters);


            person.Greeting();
            person.calculateBMI();
            numbers.push_back(person.getBMI());
            people.push_back(person);

            choice = 0;
            cout << "Please select an option:"  << endl;
            cout << "1. Calculate BMI" << endl;
            cout << "2. Sort people by BMI" << endl;
            cout << "3. Exit" << endl;
            cout << "Enter your choice: ";
            while (choice < 1 || choice > 3) {
                cin >> choice;
                if (choice < 1 || choice > 3) {
                    cout << "Invalid choice. Please enter a number between 1 and 3: ";
            }
        }
    }

        if (choice == 2) {
            cout << "sorting people by BMI..." << endl;
            cout << "Sorted list: " << endl; 
            selectionSort(numbers);
            for (int i = 0; i < numbers.size(); i++) {
            for (int j = 0; j < people.size(); j++) {
                if (numbers[i] == people[j].getBMI()) {
                    cout << people[j].getName() << "'s - BMI: " << numbers[i] << endl;
                    break; 
                }
            }
        }

        choice = 0;
        cout << "Please select an option:"  << endl;
        cout << "1. Calculate BMI" << endl;
        cout << "2. Sort people by BMI" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter your choice: ";
        while (choice < 1 || choice > 3) {
            cin >> choice;
            if (choice < 1 || choice > 3) {
                cout << "Invalid choice. Please enter a number between 1 and 3: ";
            }
        }
        }

        }

       
        if (choice == 3) {
            cout << "Exiting the program...Goodbye!" << endl;
            return 0;
        }   

    
        return 0;
    }