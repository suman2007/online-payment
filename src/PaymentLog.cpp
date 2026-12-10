#include "PaymentLog.h"

#include "Utils.h"

#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>

// Created on first use. Since C++11 this is thread-safe.
PaymentLog& PaymentLog::instance() {
    static PaymentLog log;
    return log;
}

bool PaymentLog::save(const Payment& payment, bool success) {
    std::ofstream file(fileName, std::ios::app); // app = add to the end
    if (!file) return false;

    file.seekp(0, std::ios::end);
    if (file.tellp() == 0) { // new file: write the column names first
        file << "Date,Type,Detail,Amount,Fee,Total,Status\n";
    }

    std::time_t now = std::time(nullptr);
    file << std::fixed << std::setprecision(2)
         << std::put_time(std::localtime(&now), "%Y-%m-%d %H:%M:%S") << ','
         << payment.name() << ','
         << csvQuote(payment.savedDetail()) << ','
         << payment.getAmount() << ','
         << payment.fee() << ','
         << payment.getAmount() + payment.fee() << ','
         << (success ? "SUCCESS" : "FAILED") << '\n';

    file.close(); // writes everything to disk
    return !file.fail();
}

void PaymentLog::record(const Payment& payment, bool success,
                        const std::string& receipt) {
    std::lock_guard<std::mutex> lock(logMutex);

    std::cout << receipt;
    if (save(payment, success)) {
        std::cout << "Saved to " << fileName << ".\n";
    } else {
        std::cerr << "Could not save to " << fileName << ".\n";
    }
} // the lock is released automatically here
