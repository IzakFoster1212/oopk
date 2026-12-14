#include "BudgetStudent.h"

int BudgetStudent::count_ = 0;

BudgetStudent::BudgetStudent(const std::string& name)
    : Student(name), scholarship_(2700) {
    ++count_;
}

BudgetStudent::BudgetStudent(const std::string& name, const std::string& group, int scholarship)
    : Student(name, group), scholarship_(scholarship) {
    ++count_;
}

BudgetStudent::~BudgetStudent() {
    --count_;
}

std::string BudgetStudent::getStatus() const {
    return "Бюджет";
}

std::string BudgetStudent::getDetails() const {
    return "Стипендия: " + std::to_string(scholarship_) + " руб.";
}

int BudgetStudent::getTuition() const {
    return 0;
}

int BudgetStudent::getScholarship() const {
    return scholarship_;
}

int BudgetStudent::getCount() {
    return count_;
}
