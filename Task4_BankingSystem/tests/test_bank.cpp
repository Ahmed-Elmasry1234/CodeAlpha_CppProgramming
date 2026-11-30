#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>

#include "bank.hpp"

static int checks = 0;
#define CHECK(condition)                                                              \
    do {                                                                              \
        ++checks;                                                                     \
        if (!(condition)) {                                                           \
            std::cerr << "FAILED " << __FILE__ << ":" << __LINE__ << ": " #condition "\n"; \
            std::exit(1);                                                             \
        }                                                                             \
    } while (0)

template <typename F>
static bool rejected(F action)
{
    try {
        action();
    } catch (const banking::BankError&) {
        return true;
    }
    return false;
}

static const char* const kPath = "test_bank.db";

static bool damaged(const std::string& content)
{
    std::ofstream(kPath) << content;
    return rejected([] { banking::Bank::load(kPath); });
}

int main()
{
    CHECK(money::parse("12.5") == 1250);
    CHECK(money::parse("0.05") == 5);
    CHECK(money::format(5) == "0.05");
    CHECK(money::format(123450) == "1234.50");
    for (const char* wrong : {"", "-1", "1.234", "1.", "abc", "1,5", "99999999999999999999"}) {
        CHECK(!money::parse(wrong));
    }

    banking::Bank bank;
    const int mona = bank.add_customer("Mona Ali");
    const int karim = bank.add_customer("Karim Samy");
    CHECK(rejected([&] { bank.add_customer("  "); }));
    CHECK(rejected([&] { bank.add_customer("A|B"); }));
    CHECK(rejected([&] { bank.open_account(999); }));
    CHECK(rejected([&] { bank.open_account(mona, -5); }));

    const int a = bank.open_account(mona, 10000);
    const int b = bank.open_account(karim);
    CHECK(a == banking::Bank::kFirstAccount && b == a + 1);
    bank.deposit(a, 500);
    bank.withdraw(a, 250);
    CHECK(bank.account(a).balance() == 10250);
    CHECK(rejected([&] { bank.withdraw(a, 10251); }));
    CHECK(rejected([&] { bank.deposit(a, 0); }));
    CHECK(rejected([&] { bank.deposit(9, 10); }));

    bank.transfer(a, b, 250);
    CHECK(bank.account(a).balance() == 10000 && bank.account(b).balance() == 250);
    CHECK(rejected([&] { bank.transfer(a, a, 1); }));
    CHECK(rejected([&] { bank.transfer(a, 9, 1); }));
    CHECK(rejected([&] { bank.transfer(b, a, 251); }));

    // A transfer that fails on the receiving side changes neither account.
    const int full = bank.open_account(karim, money::kMax);
    CHECK(rejected([&] { bank.transfer(a, full, 1); }));
    CHECK(bank.account(a).balance() == 10000);
    CHECK(bank.account(a).history().size() == 4);

    const auto recent = bank.account(a).recent(2);
    CHECK(recent.size() == 2);
    CHECK(recent[0].type() == banking::TransactionType::TransferOut);
    CHECK(recent[0].other_account() == b);
    CHECK(recent[1].type() == banking::TransactionType::Withdrawal);

    bank.rename_customer(mona, "Mona A. Ali");
    CHECK(bank.customer(mona).name() == "Mona A. Ali");
    CHECK(bank.accounts_of(karim).size() == 2);
    CHECK(rejected([&] { bank.close_account(b); }));
    bank.withdraw(full, money::kMax);
    bank.close_account(full);
    CHECK(rejected([&] { bank.account(full); }));

    std::remove(kPath);
    bank.save(kPath);
    bank.save(kPath);
    banking::Bank loaded = banking::Bank::load(kPath);
    CHECK(loaded.customer(mona).name() == "Mona A. Ali");
    CHECK(loaded.account(a).balance() == 10000);
    CHECK(loaded.account(a).history().size() == 4);
    CHECK(loaded.account(b).history()[0].other_account() == a);
    CHECK(loaded.open_account(mona) == full + 1);  // closed numbers are not reused

    const std::string head = "CODEALPHA_BANK_CPP 1\nN|2|1002\nC|1|Name\n";
    CHECK(damaged("wrong\n"));
    CHECK(damaged(head + "A|1001|7\n"));
    CHECK(damaged(head + "A|1001|1\nT|1|50|0|time\n"));   // overdraft
    CHECK(damaged(head + "A|1001|1\nT|9|50|0|time\n"));   // unknown type
    CHECK(damaged(head + "A|1001|1\nT|0|abc|0|time\n"));
    std::remove(kPath);
    // A missing file is a new, empty bank.
    CHECK(rejected([] { banking::Bank::load(kPath).customer(1); }));

    std::cout << "All " << checks << " banking checks passed.\n";
}
