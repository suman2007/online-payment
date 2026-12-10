#include "Payment.h"

#include <chrono>
#include <thread>

bool Payment::process(std::ostream& out) const {
    out << "\n--- " << name() << " ---\n";
    if (!validate()) {
        out << "Payment FAILED: invalid details.\n";
        return false;
    }

    // Pretend to wait for the bank.
    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    out << "Amount : Rs. " << amount << '\n'
        << "Fee    : Rs. " << fee() << '\n'
        << "Total  : Rs. " << amount + fee() << '\n'
        << "Payment SUCCESSFUL.\n";
    return true;
}
