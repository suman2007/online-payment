#pragma once

#include "Payment.h"

// Processes and records one payment. Safe to call from many threads.
void makePayment(const Payment& payment);

// MULTITHREADING: several customers pay at the same time.
void runDemo();
