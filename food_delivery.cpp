#include <iostream>
#include <iomanip>
#include <string>
#include <limits>

using namespace std;

const int FOOD_COUNT = 10;
const double DELIVERY_CHARGE = 150.0;

// Read an integer in the requested range and recover from invalid input.
int readInt(const string& prompt, int minimum, int maximum) {
    int value;

    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (value >= minimum && value <= maximum) {
                return value;
            }
            cout << "Please enter a number from " << minimum << " to " << maximum << ".\n";
        } else {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a whole number.\n";
        }
    }
}

// Read a non-empty line, preserving spaces in names and addresses.
string readNonEmptyLine(const string& prompt) {
    string value;
    do {
        cout << prompt;
        getline(cin, value);
        if (value.empty()) {
            cout << "This field cannot be empty. Please try again.\n";
        }
    } while (value.empty());
    return value;
}

void displayFoodMenu(const int foodIds[], const string foodNames[],
                     const double prices[], const string categories[]) {
    cout << "\n========================= FOOD MENU =========================\n";
    cout << left << setw(10) << "Food ID" << setw(28) << "Food Name"
         << setw(14) << "Price" << "Category\n";
    cout << "-------------------------------------------------------------\n";
    for (int i = 0; i < FOOD_COUNT; i++) {
        cout << left << setw(10) << foodIds[i] << setw(28) << foodNames[i]
             << "$" << setw(13) << fixed << setprecision(2) << prices[i]
             << categories[i] << '\n';
    }
    cout << "=============================================================\n";
}

int findFoodIndex(int foodId, const int foodIds[]) {
    for (int i = 0; i < FOOD_COUNT; i++) {
        if (foodIds[i] == foodId) {
            return i;
        }
    }
    return -1;
}

double calculateSubtotal(const int cartFoodIds[], const int cartQuantities[],
                         int cartItemCount, const int foodIds[], const double prices[]) {
    double subtotal = 0.0;
    for (int i = 0; i < cartItemCount; i++) {
        int foodIndex = findFoodIndex(cartFoodIds[i], foodIds);
        if (foodIndex != -1) {
            subtotal += prices[foodIndex] * cartQuantities[i];
        }
    }
    return subtotal;
}

// Increase the capacity of the parallel arrays that hold order details.
void increaseOrderCapacity(int*& orderIds, string*& customerNames,
                           string*& phoneNumbers, string*& addresses,
                           double*& orderTotals, string*& orderStatuses,
                           int& capacity) {
    int newCapacity = capacity * 2;
    int* newOrderIds = new int[newCapacity];
    string* newCustomerNames = new string[newCapacity];
    string* newPhoneNumbers = new string[newCapacity];
    string* newAddresses = new string[newCapacity];
    double* newOrderTotals = new double[newCapacity];
    string* newOrderStatuses = new string[newCapacity];

    for (int i = 0; i < capacity; i++) {
        newOrderIds[i] = orderIds[i];
        newCustomerNames[i] = customerNames[i];
        newPhoneNumbers[i] = phoneNumbers[i];
        newAddresses[i] = addresses[i];
        newOrderTotals[i] = orderTotals[i];
        newOrderStatuses[i] = orderStatuses[i];
    }

    delete[] orderIds;
    delete[] customerNames;
    delete[] phoneNumbers;
    delete[] addresses;
    delete[] orderTotals;
    delete[] orderStatuses;

    orderIds = newOrderIds;
    customerNames = newCustomerNames;
    phoneNumbers = newPhoneNumbers;
    addresses = newAddresses;
    orderTotals = newOrderTotals;
    orderStatuses = newOrderStatuses;
    capacity = newCapacity;
}

// Increase the capacity of the parallel arrays that hold receipt line items.
void increaseOrderItemCapacity(int*& itemOrderIds, int*& itemFoodIds,
                               int*& itemQuantities, int& capacity, int itemCount) {
    int newCapacity = capacity * 2;
    while (newCapacity < itemCount) {
        newCapacity *= 2;
    }

    int* newItemOrderIds = new int[newCapacity];
    int* newItemFoodIds = new int[newCapacity];
    int* newItemQuantities = new int[newCapacity];

    for (int i = 0; i < capacity; i++) {
        newItemOrderIds[i] = itemOrderIds[i];
        newItemFoodIds[i] = itemFoodIds[i];
        newItemQuantities[i] = itemQuantities[i];
    }

    delete[] itemOrderIds;
    delete[] itemFoodIds;
    delete[] itemQuantities;

    itemOrderIds = newItemOrderIds;
    itemFoodIds = newItemFoodIds;
    itemQuantities = newItemQuantities;
    capacity = newCapacity;
}

void printReceipt(int orderIndex, const int orderIds[], const string customerNames[],
                  const string phoneNumbers[], const string addresses[],
                  const double orderTotals[], const string orderStatuses[],
                  const int itemOrderIds[], const int itemFoodIds[],
                  const int itemQuantities[], int itemCount,
                  const int foodIds[], const string foodNames[], const double prices[]) {
    double subtotal = 0.0;
    int orderId = orderIds[orderIndex];

    cout << "\n===============================================================\n";
    cout << "                    FOOD DELIVERY RECEIPT\n";
    cout << "===============================================================\n";
    cout << "Order ID: " << orderId << '\n';
    cout << "Customer: " << customerNames[orderIndex] << '\n';
    cout << "Phone:    " << phoneNumbers[orderIndex] << '\n';
    cout << "Address:  " << addresses[orderIndex] << "\n\n";
    cout << left << setw(28) << "Item" << right << setw(8) << "Qty"
         << setw(16) << "Price" << '\n';
    cout << "---------------------------------------------------------------\n";

    for (int i = 0; i < itemCount; i++) {
        if (itemOrderIds[i] == orderId) {
            int foodIndex = findFoodIndex(itemFoodIds[i], foodIds);
            if (foodIndex != -1) {
                double lineTotal = prices[foodIndex] * itemQuantities[i];
                subtotal += lineTotal;
                cout << left << setw(28) << foodNames[foodIndex]
                     << right << setw(8) << itemQuantities[i]
                     << setw(16) << fixed << setprecision(2) << lineTotal << '\n';
            }
        }
    }

    cout << "---------------------------------------------------------------\n";
    cout << left << setw(36) << "Subtotal:" << right << setw(16)
         << fixed << setprecision(2) << subtotal << '\n';
    cout << left << setw(36) << "Delivery Charges:" << right << setw(16)
         << DELIVERY_CHARGE << '\n';
    cout << left << setw(36) << "TOTAL:" << right << setw(16)
         << orderTotals[orderIndex] << '\n';
    cout << "Order Status: " << orderStatuses[orderIndex] << '\n';
    cout << "\n              THANK YOU FOR ORDERING!\n";
    cout << "===============================================================\n";
}

void placeNewOrder(int foodIds[], const string foodNames[], const double prices[],
                   int*& orderIds, string*& customerNames, string*& phoneNumbers,
                   string*& addresses, double*& orderTotals, string*& orderStatuses,
                   int& orderCount, int& orderCapacity,
                   int*& itemOrderIds, int*& itemFoodIds, int*& itemQuantities,
                   int& itemCount, int& itemCapacity, int& nextOrderId) {
    string customerName = readNonEmptyLine("Customer name: ");
    string phoneNumber = readNonEmptyLine("Phone number: ");
    string address = readNonEmptyLine("Delivery address: ");

    int cartFoodIds[FOOD_COUNT];
    int cartQuantities[FOOD_COUNT];
    int cartItemCount = 0;

    cout << "\nEnter food IDs to add items. Enter 0 when your cart is ready.\n";
    displayFoodMenu(foodIds, foodNames, prices,
                    // The category list is displayed by the main menu handler.
                    // This call is replaced below with the locally supplied category array.
                    nullptr);
}

void viewAllOrders(const int orderIds[], const string customerNames[],
                   const double orderTotals[], const string orderStatuses[], int orderCount) {
    if (orderCount == 0) {
        cout << "\nThere are no confirmed orders yet.\n";
        return;
    }

    cout << "\n============================ ALL ORDERS ============================\n";
    cout << left << setw(12) << "Order ID" << setw(25) << "Customer"
         << setw(16) << "Total" << "Status\n";
    cout << "---------------------------------------------------------------------\n";
    for (int i = 0; i < orderCount; i++) {
        cout << left << setw(12) << orderIds[i] << setw(25) << customerNames[i]
             << "$" << setw(15) << fixed << setprecision(2) << orderTotals[i]
             << orderStatuses[i] << '\n';
    }
    cout << "=====================================================================\n";
}

int findOrderIndex(int orderId, const int orderIds[], int orderCount) {
    for (int i = 0; i < orderCount; i++) {
        if (orderIds[i] == orderId) {
            return i;
        }
    }
    return -1;
}

void searchOrder(const int orderIds[], const string customerNames[],
                 const string phoneNumbers[], const string addresses[],
                 const double orderTotals[], const string orderStatuses[], int orderCount,
                 const int itemOrderIds[], const int itemFoodIds[], const int itemQuantities[],
                 int itemCount, const int foodIds[], const string foodNames[], const double prices[]) {
    if (orderCount == 0) {
        cout << "\nThere are no confirmed orders to search.\n";
        return;
    }
    int requestedId = readInt("Enter the order ID to search: ", 1, numeric_limits<int>::max());
    int index = findOrderIndex(requestedId, orderIds, orderCount);
    if (index == -1) {
        cout << "Order " << requestedId << " was not found.\n";
        return;
    }
    printReceipt(index, orderIds, customerNames, phoneNumbers, addresses, orderTotals,
                 orderStatuses, itemOrderIds, itemFoodIds, itemQuantities, itemCount,
                 foodIds, foodNames, prices);
}

void cancelOrder(int orderIds[], string orderStatuses[], int orderCount) {
    if (orderCount == 0) {
        cout << "\nThere are no confirmed orders to cancel.\n";
        return;
    }
    int requestedId = readInt("Enter the order ID to cancel: ", 1, numeric_limits<int>::max());
    int index = findOrderIndex(requestedId, orderIds, orderCount);
    if (index == -1) {
        cout << "Order " << requestedId << " was not found.\n";
    } else if (orderStatuses[index] == "Cancelled") {
        cout << "Order " << requestedId << " is already cancelled.\n";
    } else {
        orderStatuses[index] = "Cancelled";
        cout << "Order " << requestedId << " has been cancelled.\n";
    }
}

int main() {
    int foodIds[FOOD_COUNT] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    string foodNames[FOOD_COUNT] = {
        "Zinger Burger", "Cheese Pizza", "Chicken Biryani", "Beef Burger",
        "French Fries", "Chicken Shawarma", "Club Sandwich", "Pasta Alfredo",
        "Chicken Wings", "Chocolate Cake"
    };
    double prices[FOOD_COUNT] = {1200, 1500, 950, 1100, 350, 700, 650, 1250, 900, 500};
    string categories[FOOD_COUNT] = {
        "Burgers", "Pizza", "Rice", "Burgers", "Sides", "Wraps", "Sandwiches",
        "Pasta", "Sides", "Desserts"
    };

    int orderCapacity = 2;
    int orderCount = 0;
    int* orderIds = new int[orderCapacity];
    string* customerNames = new string[orderCapacity];
    string* phoneNumbers = new string[orderCapacity];
    string* addresses = new string[orderCapacity];
    double* orderTotals = new double[orderCapacity];
    string* orderStatuses = new string[orderCapacity];

    int itemCapacity = 4;
    int itemCount = 0;
    int* itemOrderIds = new int[itemCapacity];
    int* itemFoodIds = new int[itemCapacity];
    int* itemQuantities = new int[itemCapacity];
    int nextOrderId = 1001;

    bool running = true;
    while (running) {
        cout << "\n========== FOOD DELIVERY MANAGEMENT SYSTEM ==========\n";
        cout << "1. View Food Menu\n";
        cout << "2. Place New Order\n";
        cout << "3. View All Orders\n";
        cout << "4. Search Order by Order ID\n";
        cout << "5. Cancel an Order\n";
        cout << "6. Exit\n";
        cout << "=====================================================\n";

        int choice = readInt("Choose an option: ", 1, 6);
        switch (choice) {
            case 1:
                displayFoodMenu(foodIds, foodNames, prices, categories);
                break;
            case 2:
                // Order entry is implemented here so the food categories remain ordinary arrays.
                {
                    string customerName = readNonEmptyLine("Customer name: ");
                    string phoneNumber = readNonEmptyLine("Phone number: ");
                    string address = readNonEmptyLine("Delivery address: ");
                    int cartFoodIds[FOOD_COUNT];
                    int cartQuantities[FOOD_COUNT];
                    int cartItemCount = 0;
                    bool addingItems = true;

                    while (addingItems) {
                        displayFoodMenu(foodIds, foodNames, prices, categories);
                        int selectedFoodId = readInt("Enter a food ID (0 to finish): ", 0, FOOD_COUNT);
                        if (selectedFoodId == 0) {
                            addingItems = false;
                        } else {
                            int foodIndex = findFoodIndex(selectedFoodId, foodIds);
                            if (foodIndex == -1) {
                                cout << "That food ID does not exist.\n";
                            } else {
                                int quantity = readInt("Enter quantity: ", 1, 10000);
                                int existingCartIndex = -1;
                                for (int i = 0; i < cartItemCount; i++) {
                                    if (cartFoodIds[i] == selectedFoodId) {
                                        existingCartIndex = i;
                                    }
                                }
                                if (existingCartIndex != -1) {
                                    cartQuantities[existingCartIndex] += quantity;
                                    cout << "Quantity updated in your cart.\n";
                                } else if (cartItemCount < FOOD_COUNT) {
                                    cartFoodIds[cartItemCount] = selectedFoodId;
                                    cartQuantities[cartItemCount] = quantity;
                                    cartItemCount++;
                                    cout << foodNames[foodIndex] << " added to your cart.\n";
                                }
                            }
                        }
                    }

                    if (cartItemCount == 0) {
                        cout << "No items were selected. The order was not placed.\n";
                        break;
                    }

                    double subtotal = calculateSubtotal(cartFoodIds, cartQuantities,
                                                        cartItemCount, foodIds, prices);
                    double total = subtotal + DELIVERY_CHARGE;
                    cout << "\nSubtotal: $" << fixed << setprecision(2) << subtotal << '\n';
                    cout << "Delivery charge: $" << DELIVERY_CHARGE << '\n';
                    cout << "Total: $" << total << '\n';
                    cout << "1. Confirm order\n2. Cancel order\n";
                    int confirmation = readInt("Choose an option: ", 1, 2);
                    if (confirmation == 2) {
                        cout << "Order cancelled. No order record was created.\n";
                        break;
                    }

                    if (orderCount == orderCapacity) {
                        increaseOrderCapacity(orderIds, customerNames, phoneNumbers,
                                              addresses, orderTotals, orderStatuses, orderCapacity);
                    }
                    if (itemCount + cartItemCount > itemCapacity) {
                        increaseOrderItemCapacity(itemOrderIds, itemFoodIds, itemQuantities,
                                                  itemCapacity, itemCount + cartItemCount);
                    }

                    int newOrderId = nextOrderId++;
                    orderIds[orderCount] = newOrderId;
                    customerNames[orderCount] = customerName;
                    phoneNumbers[orderCount] = phoneNumber;
                    addresses[orderCount] = address;
                    orderTotals[orderCount] = total;
                    orderStatuses[orderCount] = "Confirmed";
                    orderCount++;

                    for (int i = 0; i < cartItemCount; i++) {
                        itemOrderIds[itemCount] = newOrderId;
                        itemFoodIds[itemCount] = cartFoodIds[i];
                        itemQuantities[itemCount] = cartQuantities[i];
                        itemCount++;
                    }

                    int newOrderIndex = findOrderIndex(newOrderId, orderIds, orderCount);
                    printReceipt(newOrderIndex, orderIds, customerNames, phoneNumbers,
                                 addresses, orderTotals, orderStatuses, itemOrderIds,
                                 itemFoodIds, itemQuantities, itemCount, foodIds,
                                 foodNames, prices);
                }
                break;
            case 3:
                viewAllOrders(orderIds, customerNames, orderTotals, orderStatuses, orderCount);
                break;
            case 4:
                searchOrder(orderIds, customerNames, phoneNumbers, addresses, orderTotals,
                            orderStatuses, orderCount, itemOrderIds, itemFoodIds,
                            itemQuantities, itemCount, foodIds, foodNames, prices);
                break;
            case 5:
                cancelOrder(orderIds, orderStatuses, orderCount);
                break;
            case 6:
                running = false;
                cout << "Thank you for using the Food Delivery Management System.\n";
                break;
        }
    }

    // Free every dynamic array before the program exits.
    delete[] orderIds;
    delete[] customerNames;
    delete[] phoneNumbers;
    delete[] addresses;
    delete[] orderTotals;
    delete[] orderStatuses;
    delete[] itemOrderIds;
    delete[] itemFoodIds;
    delete[] itemQuantities;

    return 0;
}
