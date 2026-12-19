#include <iostream>
#include <iomanip>
#include <string>
#include <vector>

std::vector<std::string> menu() {
    return {
        "Keema Noodles (Chicken)",
        "Fried Momo Paneer",
        "Veg. Fried Rice",
        "Grilled Chicken Breast",
        "Vegetable Chow Mein",
        "Egg Chow Mein",
        "Chau Chau Sadheko",
        "Thukpa (Veg/Chicken)",
        "Classic Plain Veg Burger",
        "Daal Fry",
        "Chicken Steamed Mo:Mo",
        "Chicken Chow Mein",
        "Mushroom Soup",
        "Mutter Paneer",
        "Chicken Kothey Mo:Mo",
        "Chicken Chili Mo:Mo",
        "Peanut / Bhattamas Sadheko",
        "Chicken Tikka Masala",
        "Chicken Biryani",
        "Sekuwa",
        "Duck Chhoila"
    };
}

void show_menu(const std::vector<std::string>& food,
               const std::vector<double>& prices) {
    std::cout << "Welcome to the Codedex Restro!\n"
              << "Choose items from the menu (enter 0 to finish):\n";

    for (std::size_t i = 0; i < food.size(); i++) {
        std::cout << i + 1 << ". " << food[i]
                  << " - $" << prices[i] << '\n';
    }
}

double order(const std::vector<std::string>& food,
             const std::vector<double>& prices) {
    double subtotal = 0.0;
    int item_number;

    show_menu(food, prices);

    while (true) {
        std::cout << "\nEnter an item number (0 to finish): ";
        std::cin >> item_number;

        if (item_number == 0) {
            break;
        }

        if (item_number < 1 ||
            item_number > static_cast<int>(food.size())) {
            std::cout << "Invalid item number. Try again.\n";
            continue;
        }

        int quantity;
        std::cout << "Enter quantity: ";
        std::cin >> quantity;

        if (quantity <= 0) {
            std::cout << "Quantity must be greater than 0.\n";
            continue;
        }

        int index = item_number - 1;
        double item_total = prices[index] * quantity;
        subtotal += item_total;

        std::cout << quantity << " x " << food[index]
                  << " added: $" << item_total << '\n';
    }

    return subtotal;
}

double tips_menu() {
    double percentage;

    std::cout << "\nChoose a tip percentage:\n"
              << "1. 15%\n"
              << "2. 20%\n"
              << "3. 25%\n"
              << "4. Custom percentage\n"
              << "Enter your choice: ";

    int choice;
    std::cin >> choice;

    if (choice == 1) {
        percentage = 15;
    } else if (choice == 2) {
        percentage = 20;
    } else if (choice == 3) {
        percentage = 25;
    } else {
        std::cout << "Enter a custom percentage: ";
        std::cin >> percentage;
    }

    return percentage;
}

double tips_calculator(double bill, double percentage) {
    return bill * percentage / 100.0;
}

int main() {
    std::vector<std::string> food = menu();
    std::vector<double> prices = {
        12.00, 10.00, 9.00, 16.00, 11.00, 10.00, 8.00,
        12.00, 9.00, 10.00, 11.00, 11.00, 7.00, 13.00,
        12.00, 12.00, 8.00, 16.00, 15.00, 14.00, 17.00
    };

    double subtotal = order(food, prices);
    double percentage = tips_menu();
    double tip = tips_calculator(subtotal, percentage);

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\nSubtotal: $" << subtotal
              << "\nTip (" << percentage << "%): $" << tip
              << "\nTotal: $" << subtotal + tip << '\n';

    return 0;
}
