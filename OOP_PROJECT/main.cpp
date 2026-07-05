#include "Clothing.h"
#include "Cosmetics.h"
#include "Electronics.h"
#include "FoodBeverage.h"
#include "Inventory.h"
#include "Utils.h"
#include <iomanip>
#include <iostream>
#include <string>

using namespace Utils;

// Forward declarations
void handleAddItem(Inventory &inv);
void handleEditItem(Inventory &inv);
void handleRemoveItem(Inventory &inv);
void handleRestockItem(Inventory &inv);
void handleDiscountMenu(Inventory &inv);
void showReportsMenu(const Inventory &inv);
void addSampleItems(Inventory &inv);

// ----------------------------------------------------------------
// MAIN
// ----------------------------------------------------------------
int main() {
  Inventory inv("mall_inventory.txt");

  if (inv.getItemCount() == 0) {
    addSampleItems(inv);
  }

  while (true) {
    printHeader("GRAND PLAZA MALL - INVENTORY MANAGEMENT SYSTEM");

    // Live dashboard stats
    std::cout << BOLD << "  Store Overview:" << RESET << "  SKUs: " << BOLD
              << GREEN << inv.getItemCount() << RESET
              << "  |  Total Units: " << BOLD << GREEN << inv.getTotalQuantity()
              << RESET << "  |  Stock Value: " << BOLD << GREEN << "$"
              << std::fixed << std::setprecision(2) << inv.calculateTotalValue()
              << RESET << "  |  Gross Profit: " << BOLD << GREEN << "$"
              << inv.calculateTotalProfit() << RESET << "\n\n";

    std::cout << BOLD << CYAN << "  1." << RESET << " Display All Inventory\n";
    std::cout << BOLD << CYAN << "  2." << RESET << " Add New Item\n";
    std::cout << BOLD << CYAN << "  3." << RESET << " Edit Existing Item\n";
    std::cout << BOLD << CYAN << "  4." << RESET << " Remove / Delete Item\n";
    std::cout << BOLD << CYAN << "  5." << RESET << " Search Inventory\n";
    std::cout << BOLD << CYAN << "  6." << RESET << " Restock Item\n";
    std::cout << BOLD << CYAN << "  7." << RESET
              << " Discount & Sale Manager\n";
    std::cout << BOLD << CYAN << "  8." << RESET << " Reports & Analytics\n";
    std::cout << BOLD << RED << "  9. Exit\n" << RESET << "\n";

    int choice = getIntInput("  Select option (1-9): ", 1, 9);

    switch (choice) {
    case 1:
      printHeader("ALL INVENTORY ITEMS");
      inv.displayAll();
      pause();
      break;
    case 2:
      handleAddItem(inv);
      break;
    case 3:
      handleEditItem(inv);
      break;
    case 4:
      handleRemoveItem(inv);
      break;
    case 5: {
      printHeader("SEARCH INVENTORY");
      std::string q = getStringInput("  Enter search term: ");
      inv.searchByName(q);
      pause();
      break;
    }
    case 6:
      handleRestockItem(inv);
      break;
    case 7:
      handleDiscountMenu(inv);
      break;
    case 8:
      showReportsMenu(inv);
      break;
    case 9:
      printHeader("THANK YOU - GRAND PLAZA MALL");
      std::cout << GREEN
                << "  Inventory saved to mall_inventory.txt. Goodbye!\n\n"
                << RESET;
      return 0;
    }
  }
}

// ----------------------------------------------------------------
// Sample Data
// ----------------------------------------------------------------
void addSampleItems(Inventory &inv) {
  // Electronics
  inv.addItem(new Electronics("EL001", "Samsung Galaxy S24", 20, 1099.99,
                              799.00, "Floor 2 - TechZone A1", "Samsung",
                              "SM-S921B", 24));
  inv.addItem(new Electronics("EL002", "Apple MacBook Air M3", 8, 1299.00,
                              950.00, "Floor 2 - TechZone A2", "Apple",
                              "MQKQ3LL/A", 12));
  inv.addItem(new Electronics("EL003", "Sony WH-1000XM5 Headphones", 15, 349.99,
                              210.00, "Floor 2 - TechZone B1", "Sony",
                              "WH1000XM5/B", 12));
  inv.addItem(new Electronics("EL004", "LG 55\" OLED TV", 4, 1499.00, 1050.00,
                              "Floor 1 - Electronics Hub", "LG", "OLED55C3PSA",
                              24));

  // Clothing
  inv.addItem(new Clothing("CL001", "Men's Slim Fit Jeans", 50, 79.99, 35.00,
                           "Floor 1 - FashionWear B3", "Levi's", "32x30",
                           "Indigo Blue", "Denim"));
  inv.addItem(new Clothing("CL002", "Women's Summer Dress", 35, 59.99, 22.00,
                           "Floor 1 - FashionWear B4", "Zara", "M",
                           "Floral Pink", "Cotton"));
  inv.addItem(new Clothing("CL003", "Kids Puffer Jacket", 30, 45.00, 18.00,
                           "Floor 1 - KidZone C1", "H&M", "8-10Y", "Navy",
                           "Polyester"));
  inv.addItem(new Clothing("CL004", "Sports Running Shoes", 25, 120.00, 65.00,
                           "Floor 3 - SportWorld D2", "Nike", "UK9",
                           "Black/White", "Mesh"));

  // Food & Beverages
  inv.addItem(new FoodBeverage("FB001", "Nestle Mineral Water 500ml", 200, 1.50,
                               0.60, "Ground Floor - Food Court", "Nestle",
                               "2026-12-31", false, true));
  inv.addItem(new FoodBeverage("FB002", "Organic Whole Milk 1L", 60, 2.99, 1.50,
                               "Ground Floor - Supermart F1", "DairyFarm",
                               "2025-07-10", true, true));
  inv.addItem(new FoodBeverage("FB003", "Dark Chocolate Truffle Box", 40, 12.99,
                               6.00, "Ground Floor - Supermart F2", "Lindt",
                               "2026-06-30", false, false));
  inv.addItem(new FoodBeverage("FB004", "Fresh Orange Juice 1L", 25, 3.99, 1.80,
                               "Ground Floor - Juice Corner", "TropiFresh",
                               "2025-07-05", true, true));

  // Cosmetics
  inv.addItem(new Cosmetics("CO001", "MAC Lipstick Ruby Woo", 30, 22.00, 9.00,
                            "Floor 3 - BeautyZone E1", "MAC", "Ruby Woo",
                            "2026-08-01", false));
  inv.addItem(new Cosmetics("CO002", "The Ordinary Niacinamide 10%", 45, 8.99,
                            3.50, "Floor 3 - BeautyZone E2", "The Ordinary",
                            "N/A", "2027-01-01", true));
  inv.addItem(new Cosmetics("CO003", "Fenty Beauty Foundation", 20, 38.00,
                            15.00, "Floor 3 - BeautyZone E3", "Fenty Beauty",
                            "250N", "2026-10-01", true));
  inv.addItem(new Cosmetics("CO004", "Cerave Moisturising Cream", 50, 14.99,
                            5.50, "Floor 3 - Pharmacy G1", "Cerave", "N/A",
                            "2027-03-01", false));
}

// ----------------------------------------------------------------
// Add Item
// ----------------------------------------------------------------
void handleAddItem(Inventory &inv) {
  printHeader("ADD NEW ITEM");

  std::cout << "  Select Category:\n";
  std::cout << "    1. Electronics\n";
  std::cout << "    2. Clothing\n";
  std::cout << "    3. Food / Beverage\n";
  std::cout << "    4. Cosmetics\n";
  int cat = getIntInput("  Choose category (1-4): ", 1, 4);

  std::string id = getStringInput("  Item ID (e.g. EL005): ");
  if (inv.findItem(id) != nullptr) {
    std::cout << RED << "  Error: ID \"" << id << "\" already exists!\n"
              << RESET;
    pause();
    return;
  }

  std::string name = getStringInput("  Item Name: ");
  int qty = getIntInput("  Quantity in Stock: ", 0);
  double sellPrice = getDoubleInput("  Selling Price ($): ", 0.01);
  double costPrice = getDoubleInput("  Cost/Purchase Price ($): ", 0.01);
  std::string location = getStringInput("  Location (e.g. Floor 2 - Shop A): ");

  IInventoryItem *newItem = nullptr;

  switch (cat) {
  case 1: {
    std::string brand = getStringInput("  Brand: ");
    std::string model = getStringInput("  Model Number: ");
    int warranty = getIntInput("  Warranty (months, 0 = none): ", 0, 120);
    newItem = new Electronics(id, name, qty, sellPrice, costPrice, location,
                              brand, model, warranty);
    break;
  }
  case 2: {
    std::string brand = getStringInput("  Brand: ");
    std::string size = getStringInput("  Size (e.g. M, L, 32x30): ");
    std::string color = getStringInput("  Color: ");
    std::string material = getStringInput("  Material (e.g. Cotton, Denim): ");
    newItem = new Clothing(id, name, qty, sellPrice, costPrice, location, brand,
                           size, color, material);
    break;
  }
  case 3: {
    std::string supplier = getStringInput("  Supplier Name: ");
    std::string expiry = getStringInput("  Expiry Date (YYYY-MM-DD or N/A): ");
    int refrig = getIntInput("  Refrigerated? (1=Yes, 0=No): ", 0, 1);
    int halal = getIntInput("  Halal Certified? (1=Yes, 0=No): ", 0, 1);
    newItem = new FoodBeverage(id, name, qty, sellPrice, costPrice, location,
                               supplier, expiry, refrig == 1, halal == 1);
    break;
  }
  case 4: {
    std::string brand = getStringInput("  Brand: ");
    std::string shade = getStringInput("  Shade/Variant (or N/A): ");
    std::string expiry = getStringInput("  Expiry Date (YYYY-MM-DD or N/A): ");
    int cf = getIntInput("  Cruelty-Free? (1=Yes, 0=No): ", 0, 1);
    newItem = new Cosmetics(id, name, qty, sellPrice, costPrice, location,
                            brand, shade, expiry, cf == 1);
    break;
  }
  }

  if (inv.addItem(newItem)) {
    std::cout << GREEN << "\n  Item \"" << name << "\" added successfully!\n"
              << RESET;
  } else {
    std::cout << RED << "\n  Failed to add item (duplicate ID).\n" << RESET;
    delete newItem;
  }
  pause();
}

// ----------------------------------------------------------------
// Edit Item
// ----------------------------------------------------------------
void handleEditItem(Inventory &inv) {
  printHeader("EDIT INVENTORY ITEM");

  std::string id = getStringInput("  Enter Item ID to edit: ");
  IInventoryItem *item = inv.findItem(id);

  if (!item) {
    std::cout << RED << "  Item ID \"" << id << "\" not found.\n" << RESET;
    pause();
    return;
  }

  std::cout << YELLOW << "\n  Current record:\n" << RESET;
  std::cout << std::string(115, '-') << "\n";
  item->display();
  std::cout << std::string(115, '-') << "\n\n";

  std::cout << "  What to edit?\n";
  std::cout << "    1. Name\n";
  std::cout << "    2. Quantity\n";
  std::cout << "    3. Selling Price\n";
  std::cout << "    4. Cost Price\n";
  std::cout << "    5. Location\n";
  std::cout << "    6. Category-Specific Field\n";
  int choice = getIntInput("  Choose (1-6): ", 1, 6);

  switch (choice) {
  case 1: {
    std::string n = getStringInput("  New name (Enter to skip): ", true);
    if (!n.empty()) {
      item->setName(n);
      std::cout << GREEN << "  Name updated.\n" << RESET;
    }
    break;
  }
  case 2: {
    int q = getIntInput("  New quantity (-1 to skip): ", -1, 1000000);
    if (q >= 0) {
      item->setQuantity(q);
      std::cout << GREEN << "  Quantity updated.\n" << RESET;
    }
    break;
  }
  case 3: {
    double p = getDoubleInput("  New selling price (0 to skip): ", 0.0);
    if (p > 0.0) {
      item->setPrice(p);
      std::cout << GREEN << "  Selling price updated.\n" << RESET;
    }
    break;
  }
  case 4: {
    double c = getDoubleInput("  New cost price (0 to skip): ", 0.0);
    if (c > 0.0) {
      item->setCostPrice(c);
      std::cout << GREEN << "  Cost price updated.\n" << RESET;
    }
    break;
  }
  case 5: {
    std::string l = getStringInput("  New location (Enter to skip): ", true);
    if (!l.empty()) {
      item->setLocation(l);
      std::cout << GREEN << "  Location updated.\n" << RESET;
    }
    break;
  }
  case 6: {
    // Dynamic cast to category-specific edit
    if (item->getCategory() == "Electronics") {
      Electronics *e = dynamic_cast<Electronics *>(item);
      if (e) {
        std::cout << "  Current warranty: " << e->getWarranty() << " months\n";
        std::cout
            << "  (Warranty edit not exposed; use discount menu for pricing)\n";
      }
    } else if (item->getCategory() == "Clothing") {
      Clothing *c = dynamic_cast<Clothing *>(item);
      if (c) {
        std::string sz = getStringInput("  New size (Enter to skip): ", true);
        if (!sz.empty())
          c->setSize(sz);
        std::string col = getStringInput("  New color (Enter to skip): ", true);
        if (!col.empty())
          c->setColor(col);
        std::cout << GREEN << "  Clothing fields updated.\n" << RESET;
      }
    } else if (item->getCategory() == "Food/Beverage") {
      FoodBeverage *f = dynamic_cast<FoodBeverage *>(item);
      if (f) {
        std::string exp = getStringInput("  New expiry date (YYYY-MM-DD): ");
        f->setExpiryDate(exp);
        std::cout << GREEN << "  Expiry date updated.\n" << RESET;
      }
    } else if (item->getCategory() == "Cosmetics") {
      Cosmetics *cosm = dynamic_cast<Cosmetics *>(item);
      if (cosm) {
        std::string shade =
            getStringInput("  New shade/variant (Enter to skip): ", true);
        if (!shade.empty())
          cosm->setShade(shade);
        std::string exp =
            getStringInput("  New expiry date (Enter to skip): ", true);
        if (!exp.empty())
          cosm->setExpiryDate(exp);
        std::cout << GREEN << "  Cosmetics fields updated.\n" << RESET;
      }
    }
    break;
  }
  }

  inv.saveToFile();
  pause();
}

// ----------------------------------------------------------------
// Remove Item
// ----------------------------------------------------------------
void handleRemoveItem(Inventory &inv) {
  printHeader("REMOVE ITEM");
  std::string id = getStringInput("  Enter Item ID to delete: ");
  IInventoryItem *item = inv.findItem(id);

  if (!item) {
    std::cout << RED << "  Item \"" << id << "\" not found.\n" << RESET;
    pause();
    return;
  }

  std::cout << RED << "\n  You are about to delete:\n" << RESET;
  std::cout << std::string(115, '-') << "\n";
  item->display();
  std::cout << std::string(115, '-') << "\n";

  std::string confirm = getStringInput("  Confirm delete? (y/n): ");
  if (confirm == "y" || confirm == "Y") {
    if (inv.removeItem(id))
      std::cout << GREEN << "  Item deleted successfully.\n" << RESET;
  } else {
    std::cout << YELLOW << "  Deletion cancelled.\n" << RESET;
  }
  pause();
}

// ----------------------------------------------------------------
// Restock Item
// ----------------------------------------------------------------
void handleRestockItem(Inventory &inv) {
  printHeader("RESTOCK ITEM");

  std::cout << "\n  Items with LOW STOCK (<= 5 units):\n";
  inv.displayLowStock(5);

  std::string id = getStringInput("  Enter Item ID to restock: ");
  IInventoryItem *item = inv.findItem(id);
  if (!item) {
    std::cout << RED << "  Item not found.\n" << RESET;
    pause();
    return;
  }

  std::cout << "  Current Stock: " << BOLD << item->getQuantity() << " units\n"
            << RESET;
  int add = getIntInput("  Units to add: ", 1, 100000);

  if (inv.restockItem(id, add)) {
    std::cout << GREEN << "  Stock updated to " << item->getQuantity()
              << " units.\n"
              << RESET;
  }
  pause();
}

// ----------------------------------------------------------------
// Discount & Sale Manager
// ----------------------------------------------------------------
void handleDiscountMenu(Inventory &inv) {
  while (true) {
    printHeader("DISCOUNT & SALE MANAGER");

    std::cout << "  Currently on sale/discount:\n";
    inv.displayOnSale();

    std::cout << "\n  1. Apply % Discount to Electronics\n";
    std::cout << "  2. Remove Electronics Discount\n";
    std::cout << "  3. Start Clothing Sale (set sale price)\n";
    std::cout << "  4. End Clothing Sale\n";
    std::cout << "  5. Apply % Discount to Cosmetics\n";
    std::cout << "  6. Remove Cosmetics Discount\n";
    std::cout << "  7. Back to Main Menu\n\n";

    int choice = getIntInput("  Select (1-7): ", 1, 7);
    if (choice == 7)
      break;

    std::string id;
    switch (choice) {
    case 1: {
      id = getStringInput("  Electronics ID: ");
      double pct = getDoubleInput("  Discount % (e.g. 15 for 15%): ", 0.1);
      if (inv.applyElectronicsDiscount(id, pct))
        std::cout << GREEN << "  Discount applied.\n" << RESET;
      break;
    }
    case 2: {
      id = getStringInput("  Electronics ID: ");
      if (inv.removeElectronicsDiscount(id))
        std::cout << GREEN << "  Discount removed.\n" << RESET;
      break;
    }
    case 3: {
      id = getStringInput("  Clothing ID: ");
      double sp = getDoubleInput("  Sale price ($): ", 0.01);
      if (inv.startClothingSale(id, sp))
        std::cout << GREEN << "  Sale started.\n" << RESET;
      break;
    }
    case 4: {
      id = getStringInput("  Clothing ID: ");
      if (inv.endClothingSale(id))
        std::cout << GREEN << "  Sale ended.\n" << RESET;
      break;
    }
    case 5: {
      id = getStringInput("  Cosmetics ID: ");
      double pct = getDoubleInput("  Discount % (e.g. 20 for 20%): ", 0.1);
      if (inv.applyCosmeticsDiscount(id, pct))
        std::cout << GREEN << "  Discount applied.\n" << RESET;
      break;
    }
    case 6: {
      id = getStringInput("  Cosmetics ID: ");
      if (inv.removeCosmeticsDiscount(id))
        std::cout << GREEN << "  Discount removed.\n" << RESET;
      break;
    }
    }
    pause();
  }
}

// ----------------------------------------------------------------
// Reports Menu
// ----------------------------------------------------------------
void showReportsMenu(const Inventory &inv) {
  while (true) {
    printHeader("REPORTS & ANALYTICS");

    std::cout << "  1. Full Inventory Summary\n";
    std::cout << "  2. Category Report\n";
    std::cout << "  3. Low Stock Alert (threshold = 5)\n";
    std::cout << "  4. Current Discounts & Sales\n";
    std::cout << "  5. Financial Summary (by category)\n";
    std::cout << "  6. Back to Main Menu\n\n";

    int choice = getIntInput("  Select (1-6): ", 1, 6);
    if (choice == 6)
      break;

    switch (choice) {
    case 1:
      printHeader("FULL INVENTORY");
      inv.displayAll();
      break;
    case 2: {
      std::cout << "\n  Categories: Electronics | Clothing | Food/Beverage | "
                   "Cosmetics\n";
      std::string cat = getStringInput("  Enter category name exactly: ");
      printHeader(cat + " ITEMS");
      inv.displayByCategory(cat);
      break;
    }
    case 3:
      printHeader("LOW STOCK ALERT");
      inv.displayLowStock(5);
      break;
    case 4:
      printHeader("DISCOUNTS & SALES");
      inv.displayOnSale();
      break;
    case 5:
      printHeader("FINANCIAL SUMMARY");
      inv.generateSalesReport();
      break;
    }
    pause();
  }
}
