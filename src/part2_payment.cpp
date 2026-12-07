// Student Name: Ha Bao Long
// Student ID  : 25120092
// Course      : Object-Oriented Programming (25CTT2)
// Example 1   : Composition-based Payment Processing System (Strategy Pattern + Fallback)

#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
#include <utility>

// 1. Giao dien chuan (Abstract Base Class / Interface) cho cac chien luoc thanh toan
class PaymentStrategy {
public:
    virtual ~PaymentStrategy() = default;
    // Tra ve true neu giao dich thanh cong, false neu that bai (vuot han muc / loi cong)
    virtual bool pay(double amount) const = 0;
    virtual std::string getMethodName() const = 0;
};

// 2. Cac thanh phan xu ly thanh toan doc lap (Concrete Strategies)
class CreditCardStrategy : public PaymentStrategy {
private:
    std::string cardNumber;
    double creditLimit;

public:
    CreditCardStrategy(const std::string& cardNumber, double creditLimit)
        : cardNumber(cardNumber), creditLimit(creditLimit) {}

    bool pay(double amount) const override {
        if (amount <= 0.0) {
            std::cout << "[Credit Card] Loi: So tien giao dich khong hop le.\n";
            return false;
        }
        double fee = amount * 0.02; // Phi giao dich the tin dung 2%
        double total = amount + fee;
        if (total > creditLimit) {
            std::cout << "[Credit Card - " << cardNumber << "] That bai: Tong tien "
                      << total << " VND vuot han muc " << creditLimit << " VND.\n";
            return false;
        }
        std::cout << "[Credit Card - " << cardNumber << "] Thanh toan thanh cong: "
                  << total << " VND (da bao gom phi " << fee << " VND).\n";
        return true;
    }

    std::string getMethodName() const override {
        return "Credit Card";
    }
};

class DebitCardStrategy : public PaymentStrategy {
private:
    std::string cardNumber;
    double accountBalance;

public:
    DebitCardStrategy(const std::string& cardNumber, double accountBalance)
        : cardNumber(cardNumber), accountBalance(accountBalance) {}

    bool pay(double amount) const override {
        if (amount <= 0.0) {
            std::cout << "[Debit Card] Loi: So tien giao dich khong hop le.\n";
            return false;
        }
        if (amount > accountBalance) {
            std::cout << "[Debit Card - " << cardNumber << "] That bai: So du "
                      << accountBalance << " VND khong du de thanh toan "
                      << amount << " VND.\n";
            return false;
        }
        std::cout << "[Debit Card - " << cardNumber << "] Tru tien truc tiep thanh cong: "
                  << amount << " VND (Mien phi giao dich).\n";
        return true;
    }

    std::string getMethodName() const override {
        return "Debit Card";
    }
};

class QRPaymentStrategy : public PaymentStrategy {
private:
    std::string bankApp;
    bool gatewayAvailable;

public:
    explicit QRPaymentStrategy(const std::string& bankApp, bool gatewayAvailable = true)
        : bankApp(bankApp), gatewayAvailable(gatewayAvailable) {}

    bool pay(double amount) const override {
        if (amount <= 0.0) {
            std::cout << "[QR Payment] Loi: So tien giao dich khong hop le.\n";
            return false;
        }
        if (!gatewayAvailable) {
            std::cout << "[QR Payment - " << bankApp
                      << "] That bai: Cong thanh toan QR dang bao tri / mat ket noi.\n";
            return false;
        }
        std::cout << "[QR Payment - " << bankApp << "] Quet ma thanh toan thanh cong: "
                  << amount << " VND (Mien phi giao dich).\n";
        return true;
    }

    std::string getMethodName() const override {
        return "QR Payment";
    }
};

class CashStrategy : public PaymentStrategy {
private:
    double maxCodLimit;

public:
    explicit CashStrategy(double maxCodLimit = 10000000.0) : maxCodLimit(maxCodLimit) {}

    bool pay(double amount) const override {
        if (amount <= 0.0 || amount > maxCodLimit) {
            std::cout << "[Cash on Delivery] That bai: So tien " << amount
                      << " VND vuot nguong thu ho COD (" << maxCodLimit << " VND).\n";
            return false;
        }
        std::cout << "[Cash on Delivery] Xac nhan thu tien mat khi giao hang: "
                  << amount << " VND.\n";
        return true;
    }

    std::string getMethodName() const override {
        return "Cash (COD)";
    }
};

// 3. Lop dieu phoi don hang (Context) su dung Composition (HAS-A PaymentStrategy).
// Dung unique_ptr thay cho tham chieu C++ (&) vi tham chieu khong the gan lai luc run-time.
class OrderCheckout {
private:
    std::string orderId;
    double totalAmount;
    std::unique_ptr<PaymentStrategy> paymentStrategy;
    std::unique_ptr<PaymentStrategy> fallbackStrategy;

public:
    OrderCheckout(const std::string& orderId,
                  double totalAmount,
                  std::unique_ptr<PaymentStrategy> initialStrategy,
                  std::unique_ptr<PaymentStrategy> initialFallback = nullptr)
        : orderId(orderId),
          totalAmount(totalAmount),
          paymentStrategy(std::move(initialStrategy)),
          fallbackStrategy(std::move(initialFallback)) {}

    // Hoan doi chien luoc thanh toan chinh tai run-time (co kiem tra nullptr an toan)
    void setPaymentStrategy(std::unique_ptr<PaymentStrategy> newStrategy) {
        if (!newStrategy) {
            std::cout << "-> Canh bao: Khong the dat phuong thuc thanh toan rong (nullptr).\n";
            return;
        }
        std::cout << "-> Doi phuong thuc thanh toan chinh sang: "
                  << newStrategy->getMethodName() << "\n";
        paymentStrategy = std::move(newStrategy);
    }

    void setFallbackStrategy(std::unique_ptr<PaymentStrategy> newFallback) {
        if (!newFallback) {
            std::cout << "-> Da go bo phuong thuc du phong (fallback).\n";
            fallbackStrategy.reset();
            return;
        }
        std::cout << "-> Cap nhat phuong thuc du phong sang: "
                  << newFallback->getMethodName() << "\n";
        fallbackStrategy = std::move(newFallback);
    }

    // Uy quyen (Delegation) cho thanh phan xu ly va tu dong fallback khi that bai
    bool processOrderPayment() const {
        std::cout << "Dang xu ly don hang #" << orderId
                  << " (" << totalAmount << " VND)...\n";

        if (!paymentStrategy) {
            std::cout << "Loi: Chua chon phuong thuc thanh toan!\n";
            return false;
        }

        if (paymentStrategy->pay(totalAmount)) {
            return true;
        }

        if (fallbackStrategy) {
            std::cout << "-> Tu dong chuyen sang phuong thuc du phong: "
                      << fallbackStrategy->getMethodName() << "\n";
            return fallbackStrategy->pay(totalAmount);
        }

        std::cout << "Loi: Thanh toan that bai va khong co phuong thuc du phong.\n";
        return false;
    }
};

// 4. Chuong trinh chinh minh hoa cac tinh huong run-time
int main() {
    std::cout << std::fixed << std::setprecision(2);

    std::cout << "=========================================\n";
    std::cout << "Student Name : Ha Bao Long\n";
    std::cout << "Student ID   : 25120092\n";
    std::cout << "=========================================\n\n";

    // Tinh huong 1: Thanh toan thanh cong bang The tin dung (co tinh phi 2%)
    OrderCheckout order1(
        "ORD-2026-01",
        500000.0,
        std::make_unique<CreditCardStrategy>("4111-XXXX-XXXX-1234", 10000000.0)
    );
    order1.processOrderPayment();

    std::cout << "\n";

    // Tinh huong 2: The tin dung vuot han muc -> tu dong fallback sang The ghi no (Debit Card)
    OrderCheckout order2(
        "ORD-2026-02",
        5000000.0,
        std::make_unique<CreditCardStrategy>("4111-XXXX-XXXX-1234", 3000000.0),
        std::make_unique<DebitCardStrategy>("9704-XXXX-XXXX-5678", 8000000.0)
    );
    order2.processOrderPayment();

    std::cout << "\n";

    // Tinh huong 3: Cong QR mat ket noi -> tu dong fallback sang Tien mat (COD)
    OrderCheckout order3(
        "ORD-2026-03",
        750000.0,
        std::make_unique<QRPaymentStrategy>("Vietcombank Digibank", false)
    );
    order3.setFallbackStrategy(std::make_unique<CashStrategy>());
    order3.processOrderPayment();

    std::cout << "\n";

    // Tinh huong 4: Hoan doi chien luoc truc tiep tai run-time truoc khi thanh toan
    OrderCheckout order4(
        "ORD-2026-04",
        1200000.0,
        std::make_unique<CreditCardStrategy>("4111-XXXX-XXXX-1234", 10000000.0)
    );
    order4.setPaymentStrategy(std::make_unique<QRPaymentStrategy>("MoMo E-Wallet", true));
    order4.processOrderPayment();

    return 0;
}
