#pragma once

#include "Payment.h"

#include <string>

class CardPayment : public Payment {
    std::string cardNumber;

public:
    CardPayment(double amt, const std::string& card);

    std::string name() const;
    bool validate() const;
    std::string savedDetail() const;
    double fee() const;
};
