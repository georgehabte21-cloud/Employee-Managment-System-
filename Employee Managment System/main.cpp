#include <iostream>  // Include the input-output stream library
#include <fstream>   // Include the file stream library for file handling
using namespace std;


struct Employee {
    int id;
    char name[50];
    float salary;
    float tax;
    float netSalary;
};

// Function to calculate net salary after tax deduction
void calculateNetSalary(Employee &emp) {
    if (emp.salary > 5000) {
        emp.tax = emp.salary * 0.10; // 10% tax if salary > $5000
    } else {
        emp.tax = emp.salary * 0.05; // 5% tax if salary <= $5000
    }
    emp.netSalary = emp.salary - emp.tax; // Calculate net salary after tax
}

// Function to add employees
void addEmployees(Employee employees[], int &n) {
    cout << "Enter number of employees: ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        cout<<"enter Id"<<endl;
        cin >> employees[i].id; // Input employee ID
        cin.ignore();
         cout << "Enter Name"<<endl;
        cin.getline(employees[i].name, 50);// Input employee name
         cout << "Enter salary"<<endl;
        cin >> employees[i].salary;      // Input employee salary

        calculateNetSalary(employees[i]); // Calculate net salary for the employee
    }
}

// Function to display employees
void displayEmployees(Employee employees[], int n) {
    for (int i = 0; i < n; i++) {
        cout << "ID: " << employees[i].id << ", Name: " << employees[i].name
             << ", Salary: " << employees[i].salary << ", Tax: " << employees[i].tax
             << ", Net Salary: " << employees[i].netSalary << endl; // Display employee details
    }
}

// Function to sort employees by net salary in descending order
void sortEmployees(Employee employees[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (employees[i].netSalary < employees[j].netSalary) { // Compare net salaries
                swap(employees[i], employees[j]); // Swap employees if net salary is less
            }
        }
    }
}

// Function to save employees to a file
void saveToFile(Employee employees[], int n) {
    ofstream file("employees.txt"); // Open the file for writing
    for (int i = 0; i < n; i++) {
        file << employees[i].id << " " << employees[i].name << " "
             << employees[i].salary << " " << employees[i].tax << " "
             << employees[i].netSalary << endl;
    }
    file.close(); // Close the file
    cout << "Saved to file.\n"; // Notify the user that records are saved
}

// Function to load employees from a file
void loadFromFile(Employee employees[], int &n) {
    ifstream file("employees.txt"); // Open the file for reading
    n = 0; // Reset the number of employees to 0
    while (file >> employees[n].id) { // Read employee ID from the file
        file.ignore(); // Ignore the space after the ID
        file.getline(employees[n].name, 50); // Read employee name
        file >> employees[n].salary >> employees[n].tax >> employees[n].netSalary; // Read salary, tax, and net salary
        n++;
    file.close();
    cout << "Loaded from file.\n"; // Notify the user that records are loaded
}
}
// Main function
int main() {  int  choice;
    Employee employees[100]; // Array to store up to 100 employees
    int n = 0; // Variable to store the number of employees
    do {   int choice;
        // Display the main menu
        cout << "\n1. Add Employees\n2. Display Employees\n3. Sort Employees\n4. Save to File\n5. Load from File\n6. Exit\nEnter choice: ";
        cin >> choice; // Input the user's choice

        // Perform operations based on the user's choice
        switch (choice) {
            case 1:
                addEmployees(employees, n);
                break;
            case 2:
                displayEmployees(employees, n);
                break;
            case 3:
                sortEmployees(employees, n);
                displayEmployees(employees, n);
                break;
            case 4:
                saveToFile(employees, n);
                break;
            case 5:
                loadFromFile(employees, n);
                break;
            case 6:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 6); // Repeat until the user chooses to exit

    return 0; // End of the program
}

