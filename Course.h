#pragma once

#include <string>
#include <vector>

class Professor;
class Student;

class Course {
public:
    explicit Course(const std::string& name);
    Course(const std::string& name, Professor* prof);
    ~Course();

    Course(const Course&) = delete;
    Course& operator=(const Course&) = delete;

    void addTopic(const std::string& topic);
    void enrollStudent(Student* s);

    const std::string& getName() const;
    const std::vector<std::string>& getTopics() const;
    const Professor* getProfessor() const;
    const std::vector<Student*>& getStudents() const;
    int getStudentCount() const;
    static int getCount();

private:
    std::string name_;
    std::vector<std::string> topics_;
    Professor* professor_;
    std::vector<Student*> students_;
    static int count_;
};
