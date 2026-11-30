// Customers, accounts and transactions of a small bank.
#pragma once

#include <map>
#include <stdexcept>
#include <string>
#include <vector>

#include "money.hpp"

namespace banking {

using money::Cents;

// Every rejected operation throws this and leaves the bank unchanged.
class BankError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

enum class TransactionType { Deposit, Withdrawal, TransferIn, TransferOut };

const char* type_name(TransactionType type);

class Transaction {
public:
    Transaction(TransactionType type, Cents amount, Cents balance_after, int other_account,
                std::string time);

    TransactionType type() const { return type_; }
    Cents amount() const { return amount_; }
    Cents balance_after() const { return balance_after_; }
    int other_account() const { return other_account_; }  // 0 if not a transfer
    const std::string& time() const { return time_; }

private:
    TransactionType type_;
    Cents amount_;
    Cents balance_after_;
    int other_account_;
    std::string time_;
};

class Customer {
public:
    Customer(int id, std::string name);

    int id() const { return id_; }
    const std::string& name() const { return name_; }
    void rename(const std::string& name);

private:
    int id_;
    std::string name_;
};

class Account {
public:
    Account(int number, int customer_id);

    int number() const { return number_; }
    int customer_id() const { return customer_id_; }
    Cents balance() const { return balance_; }
    const std::vector<Transaction>& history() const { return history_; }
    // The newest transactions first.
    std::vector<Transaction> recent(std::size_t count) const;

    void check_credit(Cents amount) const;  // throws if it cannot be added
    void check_debit(Cents amount) const;   // throws if it cannot be taken
    void credit(TransactionType type, Cents amount, int other, const std::string& time);
    void debit(TransactionType type, Cents amount, int other, const std::string& time);

private:
    int number_;
    int customer_id_;
    Cents balance_ = 0;
    std::vector<Transaction> history_;
};

class Bank {
public:
    static constexpr int kFirstCustomer = 1;
    static constexpr int kFirstAccount = 1001;

    int add_customer(const std::string& name);
    void rename_customer(int id, const std::string& name);
    int open_account(int customer_id, Cents opening_deposit = 0);
    void close_account(int number);  // only when the balance is zero

    void deposit(int number, Cents amount);
    void withdraw(int number, Cents amount);
    void transfer(int from, int to, Cents amount);

    const Customer& customer(int id) const;
    const Account& account(int number) const;
    std::vector<const Account*> accounts_of(int customer_id) const;

    // load() of a missing file gives an empty bank; a damaged file throws.
    static Bank load(const std::string& path);
    void save(const std::string& path) const;

private:
    Account& mutable_account(int number);

    std::map<int, Customer> customers_;
    std::map<int, Account> accounts_;
    int next_customer_ = kFirstCustomer;
    int next_account_ = kFirstAccount;  // closed numbers are never used again
};

}  // namespace banking
