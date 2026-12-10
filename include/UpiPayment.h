#pragma once

#include "Payment.h"

#include <string>

class UpiPayment : public Payment {
    std::string upiId;

public:
    UpiPayment(double amt, const std::string& id);

    std::string name() const;
    bool validate() const;
    std::string savedDetail() const;
    // fee() is not overridden, so the base version (0) is used.
};
