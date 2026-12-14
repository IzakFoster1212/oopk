#include "Professor.h"

int Professor::count_ = 0;

Professor::Professor(const std::string& name)
    : name_(name), department_("Общая кафедра") {
    ++count_;
}

Professor::Professor(const std::string& name, const std::string& department)
    : name_(name), department_(department) {
    ++count_;
}

Professor::~Professor() {
    --count_;
}

const std::string& Professor::getName() const {
    return name_;
}

const std::string& Professor::getDepartment() const {
    return department_;
}

int Professor::getCount() {
    return count_;
}
