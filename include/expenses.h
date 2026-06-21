#ifndef EXPENSES_H
#define EXPENSES_H

#include <string>
#include <vector>
#include <concepts>
#include <ranges>
#include <algorithm>
#include <functional>
#include <sstream>
#include <numeric>
#include <iomanip>
#include <tuple>
#include <utility>

#include <iterator>

struct Expense {
    std::string date;     
    std::string category; 
    std::string detail;
    double amount{0.0};
};

using ExpenseList = std::vector<Expense>;

template<class T>
concept ExpenseExporter = requires (T exporter, const ExpenseList& expenses) {
    { exporter.export_expenses(expenses) } -> std::same_as<std::string>;
};

using ExportFunction = std::function<std::string(const ExpenseList&)>;

template<class R, class Cmp>
concept SortStrategy = 
    std::ranges::random_access_range<std::remove_cvref_t<R>> &&
    std::sortable<std::ranges::iterator_t<std::remove_cvref_t<R>>, Cmp>;

void sort_with(auto& values, auto cmp)
requires SortStrategy<decltype(values), decltype(cmp)> {
    std::ranges::sort(values, cmp);
}

struct CsvExporter {
    std::string export_expenses(const ExpenseList& expenses) const {
        std::ostringstream ss;
        ss << "date, category, detail, amount\n";
        for (const auto& e : expenses) {
            ss << e.date << ", " << e.category << ", " << e.detail << ", " 
               << std::fixed << std::setprecision(2) << e.amount << "\n";
        }
        return ss.str();
    }
};

struct JsonExporter {
    std::string export_expenses(const ExpenseList& expenses) const {
        std::ostringstream ss;
        ss << "[\n";
        for (size_t i = 0; i < expenses.size(); ++i) {
            const auto& e = expenses[i];
            ss << "  {\n"
               << "    \"date\": \"" << e.date << "\",\n"
               << "    \"category\": \"" << e.category << "\",\n"
               << "    \"detail\": \"" << e.detail << "\",\n"
               << "    \"amount\": " << std::fixed << std::setprecision(2) << e.amount << "\n"
               << "  }";
            if (i + 1 < expenses.size()) ss << ",";
            ss << "\n";
        }
        ss << "]";
        return ss.str();
    }
};

struct TextExporter {
    std::string export_expenses(const ExpenseList& expenses) const {
        std::ostringstream ss;
        ss << "Reporte de Gastos\n";
        for (const auto& e : expenses) {
            ss << "[" << e.date << "] (" << e.category << ") " << e.detail 
               << " -> $" << std::fixed << std::setprecision(2) << e.amount << "\n";
        }
        return ss.str();
    }
};

template<ExpenseExporter Inner>
struct AuditedExporter {
    Inner inner;
    std::string export_expenses(const ExpenseList& expenses) const {
        std::string base = inner.export_expenses(expenses);
        return "[audit] Log: Exporting " + std::to_string(expenses.size()) + " records.\n" + base;
    }
};

template<ExpenseExporter Inner>
struct SummaryExporter {
    Inner inner;
    std::string export_expenses(const ExpenseList& expenses) const {
        std::string base = inner.export_expenses(expenses);
        double total = std::accumulate(expenses.begin(), expenses.end(), 0.0, 
            [](double sum, const Expense& e) { return sum + e.amount; });
        
        std::ostringstream ss;
        ss << std::fixed << std::setprecision(2) << total;
        return base + "\n[summary] total amount: " + ss.str() + "\n";
    }
};

template<ExpenseExporter E, class... Args>
ExportFunction make_exporter(Args&&... args) {
    return [exporter = E(std::forward<Args>(args)...)](const ExpenseList& expenses) {
        return exporter.export_expenses(expenses);
    };
}

#endif