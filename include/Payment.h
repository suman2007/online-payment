#pragma once

#include <ostream>
#include <string>

// Base class. It says WHAT every payment must do, but not HOW.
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

    bool process(std::ostream& out) const;
};
