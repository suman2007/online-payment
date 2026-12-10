#include "PaymentService.h"

#include "CardPayment.h"
#include "NetBankingPayment.h"
#include "PaymentLog.h"
#include "UpiPayment.h"

#include <chrono>
#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <thread>
#include <vector>

// STEP 3: Polymorphism. This function knows only about Payment,
void makePayment(const Payment& payment) {
    std::ostringstream receipt; // each thread has its own
    receipt << std::fixed << std::setprecision(2);

    bool success = payment.process(receipt); // slow part: no lock held
    PaymentLog::instance().record(payment, success, receipt.str());
}

// MULTITHREADING: several customers pay at the same time.
void runDemo() {
    std::vector<std::unique_ptr<Payment>> payments;
    payments.push_back(std::make_unique<CardPayment>(1000, "1234567812345678"));
    payments.push_back(std::make_unique<UpiPayment>(500, "asha@bank"));
    payments.push_back(std::make_unique<NetBankingPayment>(2000, "1234567890"));
    payments.push_back(std::make_unique<UpiPayment>(750, "ravi@bank"));
    payments.push_back(std::make_unique<CardPayment>(300, "123")); // invalid

    auto start = std::chrono::steady_clock::now();

    std::vector<std::thread> threads; // one thread per customer
    for (const auto& payment : payments) {
        threads.emplace_back([&payment] { makePayment(*payment); });
    }
    for (auto& thread : threads) thread.join(); // wait for all to finish

    std::chrono::duration<double> time = std::chrono::steady_clock::now() - start;
    std::cout << "\n" << payments.size() << " payments finished in "
              << time.count() << " seconds.\n";
}
