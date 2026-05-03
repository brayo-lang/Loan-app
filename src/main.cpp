#include "../include/LoanApplication.h"
#include "../include/LoanCalculator.h"
#include "../include/PaymentProcessor.h"
#include "../include/Utility.h"
#include <iostream>
#include <vector>

class LoanApplicationSystem {
private:
    std::vector<LoanApplication> applications;
    LoanCalculator calculator;
    PaymentProcessor paymentProcessor;
    
public:
    LoanApplicationSystem() {}
    
    void displayMainMenu() {
        Utility::clearScreen();
        Utility::displayHeader("LOAN APPLICATION MANAGEMENT SYSTEM");
        std::cout << "\n1. Create New Loan Application\n";
        std::cout << "2. Calculate Loan EMI\n";
        std::cout << "3. Check Loan Eligibility\n";
        std::cout << "4. Process Application Fee\n";
        std::cout << "5. View Application Status\n";
        std::cout << "6. Exit\n";
        std::cout << "\nEnter your choice (1-6): ";
    }
    
    void createNewApplication() {
        Utility::clearScreen();
        Utility::displayHeader("CREATE NEW LOAN APPLICATION");
        
        LoanApplication app;
        Applicant applicant;
        LoanDetails loanDetails;
        
        // Get applicant information
        std::cout << "\n--- Applicant Information ---\n";
        applicant.name = Utility::getInput("Full Name: ");
        applicant.email = Utility::getInput("Email: ");
        
        while (!Utility::isValidEmail(applicant.email)) {
            applicant.email = Utility::getInput("Invalid email. Please enter a valid email: ");
        }
        
        applicant.phone = Utility::getInput("Phone Number: ");
        while (!Utility::isValidPhone(applicant.phone)) {
            applicant.phone = Utility::getInput("Invalid phone. Please enter a valid phone number: ");
        }
        
        applicant.monthlyIncome = Utility::getDoubleInput("Monthly Income ($): ");
        applicant.creditScore = Utility::getDoubleInput("Credit Score (0-1000): ");
        
        app.setApplicantInfo(applicant);
        
        // Get loan details
        std::cout << "\n--- Loan Details ---\n";
        loanDetails.loanType = Utility::getInput("Loan Type (Personal/Home/Auto/Business): ");
        loanDetails.principal = Utility::getDoubleInput("Loan Amount ($): ");
        loanDetails.interestRate = Utility::getDoubleInput("Annual Interest Rate (%): ");
        loanDetails.tenure = Utility::getIntInput("Loan Tenure (months): ");
        
        app.setLoanDetails(loanDetails);
        
        // Validate application
        if (!app.validateApplicant() || !app.validateLoanDetails()) {
            std::cout << "\n✗ Invalid application data. Application cannot be created.\n";
            Utility::pressAnyKeyToContinue();
            return;
        }
        
        // Check eligibility
        if (!calculator.checkEligibility(applicant.monthlyIncome, loanDetails.principal, applicant.creditScore)) {
            std::cout << "\n✗ Applicant does not meet eligibility criteria.\n";
            std::cout << "Minimum Credit Score: 300\n";
            std::cout << "Maximum Loan: $" << calculator.getMaxLoanAmount(applicant.monthlyIncome) << "\n";
            Utility::pressAnyKeyToContinue();
            return;
        }
        
        applications.push_back(app);
        
        std::cout << "\n✓ Application created successfully!\n";
        std::cout << "Application ID: " << app.getApplicationId() << "\n";
        app.displayApplicationSummary();
        
        Utility::pressAnyKeyToContinue();
    }
    
    void calculateEMI() {
        Utility::clearScreen();
        Utility::displayHeader("LOAN EMI CALCULATOR");
        
        double principal = Utility::getDoubleInput("Loan Amount ($): ");
        double rate = Utility::getDoubleInput("Annual Interest Rate (%): ");
        int months = Utility::getIntInput("Loan Tenure (months): ");
        
        double emi = calculator.calculateEMI(principal, rate, months);
        double totalInterest = calculator.calculateTotalInterest(principal, rate, months);
        double totalAmount = calculator.calculateTotalAmount(principal, rate, months);
        
        std::cout << "\n";
        Utility::displayHeader("EMI CALCULATION RESULTS");
        std::cout << "Principal Amount: $" << principal << "\n";
        std::cout << "Annual Interest Rate: " << rate << "%\n";
        std::cout << "Loan Tenure: " << months << " months\n";
        std::cout << "\nMonthly EMI: $" << emi << "\n";
        std::cout << "Total Interest: $" << totalInterest << "\n";
        std::cout << "Total Amount Payable: $" << totalAmount << "\n";
        
        Utility::pressAnyKeyToContinue();
    }
    
    void checkEligibility() {
        Utility::clearScreen();
        Utility::displayHeader("CHECK LOAN ELIGIBILITY");
        
        double monthlyIncome = Utility::getDoubleInput("Monthly Income ($): ");
        double creditScore = Utility::getDoubleInput("Credit Score (0-1000): ");
        double loanAmount = Utility::getDoubleInput("Requested Loan Amount ($): ");
        
        bool eligible = calculator.checkEligibility(monthlyIncome, loanAmount, creditScore);
        double maxLoan = calculator.getMaxLoanAmount(monthlyIncome);
        
        std::cout << "\n";
        Utility::displayHeader("ELIGIBILITY RESULT");
        
        if (eligible) {
            std::cout << "✓ You are ELIGIBLE for the loan!\n";
            std::cout << "Maximum Loan Amount: $" << maxLoan << "\n";
        } else {
            std::cout << "✗ You are NOT eligible at this moment.\n";
            std::cout << "Reason(s):\n";
            if (creditScore < 300) {
                std::cout << "- Credit score is below minimum (300)\n";
            }
            if (loanAmount > maxLoan) {
                std::cout << "- Requested amount exceeds maximum ($" << maxLoan << ")\n";
            }
        }
        
        Utility::pressAnyKeyToContinue();
    }
    
    void processApplicationFee() {
        Utility::clearScreen();
        Utility::displayHeader("PROCESS APPLICATION FEE");
        
        if (applications.empty()) {
            std::cout << "No applications available.\n";
            Utility::pressAnyKeyToContinue();
            return;
        }
        
        std::cout << "\nAvailable Applications:\n";
        for (size_t i = 0; i < applications.size(); i++) {
            std::cout << i + 1 << ". " << applications[i].getApplicationId() << " - " 
                      << applications[i].getStatus() << "\n";
        }
        
        int choice = Utility::getIntInput("\nSelect application (number): ");
        
        if (choice < 1 || choice > (int)applications.size()) {
            std::cout << "Invalid selection.\n";
            Utility::pressAnyKeyToContinue();
            return;
        }
        
        LoanApplication& app = applications[choice - 1];
        double appFee = calculator.calculateApplicationFee(app.getLoanDetails().principal);
        
        bool paymentSuccess = paymentProcessor.processApplicationFeePayment(
            app.getApplicationId(), 
            appFee
        );
        
        if (paymentSuccess) {
            app.markFeesPaid();
            app.setStatus("In Review");
            std::cout << "\nApplication status updated to: In Review\n";
        }
        
        Utility::pressAnyKeyToContinue();
    }
    
    void viewApplicationStatus() {
        Utility::clearScreen();
        Utility::displayHeader("VIEW APPLICATION STATUS");
        
        if (applications.empty()) {
            std::cout << "No applications to display.\n";
            Utility::pressAnyKeyToContinue();
            return;
        }
        
        for (size_t i = 0; i < applications.size(); i++) {
            applications[i].displayApplicationSummary();
        }
        
        Utility::pressAnyKeyToContinue();
    }
    
    void run() {
        while (true) {
            displayMainMenu();
            std::string choice = Utility::getInput("");
            
            if (choice == "1") {
                createNewApplication();
            } else if (choice == "2") {
                calculateEMI();
            } else if (choice == "3") {
                checkEligibility();
            } else if (choice == "4") {
                processApplicationFee();
            } else if (choice == "5") {
                viewApplicationStatus();
            } else if (choice == "6") {
                std::cout << "\nThank you for using Loan Application System. Goodbye!\n";
                break;
            } else {
                std::cout << "Invalid choice. Please try again.\n";
                Utility::pressAnyKeyToContinue();
            }
        }
    }
};

int main() {
    LoanApplicationSystem system;
    system.run();
    return 0;
}
