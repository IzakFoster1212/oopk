#include "Student.h"
#include "Course.h"
#include "BudgetStudent.h"
#include "PaidStudent.h"
#include "ForeignStudent.h"

int Student::count_ = 0;

Student::Student(const std::string& name)
    : name_(name), group_("ИВТ-101") {
    ++count_;
}

Student::Student(const std::string& name, const std::string& group)
    : name_(name), group_(group) {
    ++count_;
}

Student::~Student() {
    --count_;
}

void Student::enroll(Course* c) {
    if (c == nullptr) {
        return;
    }
    for (const Course* existing : courses_) {
        if (existing == c) {
            return;
        }
    }
    courses_.push_back(c);
}

const std::string& Student::getName() const {
    return name_;
}

const std::string& Student::getGroup() const {
    return group_;
}

const std::vector<Course*>& Student::getCourses() const {
    return courses_;
}

int Student::getCourseCount() const {
    return static_cast<int>(courses_.size());
}

int Student::getCount() {
    return count_;
}

std::string Student::getStatusSummary() {
    return "Всего студентов: " + std::to_string(getCount())
         + " (Бюджет: " + std::to_string(BudgetStudent::getCount())
         + ", Платное: " + std::to_string(PaidStudent::getCount())
         + ", Иностранные: " + std::to_string(ForeignStudent::getCount()) + ")";
}

std::ostream& operator<<(std::ostream& out, const Student& s) {
    out << s.getName() << " [Группа: " << s.getGroup()
        << ", Контингент: " << s.getStatus()
        << ", " << s.getDetails()
        << ", Оплата: " << s.getTuition() << " руб.]";
    return out;
}
