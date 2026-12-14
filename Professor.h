#pragma once

#include <string>

class Professor {
public:
    explicit Professor(const std::string& name);
    Professor(const std::string& name, const std::string& department);
    ~Professor();

    Professor(const Professor&) = delete;
    Professor& operator=(const Professor&) = delete;

    const std::string& getName() const;
    const std::string& getDepartment() const;
    static int getCount();

private:
    std::string name_;
    std::string department_;
    static int count_;
};
