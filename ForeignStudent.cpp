#include "ForeignStudent.h"

int ForeignStudent::count_ = 0;

ForeignStudent::ForeignStudent(const std::string& name, const std::string& country)
    : Student(name), country_(country), tuition_(300000) {
    ++count_;
}

ForeignStudent::ForeignStudent(const std::string& name, const std::string& country, int baseTuition)
    : Student(name), country_(country), tuition_(static_cast<int>(baseTuition * 1.5)) {
    ++count_;
}

ForeignStudent::ForeignStudent(const std::string& name, const std::string& group, const std::string& country, int baseTuition)
    : Student(name, group), country_(country), tuition_(static_cast<int>(baseTuition * 1.5)) {
    ++count_;
}

ForeignStudent::~ForeignStudent() {
    --count_;
}

std::string ForeignStudent::getStatus() const {
    return "Иностранный";
}

std::string ForeignStudent::getDetails() const {
    return "Страна: " + country_;
}

int ForeignStudent::getTuition() const {
    return tuition_;
}

const std::string& ForeignStudent::getCountry() const {
    return country_;
}

int ForeignStudent::getCount() {
    return count_;
}
