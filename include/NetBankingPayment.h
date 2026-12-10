#pragma once

#include "Payment.h"

#include <string>

class NetBankingPayment : public Payment {
    std::string accountNumber;

public:
    NetBankingPayment(double amt, const std::string& account);

    std::string name() const;
    bool validate() const;
    std::string savedDetail() const;
    double fee() const;
};
