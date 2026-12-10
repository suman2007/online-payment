#include "UpiPayment.h"

UpiPayment::UpiPayment(double amt, const std::string& id)
    : Payment(amt), upiId(id) {}

std::string UpiPayment::name() const { return "UPI Payment"; }

std::string UpiPayment::savedDetail() const { return upiId; }

// Must look like name@bank: one '@'
bool UpiPayment::validate() const {
    std::size_t at = upiId.find('@');
    return at != std::string::npos && at > 0 &&
           at + 1 < upiId.size() && at == upiId.rfind('@');
}
