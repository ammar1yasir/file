#ifndef ELECTRONICS_H
#define ELECTRONICS_H

#include "IInventoryItem.h"

class Electronics : public IInventoryItem {
private:
    std::string brand;
    std::string modelNumber;
    int warrantyMonths;     // 0 = no warranty
    bool hasDiscount;
    double discountPercent; // e.g. 10.0 = 10%

public:
    Electronics(const std::string& itemId, const std::string& itemName,
                int itemQty, double itemPrice, double itemCost,
                const std::string& itemLoc, const std::string& brand,
                const std::string& modelNum, int warranty)
        : IInventoryItem(itemId, itemName, itemQty, itemPrice, itemCost, itemLoc),
          brand(brand), modelNumber(modelNum), warrantyMonths(warranty),
          hasDiscount(false), discountPercent(0.0) {}

    ~Electronics() override {}

    // Getters / Setters
    std::string getBrand()        const { return brand; }
    std::string getModelNumber()  const { return modelNumber; }
    int         getWarranty()     const { return warrantyMonths; }
    double      getDiscountPct()  const { return discountPercent; }

    void applyDiscount(double pct) {
        if (pct > 0.0 && pct <= 100.0) {
            discountPercent = pct;
            hasDiscount     = true;
        }
    }
    void removeDiscount() {
        hasDiscount     = false;
        discountPercent = 0.0;
    }

    double getEffectivePrice() const {
        if (hasDiscount)
            return price * (1.0 - discountPercent / 100.0);
        return price;
    }

    // Overrides
    void display() const override {
        std::cout << std::left
                  << std::setw(8)  << id
                  << std::setw(22) << (name.length() > 20 ? name.substr(0, 17) + "..." : name)
                  << std::setw(14) << "Electronics"
                  << std::setw(7)  << quantity
                  << std::setw(10) << std::fixed << std::setprecision(2) << price
                  << std::setw(16) << (location.length() > 14 ? location.substr(0, 13) + "..." : location)
                  << brand << " | Model: " << modelNumber
                  << " | Warranty: " << warrantyMonths << "mo";
        if (hasDiscount)
            std::cout << " [SALE " << discountPercent << "% OFF]";
        std::cout << "\n";
    }

    std::string getCategory() const override { return "Electronics"; }

    double calculateTotalValue() const override { return quantity * price; }

    double calculateProfit() const override { return quantity * (price - costPrice); }

    bool isOnDiscount() const override { return hasDiscount; }

    std::string getDetailsAsString() const override {
        // Electronics;ID;Name;Qty;Price;Cost;Location;Brand;Model;Warranty;HasDiscount;DiscountPct
        return "Electronics;" + id + ";" + name + ";" +
               std::to_string(quantity) + ";" + std::to_string(price) + ";" +
               std::to_string(costPrice) + ";" + location + ";" +
               brand + ";" + modelNumber + ";" + std::to_string(warrantyMonths) + ";" +
               (hasDiscount ? "1" : "0") + ";" + std::to_string(discountPercent);
    }
};

#endif // ELECTRONICS_H
