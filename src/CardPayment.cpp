#include "CardPayment.h"

#include "Utils.h"

CardPayment::CardPayment(double amt, const std::string& card)
    : Payment(amt), cardNumber(card) {}

std::string CardPayment::name() const { return "Card Payment"; }

bool CardPayment::validate() const { return isDigits(cardNumber, 16); }

std::string CardPayment::savedDetail() const { return mask(cardNumber); }

double CardPayment::fee() const { return amount * 0.02; } // 2% fee
