#pragma once

#include <string>
#include <vector>
#include "Professor.h"
#include "Course.h"
#include "Student.h"

class UniversitySystem {
public:
    UniversitySystem() = default;
    ~UniversitySystem();

    UniversitySystem(const UniversitySystem&) = delete;
    UniversitySystem& operator=(const UniversitySystem&) = delete;

    void addProfessor(Professor* prof);
    void addCourse(Course* course);
    void addStudent(Student* student);
    void enrollStudentToCourse(Student* student, Course* course);

    void printAllStudents() const;
    void printContingentByStatus(const std::string& targetStatus) const;
    void printContingentByCourse(int courseIndex) const;
    void printAllCourses() const;
    void printSummary() const;
    bool exportReportToFile(const std::string& filename) const;

    int getCoursesSize() const;

private:
    std::vector<Professor*> professors_;
    std::vector<Course*> courses_;
    std::vector<Student*> students_;
};
