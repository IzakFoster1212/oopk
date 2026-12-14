#include "PaidStudent.h"

int PaidStudent::count_ = 0;

PaidStudent::PaidStudent(const std::string& name)
    : Student(name), tuition_(200000) {
    ++count_;
}

PaidStudent::PaidStudent(const std::string& name, int tuition)
    : Student(name), tuition_(tuition) {
    ++count_;
}

PaidStudent::PaidStudent(const std::string& name, const std::string& group, int tuition)
    : Student(name, group), tuition_(tuition) {
    ++count_;
}

PaidStudent::~PaidStudent() {
    --count_;
}

std::string PaidStudent::getStatus() const {
    return "Платное";
}

std::string PaidStudent::getDetails() const {
    return "Контрактная основа";
}

int PaidStudent::getTuition() const {
    return tuition_;
}

int PaidStudent::getCount() {
    return count_;
}
