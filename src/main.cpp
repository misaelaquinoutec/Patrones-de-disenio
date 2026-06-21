#include "expenses.h"
#include <iostream>

int main() {
    ExpenseList expenses{
        {"2026-06-03", "transport", "bus ticket", 3.20},
        {"2026-06-01", "books", "C++ Guide", 45.00},
        {"2026-06-02", "food", "lunch", 18.50}
    };

    std::cout << "--- Ordenando por monto descendente ---\n";
    sort_with(expenses, [](const Expense& a, const Expense& b) {
        return a.amount > b.amount;
    });

    auto pipeline = AuditedExporter{
        SummaryExporter{
            CsvExporter{}
        }
    };

    std::string output = pipeline.export_expenses(expenses);
    std::cout << output << std::endl;

    return 0;
}