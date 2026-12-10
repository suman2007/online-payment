#include "NetBankingPayment.h"

#include "Utils.h"

NetBankingPayment::NetBankingPayment(double amt, const std::string& account)
    : Payment(amt), accountNumber(account) {}

std::string NetBankingPayment::name() const { return "Net Banking"; }

bool NetBankingPayment::validate() const { return isDigits(accountNumber, 10); }

std::string NetBankingPayment::savedDetail() const { return mask(accountNumber); }

double NetBankingPayment::fee() const { return 10.0; } // flat fee
