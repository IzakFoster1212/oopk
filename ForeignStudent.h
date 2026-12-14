#pragma once

#include "Student.h"

class ForeignStudent : public Student {
public:
    ForeignStudent(const std::string& name, const std::string& country);
    ForeignStudent(const std::string& name, const std::string& country, int baseTuition);
    ForeignStudent(const std::string& name, const std::string& group, const std::string& country, int baseTuition);
    ~ForeignStudent() override;

    ForeignStudent(const ForeignStudent&) = delete;
    ForeignStudent& operator=(const ForeignStudent&) = delete;

    std::string getStatus() const override;
    std::string getDetails() const override;
    int getTuition() const override;
    const std::string& getCountry() const;
    static int getCount();

private:
    std::string country_;
    int tuition_;
    static int count_;
};
