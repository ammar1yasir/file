#include "Inventory.h"
#include "Electronics.h"
#include "Clothing.h"
#include "FoodBeverage.h"
#include "Cosmetics.h"

#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <iomanip>
#include <map>

// ----------------------------------------------------------------
// Constructor / Destructor
// ----------------------------------------------------------------
Inventory::Inventory(const std::string& filename) : dataFilename(filename) {
    loadFromFile();
}

Inventory::~Inventory() {
    clearInventory();
}

void Inventory::clearInventory() {
    for (IInventoryItem* item : items) {
        delete item;
    }
    items.clear();
}

// ----------------------------------------------------------------
// CRUD
// ----------------------------------------------------------------
bool Inventory::addItem(IInventoryItem* item) {
    if (!item) return false;
    if (findItem(item->getId()) != nullptr) return false; // duplicate ID
    items.push_back(item);
    saveToFile();
    return true;
}

bool Inventory::removeItem(const std::string& id) {
    for (auto it = items.begin(); it != items.end(); ++it) {
        if ((*it)->getId() == id) {
            delete *it;
            items.erase(it);
            saveToFile();
            return true;
        }
    }
    return false;
}

IInventoryItem* Inventory::findItem(const std::string& id) {
    for (IInventoryItem* item : items) {
        if (item->getId() == id) return item;
    }
    return nullptr;
}

// ----------------------------------------------------------------
// Display helpers
// ----------------------------------------------------------------
static void printTableHeader() {
    std::cout << std::string(115, '-') << "\n";
    std::cout << std::left
              << std::setw(8)  << "ID"
              << std::setw(22) << "Name"
              << std::setw(14) << "Category"
              << std::setw(7)  << "Qty"
              << std::setw(10) << "Price($)"
              << std::setw(16) << "Location"
              << "Details\n";
    std::cout << std::string(115, '-') << "\n";
}

void Inventory::displayAll() const {
    if (items.empty()) { std::cout << "\n  No items in inventory.\n"; return; }
    printTableHeader();
    for (const IInventoryItem* item : items) item->display();
    std::cout << std::string(115, '-') << "\n";
}

void Inventory::displayByCategory(const std::string& cat) const {
    bool found = false;
    printTableHeader();
    for (const IInventoryItem* item : items) {
        if (item->getCategory() == cat) { item->display(); found = true; }
    }
    std::cout << std::string(115, '-') << "\n";
    if (!found) std::cout << "  No items in category: " << cat << "\n";
}

void Inventory::searchByName(const std::string& query) const {
    std::string lq = query;
    std::transform(lq.begin(), lq.end(), lq.begin(), ::tolower);

    bool found = false;
    printTableHeader();
    for (const IInventoryItem* item : items) {
        std::string ln = item->getName();
        std::transform(ln.begin(), ln.end(), ln.begin(), ::tolower);
        if (ln.find(lq) != std::string::npos) { item->display(); found = true; }
    }
    std::cout << std::string(115, '-') << "\n";
    if (!found) std::cout << "  No items matching \"" << query << "\".\n";
}

void Inventory::displayLowStock(int threshold) const {
    bool found = false;
    printTableHeader();
    for (const IInventoryItem* item : items) {
        if (item->getQuantity() <= threshold) { item->display(); found = true; }
    }
    std::cout << std::string(115, '-') << "\n";
    if (!found) std::cout << "  All items are sufficiently stocked (above " << threshold << ").\n";
}

void Inventory::displayOnSale() const {
    bool found = false;
    printTableHeader();
    for (const IInventoryItem* item : items) {
        if (item->isOnDiscount()) { item->display(); found = true; }
    }
    std::cout << std::string(115, '-') << "\n";
    if (!found) std::cout << "  No items are currently on sale/discount.\n";
}

// ----------------------------------------------------------------
// Discount / Sale Operations  (dynamic_cast for type safety)
// ----------------------------------------------------------------
bool Inventory::applyElectronicsDiscount(const std::string& id, double pct) {
    IInventoryItem* item = findItem(id);
    if (!item) return false;
    Electronics* e = dynamic_cast<Electronics*>(item);
    if (!e) { std::cout << "  Error: Item " << id << " is not an Electronics item.\n"; return false; }
    e->applyDiscount(pct);
    saveToFile();
    return true;
}

bool Inventory::removeElectronicsDiscount(const std::string& id) {
    IInventoryItem* item = findItem(id);
    if (!item) return false;
    Electronics* e = dynamic_cast<Electronics*>(item);
    if (!e) return false;
    e->removeDiscount();
    saveToFile();
    return true;
}

bool Inventory::startClothingSale(const std::string& id, double salePrice) {
    IInventoryItem* item = findItem(id);
    if (!item) return false;
    Clothing* c = dynamic_cast<Clothing*>(item);
    if (!c) { std::cout << "  Error: Item " << id << " is not a Clothing item.\n"; return false; }
    c->startSale(salePrice);
    saveToFile();
    return true;
}

bool Inventory::endClothingSale(const std::string& id) {
    IInventoryItem* item = findItem(id);
    if (!item) return false;
    Clothing* c = dynamic_cast<Clothing*>(item);
    if (!c) return false;
    c->endSale();
    saveToFile();
    return true;
}

bool Inventory::applyCosmeticsDiscount(const std::string& id, double pct) {
    IInventoryItem* item = findItem(id);
    if (!item) return false;
    Cosmetics* c = dynamic_cast<Cosmetics*>(item);
    if (!c) { std::cout << "  Error: Item " << id << " is not a Cosmetics item.\n"; return false; }
    c->applyDiscount(pct);
    saveToFile();
    return true;
}

bool Inventory::removeCosmeticsDiscount(const std::string& id) {
    IInventoryItem* item = findItem(id);
    if (!item) return false;
    Cosmetics* c = dynamic_cast<Cosmetics*>(item);
    if (!c) return false;
    c->removeDiscount();
    saveToFile();
    return true;
}

// ----------------------------------------------------------------
// Restock
// ----------------------------------------------------------------
bool Inventory::restockItem(const std::string& id, int additionalQty) {
    IInventoryItem* item = findItem(id);
    if (!item || additionalQty <= 0) return false;
    item->setQuantity(item->getQuantity() + additionalQty);
    saveToFile();
    return true;
}

// ----------------------------------------------------------------
// Reporting
// ----------------------------------------------------------------
double Inventory::calculateTotalValue() const {
    double total = 0.0;
    for (const IInventoryItem* item : items) total += item->calculateTotalValue();
    return total;
}

double Inventory::calculateTotalProfit() const {
    double total = 0.0;
    for (const IInventoryItem* item : items) total += item->calculateProfit();
    return total;
}

int Inventory::getTotalQuantity() const {
    int qty = 0;
    for (const IInventoryItem* item : items) qty += item->getQuantity();
    return qty;
}

int Inventory::getItemCount() const {
    return static_cast<int>(items.size());
}

void Inventory::generateSalesReport() const {
    // Tally by category
    struct CatStats { int count = 0; int qty = 0; double value = 0.0; double profit = 0.0; };
    std::map<std::string, CatStats> stats;

    // Need map header
    for (const IInventoryItem* item : items) {
        auto& s = stats[item->getCategory()];
        s.count++;
        s.qty   += item->getQuantity();
        s.value += item->calculateTotalValue();
        s.profit+= item->calculateProfit();
    }

    std::cout << "\n  " << std::string(75, '=') << "\n";
    std::cout << "  " << std::left
              << std::setw(18) << "Category"
              << std::setw(10) << "SKUs"
              << std::setw(10) << "Units"
              << std::setw(18) << "Stock Value ($)"
              << "Gross Profit ($)\n";
    std::cout << "  " << std::string(75, '-') << "\n";

    for (const auto& entry : stats) {
        const std::string& cat = entry.first;
        const CatStats&    s   = entry.second;
        std::cout << "  " << std::left
                  << std::setw(18) << cat
                  << std::setw(10) << s.count
                  << std::setw(10) << s.qty
                  << std::setw(18) << std::fixed << std::setprecision(2) << s.value
                  << s.profit << "\n";
    }
    std::cout << "  " << std::string(75, '-') << "\n";
    std::cout << "  " << std::left
              << std::setw(18) << "TOTAL"
              << std::setw(10) << getItemCount()
              << std::setw(10) << getTotalQuantity()
              << std::setw(18) << std::fixed << std::setprecision(2) << calculateTotalValue()
              << calculateTotalProfit() << "\n";
    std::cout << "  " << std::string(75, '=') << "\n";
}

// ----------------------------------------------------------------
// Persistence
// ----------------------------------------------------------------
bool Inventory::saveToFile() const {
    std::ofstream out(dataFilename);
    if (!out) { std::cerr << "  Warning: Cannot write to " << dataFilename << "\n"; return false; }
    for (const IInventoryItem* item : items) out << item->getDetailsAsString() << "\n";
    return true;
}

bool Inventory::loadFromFile() {
    std::ifstream in(dataFilename);
    if (!in) return false;

    clearInventory();
    std::string line;

    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string category, id, name, qtyStr, priceStr, costStr, location;

        std::getline(ss, category, ';');
        std::getline(ss, id,       ';');
        std::getline(ss, name,     ';');
        std::getline(ss, qtyStr,   ';');
        std::getline(ss, priceStr, ';');
        std::getline(ss, costStr,  ';');
        std::getline(ss, location, ';');

        int    qty   = std::stoi(qtyStr);
        double price = std::stod(priceStr);
        double cost  = std::stod(costStr);

        if (category == "Electronics") {
            std::string brand, model, warStr, hasDiscStr, discPctStr;
            std::getline(ss, brand,      ';');
            std::getline(ss, model,      ';');
            std::getline(ss, warStr,     ';');
            std::getline(ss, hasDiscStr, ';');
            std::getline(ss, discPctStr, ';');

            int    warranty = std::stoi(warStr);
            double discPct  = std::stod(discPctStr);

            Electronics* e = new Electronics(id, name, qty, price, cost, location, brand, model, warranty);
            if (hasDiscStr == "1") e->applyDiscount(discPct);
            items.push_back(e);
        }
        else if (category == "Clothing") {
            std::string brand, size, color, material, onSaleStr, salePriceStr;
            std::getline(ss, brand,       ';');
            std::getline(ss, size,        ';');
            std::getline(ss, color,       ';');
            std::getline(ss, material,    ';');
            std::getline(ss, onSaleStr,   ';');
            std::getline(ss, salePriceStr,';');

            double salePrice = std::stod(salePriceStr);

            Clothing* c = new Clothing(id, name, qty, price, cost, location, brand, size, color, material);
            if (onSaleStr == "1") c->startSale(salePrice);
            items.push_back(c);
        }
        else if (category == "FoodBeverage") {
            std::string supplier, expiry, refrigStr, halalStr;
            std::getline(ss, supplier,  ';');
            std::getline(ss, expiry,    ';');
            std::getline(ss, refrigStr, ';');
            std::getline(ss, halalStr,  ';');

            FoodBeverage* f = new FoodBeverage(id, name, qty, price, cost, location,
                                               supplier, expiry,
                                               refrigStr == "1", halalStr == "1");
            items.push_back(f);
        }
        else if (category == "Cosmetics") {
            std::string brand, shade, expiry, cfStr, hasDiscStr, discPctStr;
            std::getline(ss, brand,      ';');
            std::getline(ss, shade,      ';');
            std::getline(ss, expiry,     ';');
            std::getline(ss, cfStr,      ';');
            std::getline(ss, hasDiscStr, ';');
            std::getline(ss, discPctStr, ';');

            double discPct = std::stod(discPctStr);

            Cosmetics* cosm = new Cosmetics(id, name, qty, price, cost, location,
                                            brand, shade, expiry, cfStr == "1");
            if (hasDiscStr == "1") cosm->applyDiscount(discPct);
            items.push_back(cosm);
        }
    }
    return true;
}
