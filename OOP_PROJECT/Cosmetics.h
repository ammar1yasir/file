#ifndef COSMETICS_H
#define COSMETICS_H

#include "IInventoryItem.h"

class Cosmetics : public IInventoryItem {
private:
    std::string brand;
    std::string shade;       // e.g. "Rose Gold", "N/A" for skincare
    std::string expiryDate;  // "YYYY-MM-DD" or "N/A"
    bool        isCrueltyFree;
    bool        hasDiscount;
    double      discountPct;

public:
    Cosmetics(const std::string& itemId, const std::string& itemName,
              int itemQty, double itemPrice, double itemCost,
              const std::string& itemLoc, const std::string& brand,
              const std::string& shade, const std::string& expiry,
              bool crueltyFree)
        : IInventoryItem(itemId, itemName, itemQty, itemPrice, itemCost, itemLoc),
          brand(brand), shade(shade), expiryDate(expiry),
          isCrueltyFree(crueltyFree), hasDiscount(false), discountPct(0.0) {}

    ~Cosmetics() override {}

    // Getters / Setters
    std::string getBrand()       const { return brand; }
    std::string getShade()       const { return shade; }
    std::string getExpiryDate()  const { return expiryDate; }
    bool        getIsCrueltyFree()const { return isCrueltyFree; }
    double      getDiscountPct() const { return discountPct; }

    void setExpiryDate(const std::string& d) { expiryDate = d; }
    void setShade(const std::string& s)      { shade = s; }

    void applyDiscount(double pct) {
        if (pct > 0.0 && pct <= 100.0) {
            discountPct  = pct;
            hasDiscount  = true;
        }
    }
    void removeDiscount() {
        hasDiscount = false;
        discountPct = 0.0;
    }

    // Overrides
    void display() const override {
        std::cout << std::left
                  << std::setw(8)  << id
                  << std::setw(22) << (name.length() > 20 ? name.substr(0, 17) + "..." : name)
                  << std::setw(14) << "Cosmetics"
                  << std::setw(7)  << quantity
                  << std::setw(10) << std::fixed << std::setprecision(2) << price
                  << std::setw(16) << (location.length() > 14 ? location.substr(0, 13) + "..." : location)
                  << brand << " | Shade: " << shade << " | Exp: " << expiryDate;
        if (isCrueltyFree) std::cout << " [Cruelty-Free]";
        if (hasDiscount)   std::cout << " [SALE " << discountPct << "% OFF]";
        std::cout << "\n";
    }

    std::string getCategory() const override { return "Cosmetics"; }

    double calculateTotalValue() const override { return quantity * price; }

    double calculateProfit() const override { return quantity * (price - costPrice); }

    bool isOnDiscount() const override { return hasDiscount; }

    std::string getDetailsAsString() const override {
        // Cosmetics;ID;Name;Qty;Price;Cost;Location;Brand;Shade;Expiry;CrueltyFree;HasDiscount;DiscountPct
        return "Cosmetics;" + id + ";" + name + ";" +
               std::to_string(quantity) + ";" + std::to_string(price) + ";" +
               std::to_string(costPrice) + ";" + location + ";" +
               brand + ";" + shade + ";" + expiryDate + ";" +
               (isCrueltyFree ? "1" : "0") + ";" +
               (hasDiscount ? "1" : "0") + ";" +
               std::to_string(discountPct);
    }
};

#endif // COSMETICS_H
