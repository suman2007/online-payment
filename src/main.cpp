// Online payment system: virtual methods and overriding.

#include "CardPayment.h"
#include "NetBankingPayment.h"
#include "PaymentService.h"
#include "UpiPayment.h"
#include "Utils.h"

#include <iomanip>
#include <iostream>
#include <memory>
#include <string>

// Menu. Creates the chosen object through a base class pointer.
int main() {
    std::cout << std::fixed << std::setprecision(2);

    while (true) {
        std::cout << "\n===== ONLINE PAYMENT SYSTEM =====\n"
                  << "1. Card\n2. UPI\n3. Net Banking\n"
                  << "4. Multithreading demo\n5. Exit\n";

        int choice;
        if (!readNumber("Choose an option: ", choice) || choice == 5) break;
        if (choice < 1 || choice > 5) {
            std::cout << "Invalid option.\n";
            continue;
        }
        if (choice == 4) {
            runDemo();
            continue;
        }

        double amount;
        if (!readNumber("Enter amount: Rs. ", amount)) break;
        if (amount <= 0) {
            std::cout << "Amount must be more than 0.\n";
            continue;
        }

        std::string detail;
        std::unique_ptr<Payment> payment; // base class pointer

        if (choice == 1) {
            std::cout << "Enter a made-up 16-digit card number (no spaces): ";
            std::cin >> detail;
            payment = std::make_unique<CardPayment>(amount, detail);
        } else if (choice == 2) {
            std::cout << "Enter UPI ID (example: name@bank): ";
            std::cin >> detail;
            payment = std::make_unique<UpiPayment>(amount, detail);
        } else {
            std::cout << "Enter a made-up 10-digit account number: ";
            std::cin >> detail;
            payment = std::make_unique<NetBankingPayment>(amount, detail);
        }

        makePayment(*payment);
    }

    std::cout << "\nThank you!\n";
}
