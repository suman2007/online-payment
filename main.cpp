// Online payment system: virtual methods and overriding.

#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

// STEP 1: Base class. It says WHAT every payment must do, but not HOW.
class Payment {
protected:
    double amount; // protected: derived classes can use it

public:
    explicit Payment(double amt) : amount(amt) {}

    // Virtual destructor: deleting through a Payment pointer also
    // runs the derived class's destructor.
    virtual ~Payment() = default;

    // Pure virtual (= 0)
    virtual std::string name() const = 0;
    virtual bool validate() const = 0;
    virtual std::string savedDetail() const = 0;

    double getAmount() const { return amount; }

    // Virtual with a default: a derived class MAY override this.
    virtual double fee() const { return 0.0; }

    bool process(std::ostream& out) const {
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
};


bool isDigits(const std::string& text, std::size_t length) {
    return text.size() == length &&
           text.find_first_not_of("0123456789") == std::string::npos;
}


std::string mask(const std::string& text) {
    if (text.size() <= 4) return std::string(text.size(), '*');
    return std::string(text.size() - 4, '*') + text.substr(text.size() - 4);
}

// STEP 2: Derived classes. Each one overrides the virtual methods.
class CardPayment : public Payment {
    std::string cardNumber;

public:
    CardPayment(double amt, const std::string& card)
        : Payment(amt), cardNumber(card) {}

    std::string name() const { return "Card Payment"; }
    bool validate() const { return isDigits(cardNumber, 16); }
    std::string savedDetail() const { return mask(cardNumber); }
    double fee() const { return amount * 0.02; } // 2% fee
};

class UpiPayment : public Payment {
    std::string upiId;

public:
    UpiPayment(double amt, const std::string& id) : Payment(amt), upiId(id) {}

    std::string name() const { return "UPI Payment"; }
    std::string savedDetail() const { return upiId; }

    // Must look like name@bank: one '@'
    bool validate() const {
        std::size_t at = upiId.find('@');
        return at != std::string::npos && at > 0 &&
               at + 1 < upiId.size() && at == upiId.rfind('@');
    }
};

class NetBankingPayment : public Payment {
    std::string accountNumber;

public:
    NetBankingPayment(double amt, const std::string& account)
        : Payment(amt), accountNumber(account) {}

    std::string name() const { return "Net Banking"; }
    bool validate() const { return isDigits(accountNumber, 10); }
    std::string savedDetail() const { return mask(accountNumber); }
    double fee() const { return 10.0; } // flat fee
};

// Puts text in quotes so commas or quotes in it do not break the CSV row.
std::string csvQuote(const std::string& text) {
    std::string result = "\"";
    for (char c : text) {
        if (c == '"') result += '"'; // a quote is written twice
        result += c;
    }
    return result + "\"";
}

// SINGLETON: one shared log, so all threads use the same mutex.
class PaymentLog {
    std::mutex logMutex; // protects the screen and the file
    const std::string fileName = "payments.csv";

    PaymentLog() = default; // private: nobody else can create one

    // Adds one row to the file. Call only while logMutex is locked.
    bool save(const Payment& payment, bool success) {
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

public:
    // No copies allowed, so there is only ever one.
    PaymentLog(const PaymentLog&) = delete;
    PaymentLog& operator=(const PaymentLog&) = delete;

    // Created on first use. Since C++11 this is thread-safe.
    static PaymentLog& instance() {
        static PaymentLog log;
        return log;
    }

    // Shows the receipt and saves the payment, one thread at a time.
    void record(const Payment& payment, bool success,
                const std::string& receipt) {
        std::lock_guard<std::mutex> lock(logMutex);

        std::cout << receipt;
        if (save(payment, success)) {
            std::cout << "Saved to " << fileName << ".\n";
        } else {
            std::cerr << "Could not save to " << fileName << ".\n";
        }
    } // the lock is released automatically here
};

// STEP 3: Polymorphism. This function knows only about Payment,
void makePayment(const Payment& payment) {
    std::ostringstream receipt; // each thread has its own
    receipt << std::fixed << std::setprecision(2);

    bool success = payment.process(receipt); // slow part: no lock held
    PaymentLog::instance().record(payment, success, receipt.str());
}

// MULTITHREADING: several customers pay at the same time.
void runDemo() {
    std::vector<std::unique_ptr<Payment>> payments;
    payments.push_back(std::make_unique<CardPayment>(1000, "1234567812345678"));
    payments.push_back(std::make_unique<UpiPayment>(500, "asha@bank"));
    payments.push_back(std::make_unique<NetBankingPayment>(2000, "1234567890"));
    payments.push_back(std::make_unique<UpiPayment>(750, "ravi@bank"));
    payments.push_back(std::make_unique<CardPayment>(300, "123")); // invalid

    auto start = std::chrono::steady_clock::now();

    std::vector<std::thread> threads; // one thread per customer
    for (const auto& payment : payments) {
        threads.emplace_back([&payment] { makePayment(*payment); });
    }
    for (auto& thread : threads) thread.join(); // wait for all to finish

    std::chrono::duration<double> time = std::chrono::steady_clock::now() - start;
    std::cout << "\n" << payments.size() << " payments finished in "
              << time.count() << " seconds.\n";
}

// Reads a number; asks again on bad input. Returns false at end of input.
template <typename T>
bool readNumber(const std::string& prompt, T& value) {
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) return true;
        if (std::cin.eof()) return false;
        std::cout << "Please enter a number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

// STEP 4: Menu. Create the chosen object through a base class pointer.
int main() {
    std::cout << std::fixed << std::setprecision(2);

    while (true) {
        std::cout << "\n===== ONLINE PAYMENT SYSTEM =====\n"
                  << "1. Card\n2. UPI\n3. Net Banking\n"
                  << "4. Multithreading demo\n5. Exit\n";

        int choice;
        if (!readNumber("Choose an option: ", choice) || choice == 5) break;
        if (choice < 1 || choice > 5) {
            std::cout << "Invalid option.\n";
            continue;
        }
        if (choice == 4) {
            runDemo();
            continue;
        }

        double amount;
        if (!readNumber("Enter amount: Rs. ", amount)) break;
        if (amount <= 0) {
            std::cout << "Amount must be more than 0.\n";
            continue;
        }

        std::string detail;
        std::unique_ptr<Payment> payment; // base class pointer

        if (choice == 1) {
            std::cout << "Enter a made-up 16-digit card number (no spaces): ";
            std::cin >> detail;
            payment = std::make_unique<CardPayment>(amount, detail);
        } else if (choice == 2) {
            std::cout << "Enter UPI ID (example: name@bank): ";
            std::cin >> detail;
            payment = std::make_unique<UpiPayment>(amount, detail);
        } else {
            std::cout << "Enter a made-up 10-digit account number: ";
            std::cin >> detail;
            payment = std::make_unique<NetBankingPayment>(amount, detail);
        }

        makePayment(*payment);
    }

    std::cout << "\nThank you!\n";
}
