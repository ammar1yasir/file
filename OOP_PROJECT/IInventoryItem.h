#ifndef IINVENTORYITEM_H
#define IINVENTORYITEM_H

#include <string>
#include <iostream>
#include <iomanip>

// Abstract Base Class - Interface for all Mall Inventory Items
class IInventoryItem {
protected:
    std::string id;
    std::string name;
    int quantity;
    double price;       // selling price per unit
    double costPrice;   // purchase/cost price per unit
    std::string location; // e.g. "Floor 1 - Shop A3", "Ground Floor - Food Court"

public:
    IInventoryItem(const std::string& itemId, const std::string& itemName,
                   int itemQty, double itemPrice, double itemCost,
                   const std::string& itemLoc)
        : id(itemId), name(itemName), quantity(itemQty),
          price(itemPrice), costPrice(itemCost), location(itemLoc) {}

    virtual ~IInventoryItem() {}

    // Getters
    std::string getId()       const { return id; }
    std::string getName()     const { return name; }
    int         getQuantity() const { return quantity; }
    double      getPrice()    const { return price; }
    double      getCostPrice()const { return costPrice; }
    std::string getLocation() const { return location; }

    // Setters
    void setName(const std::string& n)      { name = n; }
    void setQuantity(int q)                  { quantity = q; }
    void setPrice(double p)                  { price = p; }
    void setCostPrice(double c)              { costPrice = c; }
    void setLocation(const std::string& l)  { location = l; }

    // Pure Virtual Functions (make this an Abstract Base Class)
    virtual void display()                   const = 0;
    virtual std::string getCategory()        const = 0;
    virtual double calculateTotalValue()     const = 0;
    virtual double calculateProfit()         const = 0;
    virtual std::string getDetailsAsString() const = 0;

    // Virtual helper - restock/discount flags (default: no special behavior)
    virtual bool needsRestock(int threshold = 5) const { return quantity <= threshold; }
    virtual bool isOnDiscount()  const { return false; }
    virtual bool isExpiringSoon() const { return false; }
};

#endif // IINVENTORYITEM_H
