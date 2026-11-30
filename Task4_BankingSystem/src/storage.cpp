// Saving and loading the bank as a readable text file.
//
//   CODEALPHA_BANK_CPP 1
//   N|next customer ID|next account number
//   C|customer ID|name
//   A|account number|customer ID
//   T|type|amount|other account|time        (belongs to the account above)
//
// Balances are not stored: they are rebuilt from the transactions, so the
// balance and the history can never disagree.
#include <cerrno>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <utility>

#ifdef _WIN32
#include <windows.h>
#endif

#include "bank.hpp"

namespace banking {
namespace {

constexpr const char* kHeader = "CODEALPHA_BANK_CPP 1";

bool replace_file(const std::string& source, const std::string& target)
{
#ifdef _WIN32
    return MoveFileExA(source.c_str(), target.c_str(),
                       MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
#else
    return std::rename(source.c_str(), target.c_str()) == 0;
#endif
}

std::vector<std::string> split(const std::string& line)
{
    std::vector<std::string> fields;
    std::stringstream stream(line);
    std::string field;
    while (std::getline(stream, field, '|')) {
        fields.push_back(field);
    }
    return fields;
}

long long to_number(const std::string& text)
{
    std::size_t used = 0;
    long long value = 0;
    try {
        value = std::stoll(text, &used);
    } catch (const std::exception&) {
        throw BankError("bad number");
    }
    if (used != text.size() || value < 0) {
        throw BankError("bad number");
    }
    return value;
}

int to_id(const std::string& text)
{
    const long long value = to_number(text);
    if (value > 1000000000LL) {
        throw BankError("bad number");
    }
    return static_cast<int>(value);
}

}  // namespace

void Bank::save(const std::string& path) const
{
    const std::string temporary = path + ".tmp";
    std::ofstream file(temporary, std::ios::trunc);
    file << kHeader << "\n" << "N|" << next_customer_ << "|" << next_account_ << "\n";
    for (const auto& entry : customers_) {
        file << "C|" << entry.first << "|" << entry.second.name() << "\n";
    }
    for (const auto& entry : accounts_) {
        file << "A|" << entry.first << "|" << entry.second.customer_id() << "\n";
        for (const auto& t : entry.second.history()) {
            file << "T|" << static_cast<int>(t.type()) << "|" << t.amount() << "|"
                 << t.other_account() << "|" << t.time() << "\n";
        }
    }
    file.close();
    if (!file || !replace_file(temporary, path)) {
        std::remove(temporary.c_str());
        throw BankError("The data file could not be written: " + path);
    }
}

Bank Bank::load(const std::string& path)
{
    Bank bank;
    errno = 0;
    std::ifstream file(path);
    if (!file) {
        if (errno == ENOENT) {
            return bank;
        }
        throw BankError("The data file could not be opened: " + path);
    }
    std::string line;
    int line_number = 0;
    Account* current = nullptr;
    bool has_counters = false;
    try {
        while (std::getline(file, line)) {
            ++line_number;
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            if (line_number == 1) {
                if (line != kHeader) {
                    throw BankError("bad header");
                }
                continue;
            }
            const auto f = split(line);
            if (f.size() == 3 && f[0] == "N" && !has_counters) {
                bank.next_customer_ = to_id(f[1]);
                bank.next_account_ = to_id(f[2]);
                has_counters = true;
            } else if (f.size() == 3 && f[0] == "C" && has_counters) {
                const int id = to_id(f[1]);
                if (id >= bank.next_customer_
                    || !bank.customers_.emplace(id, Customer(id, f[2])).second) {
                    throw BankError("bad customer");
                }
            } else if (f.size() == 3 && f[0] == "A" && has_counters) {
                const int number = to_id(f[1]);
                const int owner = to_id(f[2]);
                bank.customer(owner);
                const auto added = bank.accounts_.emplace(number, Account(number, owner));
                if (number >= bank.next_account_ || !added.second) {
                    throw BankError("bad account");
                }
                current = &added.first->second;
            } else if (f.size() == 5 && f[0] == "T" && current != nullptr) {
                const long long type = to_number(f[1]);
                const Cents amount = to_number(f[2]);
                const int other = to_id(f[3]);
                if (type > static_cast<int>(TransactionType::TransferOut)) {
                    throw BankError("bad transaction");
                }
                const auto kind = static_cast<TransactionType>(type);
                if (kind == TransactionType::Deposit || kind == TransactionType::TransferIn) {
                    current->credit(kind, amount, other, f[4]);
                } else {
                    current->debit(kind, amount, other, f[4]);
                }
            } else {
                throw BankError("unknown line");
            }
        }
        if (!has_counters || file.bad()) {
            throw BankError("incomplete file");
        }
    } catch (const BankError& error) {
        throw BankError("The data file is damaged (line " + std::to_string(line_number)
                        + ": " + error.what() + ")");
    }
    return bank;
}

}  // namespace banking
