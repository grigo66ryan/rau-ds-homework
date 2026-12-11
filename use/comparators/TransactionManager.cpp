#include <map>
#include <set>
#include <vector>
#include <string>
#include <cassert>

class Transaction {
public:
    std::string category;
    double amount;
    int timestamp;

    Transaction(const std::string& category, double amount, int timestamp)
        : category(category), amount(amount), timestamp(timestamp) {}

    bool operator<(const Transaction& other) const {
        if (category != other.category) return category < other.category;
        return timestamp < other.timestamp;
    }
};

class TransactionManager {
private:
    std::map<std::string, std::set<Transaction>> transactions;

public:
    void addTransaction(const Transaction& t) {
        transactions[t.category].insert(t);
    }

    double getTotalByCategory(const std::string& category) const {
        auto it = transactions.find(category);
        if (it == transactions.end()) return 0.0;
        double total = 0;
        for (const Transaction& t : it->second) {
            total += t.amount;
        }
        return total;
    }

    double getTotalByCategoryInTimeRange(const std::string& category, int start, int end) const {
        auto it = transactions.find(category);
        if (it == transactions.end() || start > end) return 0.0;
        double total = 0;
        auto first = it->second.lower_bound(Transaction(category, 0, start));
        auto last = it->second.upper_bound(Transaction(category, 0, end));
        for (auto pos = first; pos != last; ++pos) {
            total += pos->amount;
        }
        return total;
    }

    std::vector<std::string> getAllCategories() const {
        std::vector<std::string> result;
        for (auto it = transactions.begin(); it != transactions.end(); ++it) {
            result.push_back(it->first);
        }
        return result;
    }
};

int main() {
    TransactionManager manager;
    assert(manager.getAllCategories().empty());
    assert(manager.getTotalByCategory("Food") == 0.0);
    manager.addTransaction(Transaction("Food", 50.0, 1000));
    manager.addTransaction(Transaction("Transport", 20.0, 1001));
    manager.addTransaction(Transaction("Food", 30.0, 1002));
    manager.addTransaction(Transaction("Food", 25.0, 1500));
    assert(manager.getTotalByCategory("Food") == 105.0);
    assert(manager.getTotalByCategory("Transport") == 20.0);
    assert(manager.getTotalByCategoryInTimeRange("Food", 1000, 1002) == 80.0);
    assert(manager.getTotalByCategoryInTimeRange("Food", 1002, 1002) == 30.0);
    assert(manager.getTotalByCategoryInTimeRange("Food", 1001, 1499) == 30.0);
    assert(manager.getTotalByCategoryInTimeRange("Food", 0, 999) == 0.0);
    assert(manager.getTotalByCategoryInTimeRange("Food", 2000, 1000) == 0.0);
    assert(manager.getTotalByCategoryInTimeRange("Other", 0, 2000) == 0.0);
    assert((manager.getAllCategories() == std::vector<std::string>{"Food", "Transport"}));

    manager.addTransaction(Transaction("Food", 50.0, 1000));
    assert(manager.getTotalByCategory("Food") == 105.0);
    manager.addTransaction(Transaction("Food", -5.0, 1600));
    assert(manager.getTotalByCategory("Food") == 100.0);
    return 0;
}
