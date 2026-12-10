#pragma once

#include "Payment.h"

#include <mutex>
#include <string>

// SINGLETON: one shared log, so all threads use the same mutex.
class PaymentLog {
    std::mutex logMutex; // protects the screen and the file
    const std::string fileName = "payments.csv";

    PaymentLog() = default; // private: nobody else can create one

    // Adds one row to the file. Call only while logMutex is locked.
    bool save(const Payment& payment, bool success);

public:
    // No copies allowed, so there is only ever one.
    PaymentLog(const PaymentLog&) = delete;
    PaymentLog& operator=(const PaymentLog&) = delete;

    static PaymentLog& instance();

    // Shows the receipt and saves the payment, one thread at a time.
    void record(const Payment& payment, bool success,
                const std::string& receipt);
};
