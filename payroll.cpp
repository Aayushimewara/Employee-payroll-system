#include <iostream>
#include <vector>
#include <string>
#include <iomanip> // For formatting output
using namespace std;

class Employee {
private:
    int id;
    string name;
    double hourlyRate;
    double hoursWorked;
    double grossPay;
    double taxRate; // e.g., 20% tax
    double netPay;

public:
    // Constructor
    Employee(int empId = 0, string empName = "", double rate = 0.0) {
        id = empId;
        name = empName;
        hourlyRate = rate;
        hoursWorked = 0.0;
        taxRate = 0.20; // 20% tax, adjustable
        grossPay = 0.0;
        netPay = 0.0;
    }

    // Input hours worked
    void inputHours() {
        cout << "Enter hours worked for " << name << ": ";
        cin >> hoursWorked;
        while (hoursWorked < 0) {
            cout << "Invalid hours. Enter non-negative hours: ";
            cin >> hoursWorked;
        }
    }

    // Calculate gross and net pay
    void calculatePay() {
        grossPay = hourlyRate * hoursWorked;
        netPay = grossPay * (1 - taxRate); // Deduct tax
    }

    // Display payslip
    void displayPayslip() const {
        cout << "\n--- Payslip for Employee ---\n";
        cout << "ID: " << id << endl;
        cout << "Name: " << name << endl;
        cout << fixed << setprecision(2); // 2 decimal places
        cout << "Hourly Rate: $" << hourlyRate << endl;
        cout << "Hours Worked: " << hoursWorked << endl;
        cout << "Gross Pay: $" << grossPay << endl;
        cout << "Tax Deduction (" << (taxRate * 100) << "%): $" << (grossPay * taxRate) << endl;
        cout << "Net Pay: $" << netPay << endl;
        cout << "------------------------\n";
    }

    // Getter for ID to search employees
    int getId() const { return id; }
};

class PayrollSystem {
private:
    vector<Employee> employees;

public:
    // Add new employee
    void addEmployee() {
        int id;
        string name;
        double rate;

        cout << "Enter Employee ID: ";
        cin >> id;
        cin.ignore(); // Clear newline from input buffer
        cout << "Enter Employee Name: ";
        getline(cin, name);
        cout << "Enter Hourly Rate: $";
        cin >> rate;
        while (rate < 0) {
            cout << "Invalid rate. Enter non-negative rate: $";
            cin >> rate;
        }

        employees.push_back(Employee(id, name, rate));
        cout << "Employee added successfully!\n";
    }

    // Calculate payroll for an employee by ID
    void calculatePayroll() {
        int id;
        cout << "Enter Employee ID to calculate payroll: ";
        cin >> id;

        for (auto& emp : employees) {
            if (emp.getId() == id) {
                emp.inputHours();
                emp.calculatePay();
                cout << "Payroll calculated successfully!\n";
                return;
            }
        }
        cout << "Employee ID not found!\n";
    }

    // Display payslip for an employee by ID
    void displayPayslip() {
        int id;
        cout << "Enter Employee ID to display payslip: ";
        cin >> id;

        for (const auto& emp : employees) {
            if (emp.getId() == id) {
                emp.displayPayslip();
                return;
            }
        }
        cout << "Employee ID not found!\n";
    }

    // Display menu
    void showMenu() {
        cout << "\n=== Employee Payroll System ===\n";
        cout << "1. Add Employee\n";
        cout << "2. Calculate Payroll\n";
        cout << "3. Display Payslip\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
    }
};

int main() {
    PayrollSystem payroll;
    int choice;

    do {
        payroll.showMenu();
        cin >> choice;

        switch (choice) {
        case 1:
            payroll.addEmployee();
            break;
        case 2:
            payroll.calculatePayroll();
            break;
        case 3:
            payroll.displayPayslip();
            break;
        case 4:
            cout << "Exiting program...\n";
            break;
        default:
            cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 4);

    return 0;
}