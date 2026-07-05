#ifndef INVENTORY_H
#define INVENTORY_H

#include <vector>
#include <string>
#include "IInventoryItem.h"

class Inventory {
private:
    std::vector<IInventoryItem*> items;
    std::string dataFilename;

    void clearInventory();

public:
    explicit Inventory(const std::string& filename = "mall_inventory.txt");
    ~Inventory();

    // CRUD
    bool addItem(IInventoryItem* item);
    bool removeItem(const std::string& id);
    IInventoryItem* findItem(const std::string& id);

    // Display
    void displayAll()                               const;
    void displayByCategory(const std::string& cat) const;
    void searchByName(const std::string& query)    const;
    void displayLowStock(int threshold = 5)        const;
    void displayOnSale()                           const;

    // Discount / Sale operations
    bool applyElectronicsDiscount(const std::string& id, double pct);
    bool removeElectronicsDiscount(const std::string& id);
    bool startClothingSale(const std::string& id, double salePrice);
    bool endClothingSale(const std::string& id);
    bool applyCosmeticsDiscount(const std::string& id, double pct);
    bool removeCosmeticsDiscount(const std::string& id);

    // Restock
    bool restockItem(const std::string& id, int additionalQty);

    // Reporting
    double calculateTotalValue()    const;
    double calculateTotalProfit()   const;
    int    getTotalQuantity()       const;
    int    getItemCount()           const;
    void   generateSalesReport()   const;

    // Persistence
    bool saveToFile()   const;
    bool loadFromFile();

    const std::vector<IInventoryItem*>& getItems() const { return items; }
};

#endif // INVENTORY_H
