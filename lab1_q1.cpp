#include <iostream>
#include <string>
#include <stdlib.h>
#include <algorithm>
#include <functional>
#include <vector>
using namespace std;


class Person {
    public:
        std::string name;
        double kilograms;
        double heightMeters;
        double BMI;
        std::string riskCategory;
        void Greetings() {
            std::cout << "Hello, my name is " << name << std::endl;
        }
        void calculateBMI() {
            BMI = kilograms / (heightMeters * heightMeters);
        }
};

int main() {
    Person persons[3];

    persons[0].name = "Aubrey Graham";
    persons[0].kilograms = 68.0;
    persons[0].heightMeters = 1.65;
    persons[0].calculateBMI();

    persons[1].name = "Bob";
    persons[1].kilograms = 85.0;
    persons[1].heightMeters = 1.75;
    persons[1].calculateBMI();

    persons[2].name = "Charlie";
    persons[2].kilograms = 72.0;
    persons[2].heightMeters = 1.80;
    persons[2].calculateBMI();


 

    for (int i = 0; i < 3; ++i) {
        if (persons[i].BMI < 18.5) {
            persons[i].riskCategory = "Underweight";
        } else if (persons[i].BMI < 24.9) {
            persons[i].riskCategory = "Normal weight";
        } else if (persons[i].BMI < 29.9) {
            persons[i].riskCategory = "Overweight";
        } else {
            persons[i].riskCategory = "Obesity";
        }
    }


std::sort(persons, persons + 3, [](const Person& a, const Person& b) {
        return a.BMI < b.BMI; // Sort in ascending order
    });


    for (int i = 0; i < 3; ++i) {
        persons[i].Greetings();
        std::cout << "My BMI is " << persons[i].BMI << std::endl;
        std::cout << "My risk category is " << persons[i].riskCategory << std::endl;
    }

  
    
    std::cout << "Sorting people by BMI..." << std::endl;
    std::cout << "Sorted list:" << std::endl;
    for (int i = 0; i < 3; ++i) {
        std::cout << i+1 << ". " <<  persons[i].name << " - BMI: " << persons[i].BMI << std::endl;
    }


    
    return 0;
}