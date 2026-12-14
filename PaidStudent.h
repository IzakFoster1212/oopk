#pragma once

#include "Student.h"

class PaidStudent : public Student {
public:
    explicit PaidStudent(const std::string& name);
    PaidStudent(const std::string& name, int tuition);
    PaidStudent(const std::string& name, const std::string& group, int tuition);
    ~PaidStudent() override;

    PaidStudent(const PaidStudent&) = delete;
    PaidStudent& operator=(const PaidStudent&) = delete;

    std::string getStatus() const override;
    std::string getDetails() const override;
    int getTuition() const override;
    static int getCount();

private:
    int tuition_;
    static int count_;
};
