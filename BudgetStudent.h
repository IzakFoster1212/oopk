#pragma once

#include "Student.h"

class BudgetStudent : public Student {
public:
    explicit BudgetStudent(const std::string& name);
    BudgetStudent(const std::string& name, const std::string& group, int scholarship);
    ~BudgetStudent() override;

    BudgetStudent(const BudgetStudent&) = delete;
    BudgetStudent& operator=(const BudgetStudent&) = delete;

    std::string getStatus() const override;
    std::string getDetails() const override;
    int getTuition() const override;
    int getScholarship() const;
    static int getCount();

private:
    int scholarship_;
    static int count_;
};
