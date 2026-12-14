#include "UniversitySystem.h"
#include <fstream>
#include <iostream>

UniversitySystem::~UniversitySystem() {
    for (Student* s : students_) {
        delete s;
    }
    for (Course* c : courses_) {
        delete c;
    }
    for (Professor* p : professors_) {
        delete p;
    }
}

void UniversitySystem::addProfessor(Professor* prof) {
    if (prof != nullptr) {
        professors_.push_back(prof);
    }
}

void UniversitySystem::addCourse(Course* course) {
    if (course != nullptr) {
        courses_.push_back(course);
    }
}

void UniversitySystem::addStudent(Student* student) {
    if (student != nullptr) {
        students_.push_back(student);
    }
}

void UniversitySystem::enrollStudentToCourse(Student* student, Course* course) {
    if (student != nullptr && course != nullptr) {
        student->enroll(course);
        course->enrollStudent(student);
    }
}

void UniversitySystem::printAllStudents() const {
    std::cout << "\nОбщий список студентов (" << Student::getCount() << "):\n";
    if (students_.empty()) {
        std::cout << "Список пуст.\n";
        return;
    }
    int idx = 1;
    for (const Student* s : students_) {
        std::cout << idx++ << ". " << *s << "\n";
        if (!s->getCourses().empty()) {
            std::cout << "   Дисциплины: ";
            for (size_t i = 0; i < s->getCourses().size(); ++i) {
                std::cout << s->getCourses()[i]->getName()
                          << (i + 1 < s->getCourses().size() ? ", " : "");
            }
            std::cout << "\n";
        }
    }
}

void UniversitySystem::printContingentByStatus(const std::string& targetStatus) const {
    std::cout << "\nВыборка контингента: " << targetStatus << "\n";
    int found = 0;
    int totalTuition = 0;
    for (const Student* s : students_) {
        if (s->getStatus() == targetStatus) {
            ++found;
            totalTuition += s->getTuition();
            std::cout << found << ". " << *s << "\n";
        }
    }
    if (found == 0) {
        std::cout << "Студенты данного контингента не найдены.\n";
    } else {
        std::cout << "Найдено студентов: " << found
                  << ", суммарная оплата по выборке: " << totalTuition << " руб.\n";
    }
}

void UniversitySystem::printContingentByCourse(int courseIndex) const {
    if (courseIndex < 0 || courseIndex >= static_cast<int>(courses_.size())) {
        std::cout << "Некорректный номер дисциплины.\n";
        return;
    }
    const Course* c = courses_[courseIndex];
    std::cout << "\nКонтингент дисциплины \"" << c->getName() << "\" ("
              << (c->getProfessor() ? c->getProfessor()->getName() : "Преподаватель не назначен")
              << "):\n";
    if (c->getStudents().empty()) {
        std::cout << "На дисциплину пока никто не записан.\n";
        return;
    }
    int idx = 1;
    for (const Student* s : c->getStudents()) {
        std::cout << idx++ << ". " << *s << "\n";
    }
}

void UniversitySystem::printAllCourses() const {
    std::cout << "\nСписок дисциплин (" << Course::getCount() << "):\n";
    for (size_t i = 0; i < courses_.size(); ++i) {
        const Course* c = courses_[i];
        std::cout << (i + 1) << ". " << c->getName() << " ("
                  << (c->getProfessor() ? c->getProfessor()->getName() : "Без преподавателя")
                  << ") — записано студентов: " << c->getStudentCount() << "\n";
        for (const auto& topic : c->getTopics()) {
            std::cout << "   - " << topic << "\n";
        }
    }
}

void UniversitySystem::printSummary() const {
    int totalTuition = 0;
    for (const Student* s : students_) {
        totalTuition += s->getTuition();
    }
    std::cout << "\nСводная статистика учебного заведения:\n";
    std::cout << "Преподавателей: " << Professor::getCount() << "\n";
    std::cout << "Дисциплин: " << Course::getCount() << "\n";
    std::cout << Student::getStatusSummary() << "\n";
    std::cout << "Общий бюджет от платного обучения: " << totalTuition << " руб.\n";
}

bool UniversitySystem::exportReportToFile(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out.is_open()) {
        return false;
    }

    int totalTuition = 0;
    for (const Student* s : students_) {
        totalTuition += s->getTuition();
    }

    out << "ОТЧЁТ ПО КОНТИНГЕНТАМ СТУДЕНТОВ УЧЕБНОГО ЗАВЕДЕНИЯ\n\n";
    out << Student::getStatusSummary() << "\n";
    out << "Преподавателей: " << Professor::getCount() << ", Дисциплин: " << Course::getCount() << "\n";
    out << "Суммарная оплата обучения: " << totalTuition << " руб.\n\n";

    out << "Полный список студентов:\n";
    int idx = 1;
    for (const Student* s : students_) {
        out << idx++ << ". " << *s << "\n";
    }

    out.close();
    return true;
}

int UniversitySystem::getCoursesSize() const {
    return static_cast<int>(courses_.size());
}
