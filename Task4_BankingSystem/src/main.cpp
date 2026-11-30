#include <iomanip>
#include <iostream>

#include "bank.hpp"
#include "console.hpp"

namespace {

using banking::Bank;
using banking::BankError;

// Thrown when the input stream ends, to leave the menu cleanly.
struct InputEnded {};

std::string ask_text(const std::string& prompt)
{
    if (auto text = console::line(prompt)) {
        return *text;
    }
    throw InputEnded{};
}

int ask_id(const std::string& prompt)
{
    if (auto value = console::number<int>(prompt, 0, 1000000000)) {
        return *value;
    }
    throw InputEnded{};
}

money::Cents ask_amount(const std::string& prompt)
{
    for (;;) {
        if (auto amount = money::parse(ask_text(prompt))) {
            return *amount;
        }
        std::cout << "Enter an amount such as 250 or 250.75.\n";
    }
}

void show_account(const Bank& bank, int number)
{
    const auto& account = bank.account(number);
    std::cout << "\nAccount " << number << "  Owner: "
              << bank.customer(account.customer_id()).name()
              << "  Balance: " << money::format(account.balance()) << "\n";
    const auto recent = account.recent(10);
    if (recent.empty()) {
        std::cout << "No transactions yet.\n";
        return;
    }
    std::cout << "Latest transactions (newest first):\n";
    for (const auto& t : recent) {
        std::cout << "  " << t.time() << "  " << std::left << std::setw(13)
                  << banking::type_name(t.type()) << std::right << std::setw(14)
                  << money::format(t.amount()) << "  balance "
                  << money::format(t.balance_after());
        if (t.other_account() != 0) {
            std::cout << "  (account " << t.other_account() << ")";
        }
        std::cout << "\n";
    }
}

void show_customer(const Bank& bank, int id)
{
    std::cout << "\nCustomer " << id << ": " << bank.customer(id).name() << "\n";
    const auto owned = bank.accounts_of(id);
    if (owned.empty()) {
        std::cout << "No accounts.\n";
    }
    for (const auto* account : owned) {
        std::cout << "  Account " << account->number() << "  balance "
                  << money::format(account->balance()) << "\n";
    }
}

// Runs one menu choice. Returns true if the data changed.
bool handle(Bank& bank, int choice)
{
    switch (choice) {
    case 1: {
        const int id = bank.add_customer(ask_text("Customer name: "));
        std::cout << "Customer created with ID " << id << ".\n";
        return true;
    }
    case 2: {
        const int id = ask_id("Customer ID: ");
        bank.customer(id);
        const int number = bank.open_account(id, ask_amount("Opening deposit (0 or more): "));
        std::cout << "Account " << number << " opened.\n";
        return true;
    }
    case 3:
    case 4: {
        const int number = ask_id("Account number: ");
        bank.account(number);
        const auto amount = ask_amount("Amount: ");
        if (choice == 3) {
            bank.deposit(number, amount);
        } else {
            bank.withdraw(number, amount);
        }
        std::cout << "New balance: " << money::format(bank.account(number).balance()) << "\n";
        return true;
    }
    case 5: {
        const int from = ask_id("From account: ");
        bank.account(from);
        const int to = ask_id("To account: ");
        bank.account(to);
        bank.transfer(from, to, ask_amount("Amount: "));
        std::cout << "Transfer completed.\n";
        return true;
    }
    case 6:
        show_account(bank, ask_id("Account number: "));
        return false;
    case 7:
        show_customer(bank, ask_id("Customer ID: "));
        return false;
    case 8: {
        const int id = ask_id("Customer ID: ");
        bank.customer(id);
        bank.rename_customer(id, ask_text("New name: "));
        std::cout << "Name changed.\n";
        return true;
    }
    default: {
        bank.close_account(ask_id("Account number to close: "));
        std::cout << "Account closed.\n";
        return true;
    }
    }
}

}  // namespace

int main(int argc, char** argv)
{
    const std::string path = argc > 1 ? argv[1] : "bank.db";
    Bank bank;
    try {
        bank = Bank::load(path);
    } catch (const BankError& error) {
        // Stop here so that a damaged file is never overwritten.
        std::cerr << error.what() << "\n";
        return 1;
    }
    for (;;) {
        std::cout << "\n=== Banking System ===\n"
                     "1. New customer      6. Account details\n"
                     "2. Open account      7. Customer overview\n"
                     "3. Deposit           8. Rename customer\n"
                     "4. Withdraw          9. Close account\n"
                     "5. Transfer          0. Exit\n";
        const auto choice = console::number<int>("Choose: ", 0, 9);
        if (!choice || *choice == 0) {
            break;
        }
        try {
            if (handle(bank, *choice)) {
                try {
                    bank.save(path);
                } catch (const BankError& error) {
                    std::cout << "The change was NOT saved. " << error.what() << "\n";
                    bank = Bank::load(path);
                }
            }
        } catch (const BankError& error) {
            std::cout << error.what() << "\n";
        } catch (const InputEnded&) {
            break;
        }
    }
    std::cout << "Goodbye.\n";
    return 0;
}
