#ifndef CLOTHING_H
#define CLOTHING_H

#include "IInventoryItem.h"

class Clothing : public IInventoryItem {
private:
    std::string brand;
    std::string size;    // e.g. "S", "M", "L", "XL", "32x30"
    std::string color;
    std::string material;
    bool        onSale;
    double      salePrice;

public:
    Clothing(const std::string& itemId, const std::string& itemName,
             int itemQty, double itemPrice, double itemCost,
             const std::string& itemLoc, const std::string& brand,
             const std::string& size, const std::string& color,
             const std::string& material)
        : IInventoryItem(itemId, itemName, itemQty, itemPrice, itemCost, itemLoc),
          brand(brand), size(size), color(color), material(material),
          onSale(false), salePrice(0.0) {}

    ~Clothing() override {}

    // Getters / Setters
    std::string getBrand()    const { return brand; }
    std::string getSize()     const { return size; }
    std::string getColor()    const { return color; }
    std::string getMaterial() const { return material; }
    bool        getOnSale()   const { return onSale; }
    double      getSalePrice()const { return salePrice; }

    void setSize(const std::string& s) { size = s; }
    void setColor(const std::string& c){ color = c; }

    void startSale(double sp) {
        if (sp > 0.0 && sp < price) {
            salePrice = sp;
            onSale    = true;
        }
    }
    void endSale() {
        onSale    = false;
        salePrice = 0.0;
    }

    // Overrides
    void display() const override {
        std::cout << std::left
                  << std::setw(8)  << id
                  << std::setw(22) << (name.length() > 20 ? name.substr(0, 17) + "..." : name)
                  << std::setw(14) << "Clothing"
                  << std::setw(7)  << quantity
                  << std::setw(10) << std::fixed << std::setprecision(2) << price
                  << std::setw(16) << (location.length() > 14 ? location.substr(0, 13) + "..." : location)
                  << brand << " | Size: " << size << " | Color: " << color
                  << " | " << material;
        if (onSale)
            std::cout << " [ON SALE: $" << std::fixed << std::setprecision(2) << salePrice << "]";
        std::cout << "\n";
    }

    std::string getCategory() const override { return "Clothing"; }

    double calculateTotalValue() const override { return quantity * price; }

    double calculateProfit() const override { return quantity * (price - costPrice); }

    bool isOnDiscount() const override { return onSale; }

    std::string getDetailsAsString() const override {
        // Clothing;ID;Name;Qty;Price;Cost;Location;Brand;Size;Color;Material;OnSale;SalePrice
        return "Clothing;" + id + ";" + name + ";" +
               std::to_string(quantity) + ";" + std::to_string(price) + ";" +
               std::to_string(costPrice) + ";" + location + ";" +
               brand + ";" + size + ";" + color + ";" + material + ";" +
               (onSale ? "1" : "0") + ";" + std::to_string(salePrice);
    }
};

#endif // CLOTHING_H
