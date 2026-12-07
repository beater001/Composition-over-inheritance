// Student Name: Ha Bao Long
// Student ID  : 25120092
// Course      : Object-Oriented Programming (25CTT2)
// Part 3      : Fragile Base Class Problem & Refactoring with Composition

#include <cassert>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace {

bool approxEqual(double a, double b, double eps = 1e-6) {
    return std::fabs(a - b) < eps;
}

void reportCheck(const std::string& label,
                 double actualTotal,
                 double expectedTotal,
                 int actualCount,
                 int expectedCount) {
    bool ok = approxEqual(actualTotal, expectedTotal) && (actualCount == expectedCount);
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << label
              << " | total=" << actualTotal << " (expected " << expectedTotal << ")"
              << ", itemCount=" << actualCount << " (expected " << expectedCount << ")\n";
}

} // namespace

// ============================================================================
// 1. Thiet ke Ke thua ban dau (truoc khi toi uu lop cha)
// ============================================================================
namespace inheritance_v1 {

class Order {
protected:
    int itemCount = 0;
    double subtotal = 0.0;

public:
    virtual ~Order() = default;

    virtual void addItem(double price) {
        subtotal += price;
        itemCount += 1;
    }

    // Phien ban dau: goi down-call addItem(p) cho tung mon
    virtual void addItems(const std::vector<double>& prices) {
        for (double p : prices) {
            addItem(p);
        }
    }

    virtual double getTotal() const {
        return subtotal;
    }

    double getSubtotal() const {
        return subtotal;
    }

    int getItemCount() const {
        return itemCount;
    }
};

class CardOrder : public Order {
private:
    double feeRate;     // Ty le phi theo gia tri mon (vd: 2% = 0.02)
    double perItemFee;  // Phi co dinh tren moi mon (vd: 5.0)
    double totalFee = 0.0;

public:
    CardOrder(double rate = 0.02, double fixedPerItem = 5.0)
        : feeRate(rate), perItemFee(fixedPerItem) {}

    void addItem(double price) override {
        Order::addItem(price);
        totalFee += price * feeRate + perItemFee;
    }

    double getTotal() const override {
        return subtotal + totalFee;
    }
};

} // namespace inheritance_v1

// ============================================================================
// 2. Sau khi toi uu Order::addItems (Minh hoa Fragile Base Class Problem)
//    Lop con CardOrder KHONG doi mot dong nao, nhung hanh vi bi vo!
// ============================================================================
namespace inheritance_v2 {

class Order {
protected:
    int itemCount = 0;
    double subtotal = 0.0;

public:
    virtual ~Order() = default;

    virtual void addItem(double price) {
        subtotal += price;
        itemCount += 1;
    }

    // Toi uu noi bo o lop cha: cong don truc tiep de giam N loi goi ham ao.
    // Hop dong cua rieng Order van dung 100% (subtotal & itemCount chinh xac),
    // nhung khong con goi down-call toi addItem(p) nua.
    virtual void addItems(const std::vector<double>& prices) {
        double batchSum = 0.0;
        for (double p : prices) {
            batchSum += p;
        }
        subtotal += batchSum;
        itemCount += static_cast<int>(prices.size());
    }

    virtual double getTotal() const {
        return subtotal;
    }

    double getSubtotal() const {
        return subtotal;
    }

    int getItemCount() const {
        return itemCount;
    }
};

class CardOrder : public Order {
private:
    double feeRate;
    double perItemFee;
    double totalFee = 0.0;

public:
    CardOrder(double rate = 0.02, double fixedPerItem = 5.0)
        : feeRate(rate), perItemFee(fixedPerItem) {}

    void addItem(double price) override {
        Order::addItem(price);
        totalFee += price * feeRate + perItemFee;
    }

    double getTotal() const override {
        return subtotal + totalFee;
    }
};

} // namespace inheritance_v2

// ============================================================================
// 3. Tai cau truc bang Composition (Order HAS-A FeePolicy - Strategy Pattern)
// ============================================================================
namespace composition_refactored {

class FeePolicy {
public:
    virtual ~FeePolicy() = default;
    virtual double calcFee(double subtotal, int itemCount) const = 0;
    virtual std::string getName() const = 0;
};

class CashPolicy : public FeePolicy {
public:
    double calcFee(double /*subtotal*/, int /*itemCount*/) const override {
        return 0.0;
    }

    std::string getName() const override {
        return "CashPolicy (0% fee)";
    }
};

class CardPolicy : public FeePolicy {
private:
    double rate;
    double perItemFee;

public:
    CardPolicy(double rate = 0.02, double perItemFee = 5.0)
        : rate(rate), perItemFee(perItemFee) {}

    double calcFee(double subtotal, int itemCount) const override {
        return subtotal * rate + itemCount * perItemFee;
    }

    std::string getName() const override {
        return "CardPolicy (2% + 5.0/item)";
    }
};

class Order {
private:
    int itemCount = 0;
    double subtotal = 0.0;
    std::unique_ptr<FeePolicy> policy;

public:
    explicit Order(std::unique_ptr<FeePolicy> initialPolicy)
        : policy(std::move(initialPolicy)) {
        if (!policy) {
            std::cout << "[Warn] Policy khoi tao rong (nullptr), mac dinh dung CashPolicy.\n";
            policy = std::make_unique<CashPolicy>();
        }
    }

    void setPolicy(std::unique_ptr<FeePolicy> newPolicy) {
        if (!newPolicy) {
            std::cout << "[Warn] Bo qua setPolicy(nullptr) de giu nguyen chinh sach hien tai ("
                      << policy->getName() << ").\n";
            return;
        }
        std::cout << "-> Chuyen chinh sach thanh toan sang: " << newPolicy->getName() << "\n";
        policy = std::move(newPolicy);
    }

    void addItem(double price) {
        subtotal += price;
        itemCount += 1;
    }

    // Du dung toi uu cong don truc tiep (khong goi addItem), viec tinh phi van dung 100%
    // vi trach nhiem tinh phi da duoc tach sang FeePolicy va uy quyen tai getTotal().
    void addItems(const std::vector<double>& prices) {
        double batchSum = 0.0;
        for (double p : prices) {
            batchSum += p;
        }
        subtotal += batchSum;
        itemCount += static_cast<int>(prices.size());
    }

    double getSubtotal() const {
        return subtotal;
    }

    int getItemCount() const {
        return itemCount;
    }

    double getTotal() const {
        return subtotal + policy->calcFee(subtotal, itemCount);
    }
};

} // namespace composition_refactored

int main() {
    std::cout << std::fixed << std::setprecision(2);

    std::cout << "=========================================\n";
    std::cout << "Student Name : Ha Bao Long\n";
    std::cout << "Student ID   : 25120092\n";
    std::cout << "=========================================\n\n";

    const std::vector<double> items = {100.0, 200.0};

    std::cout << "--- [1] Inheritance v1 (truoc khi toi uu Order::addItems) ---\n";
    {
        inheritance_v1::Order baseOrder;
        baseOrder.addItems(items);
        reportCheck("v1::Order.addItems({100, 200})",
                    baseOrder.getTotal(), 300.0, baseOrder.getItemCount(), 2);

        inheritance_v1::CardOrder cardOrder(0.02, 5.0);
        cardOrder.addItems(items);
        reportCheck("v1::CardOrder.addItems({100, 200})",
                    cardOrder.getTotal(), 316.0, cardOrder.getItemCount(), 2);
        assert(approxEqual(cardOrder.getTotal(), 316.0));
        assert(cardOrder.getItemCount() == 2);
    }

    std::cout << "\n--- [2] Inheritance v2 (sau khi toi uu noi bo Order::addItems) ---\n";
    {
        inheritance_v2::Order baseOrder;
        baseOrder.addItems(items);
        reportCheck("v2::Order.addItems({100, 200}) [lop cha van dung]",
                    baseOrder.getTotal(), 300.0, baseOrder.getItemCount(), 2);

        inheritance_v2::CardOrder cardOrder(0.02, 5.0);
        cardOrder.addItems(items);
        reportCheck("v2::CardOrder.addItems({100, 200}) [LOP CON BI VO!]",
                    cardOrder.getTotal(), 316.0, cardOrder.getItemCount(), 2);
    }

    std::cout << "\n--- [3] Composition (Order HAS-A FeePolicy, giu nguyen toi uu addItems) ---\n";
    {
        composition_refactored::Order order(
            std::make_unique<composition_refactored::CardPolicy>(0.02, 5.0)
        );
        order.addItems(items);
        reportCheck("Composition Order + CardPolicy",
                    order.getTotal(), 316.0, order.getItemCount(), 2);
        assert(approxEqual(order.getTotal(), 316.0));
        assert(order.getItemCount() == 2);

        order.setPolicy(nullptr);
        reportCheck("After setPolicy(nullptr) guard",
                    order.getTotal(), 316.0, order.getItemCount(), 2);
        assert(approxEqual(order.getTotal(), 316.0));

        order.setPolicy(std::make_unique<composition_refactored::CashPolicy>());
        reportCheck("Runtime switch to CashPolicy",
                    order.getTotal(), 300.0, order.getItemCount(), 2);
        assert(approxEqual(order.getTotal(), 300.0));
        assert(order.getItemCount() == 2);
    }

    return 0;
}
