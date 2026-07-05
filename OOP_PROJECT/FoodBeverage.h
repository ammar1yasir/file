#ifndef FOODBEVERAGE_H
#define FOODBEVERAGE_H

#include "IInventoryItem.h"

class FoodBeverage : public IInventoryItem {
private:
    std::string supplier;
    std::string expiryDate;   // "YYYY-MM-DD" or "N/A"
    bool        isRefrigerated;
    bool        isHalal;
    bool        nearExpiry;   // manually flagged by store manager

public:
    FoodBeverage(const std::string& itemId, const std::string& itemName,
                 int itemQty, double itemPrice, double itemCost,
                 const std::string& itemLoc, const std::string& supplier,
                 const std::string& expiry, bool refrigerated, bool halal)
        : IInventoryItem(itemId, itemName, itemQty, itemPrice, itemCost, itemLoc),
          supplier(supplier), expiryDate(expiry),
          isRefrigerated(refrigerated), isHalal(halal),
          nearExpiry(false) {}

    ~FoodBeverage() override {}

    // Getters / Setters
    std::string getSupplier()       const { return supplier; }
    std::string getExpiryDate()     const { return expiryDate; }
    bool        getIsRefrigerated() const { return isRefrigerated; }
    bool        getIsHalal()        const { return isHalal; }
    bool        getNearExpiry()     const { return nearExpiry; }

    void setExpiryDate(const std::string& d)  { expiryDate = d; }
    void setIsRefrigerated(bool r)             { isRefrigerated = r; }
    void flagNearExpiry(bool flag)             { nearExpiry = flag; }

    // Overrides
    void display() const override {
        std::cout << std::left
                  << std::setw(8)  << id
                  << std::setw(22) << (name.length() > 20 ? name.substr(0, 17) + "..." : name)
                  << std::setw(14) << "Food/Beverage"
                  << std::setw(7)  << quantity
                  << std::setw(10) << std::fixed << std::setprecision(2) << price
                  << std::setw(16) << (location.length() > 14 ? location.substr(0, 13) + "..." : location)
                  << "Supplier: " << supplier << " | Exp: " << expiryDate;
        if (isRefrigerated) std::cout << " [REFRIGERATED]";
        if (isHalal)        std::cout << " [HALAL]";
        if (nearExpiry)     std::cout << " [NEAR EXPIRY]";
        std::cout << "\n";
    }

    std::string getCategory() const override { return "Food/Beverage"; }

    double calculateTotalValue() const override { return quantity * price; }

    double calculateProfit() const override { return quantity * (price - costPrice); }

    std::string getDetailsAsString() const override {
        // FoodBeverage;ID;Name;Qty;Price;Cost;Location;Supplier;Expiry;Refrigerated;Halal
        return "FoodBeverage;" + id + ";" + name + ";" +
               std::to_string(quantity) + ";" + std::to_string(price) + ";" +
               std::to_string(costPrice) + ";" + location + ";" +
               supplier + ";" + expiryDate + ";" +
               (isRefrigerated ? "1" : "0") + ";" +
               (isHalal ? "1" : "0");
    }
};

#endif // FOODBEVERAGE_H
