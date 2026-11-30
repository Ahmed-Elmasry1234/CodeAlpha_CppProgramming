#include "bank.hpp"

#include <ctime>
#include <utility>

namespace banking {
namespace {

std::string now()
{
    const std::time_t seconds = std::time(nullptr);
    char text[32];
    std::strftime(text, sizeof text, "%Y-%m-%d %H:%M:%S", std::localtime(&seconds));
    return text;
}

std::string checked_name(const std::string& name)
{
    constexpr std::size_t kMaxLength = 60;
    bool visible = false;
    for (unsigned char c : name) {
        if (c < 32 || c == 127 || c == '|') {
            throw BankError("The name cannot contain '|' or control characters.");
        }
        visible = visible || c != ' ';
    }
    if (!visible || name.size() > kMaxLength) {
        throw BankError("The name must have 1 to 60 characters.");
    }
    return name;
}

}  // namespace

const char* type_name(TransactionType type)
{
    switch (type) {
    case TransactionType::Deposit:
        return "Deposit";
    case TransactionType::Withdrawal:
        return "Withdrawal";
    case TransactionType::TransferIn:
        return "Transfer in";
    case TransactionType::TransferOut:
        return "Transfer out";
    }
    return "Unknown";
}

Transaction::Transaction(TransactionType type, Cents amount, Cents balance_after,
                         int other_account, std::string time)
    : type_(type),
      amount_(amount),
      balance_after_(balance_after),
      other_account_(other_account),
      time_(std::move(time))
{
}

Customer::Customer(int id, std::string name) : id_(id), name_(checked_name(name)) {}

void Customer::rename(const std::string& name) { name_ = checked_name(name); }

Account::Account(int number, int customer_id) : number_(number), customer_id_(customer_id) {}

std::vector<Transaction> Account::recent(std::size_t count) const
{
    std::vector<Transaction> newest;
    for (auto it = history_.rbegin(); it != history_.rend() && newest.size() < count; ++it) {
        newest.push_back(*it);
    }
    return newest;
}

void Account::check_credit(Cents amount) const
{
    if (amount <= 0 || amount > money::kMax) {
        throw BankError("The amount must be more than zero.");
    }
    if (balance_ > money::kMax - amount) {
        throw BankError("This would pass the maximum balance.");
    }
}

void Account::check_debit(Cents amount) const
{
    if (amount <= 0 || amount > money::kMax) {
        throw BankError("The amount must be more than zero.");
    }
    if (amount > balance_) {
        throw BankError("Not enough money in account " + std::to_string(number_) + ".");
    }
}

void Account::credit(TransactionType type, Cents amount, int other, const std::string& time)
{
    check_credit(amount);
    history_.emplace_back(type, amount, balance_ + amount, other, time);
    balance_ += amount;
}

void Account::debit(TransactionType type, Cents amount, int other, const std::string& time)
{
    check_debit(amount);
    history_.emplace_back(type, amount, balance_ - amount, other, time);
    balance_ -= amount;
}

int Bank::add_customer(const std::string& name)
{
    const int id = next_customer_;
    customers_.emplace(id, Customer(id, name));
    ++next_customer_;
    return id;
}

void Bank::rename_customer(int id, const std::string& name)
{
    const auto it = customers_.find(id);
    if (it == customers_.end()) {
        throw BankError("No customer has ID " + std::to_string(id) + ".");
    }
    it->second.rename(name);
}

int Bank::open_account(int customer_id, Cents opening_deposit)
{
    customer(customer_id);  // must exist
    if (opening_deposit < 0 || opening_deposit > money::kMax) {
        throw BankError("The opening deposit is not valid.");
    }
    const int number = next_account_;
    Account account(number, customer_id);
    if (opening_deposit > 0) {
        account.credit(TransactionType::Deposit, opening_deposit, 0, now());
    }
    accounts_.emplace(number, std::move(account));
    ++next_account_;
    return number;
}

void Bank::close_account(int number)
{
    if (account(number).balance() != 0) {
        throw BankError("Withdraw or transfer the balance before closing the account.");
    }
    accounts_.erase(number);
}

void Bank::deposit(int number, Cents amount)
{
    mutable_account(number).credit(TransactionType::Deposit, amount, 0, now());
}

void Bank::withdraw(int number, Cents amount)
{
    mutable_account(number).debit(TransactionType::Withdrawal, amount, 0, now());
}

void Bank::transfer(int from, int to, Cents amount)
{
    if (from == to) {
        throw BankError("Choose two different accounts.");
    }
    Account& source = mutable_account(from);
    Account& target = mutable_account(to);
    // Check both sides first, so a transfer can never be half done.
    source.check_debit(amount);
    target.check_credit(amount);
    const std::string time = now();
    source.debit(TransactionType::TransferOut, amount, to, time);
    target.credit(TransactionType::TransferIn, amount, from, time);
}

const Customer& Bank::customer(int id) const
{
    const auto it = customers_.find(id);
    if (it == customers_.end()) {
        throw BankError("No customer has ID " + std::to_string(id) + ".");
    }
    return it->second;
}

const Account& Bank::account(int number) const
{
    const auto it = accounts_.find(number);
    if (it == accounts_.end()) {
        throw BankError("No account has number " + std::to_string(number) + ".");
    }
    return it->second;
}

Account& Bank::mutable_account(int number)
{
    return const_cast<Account&>(account(number));
}

std::vector<const Account*> Bank::accounts_of(int customer_id) const
{
    customer(customer_id);
    std::vector<const Account*> owned;
    for (const auto& entry : accounts_) {
        if (entry.second.customer_id() == customer_id) {
            owned.push_back(&entry.second);
        }
    }
    return owned;
}

}  // namespace banking
