#pragma once

#include <iostream>
#include <string>
#include <vector>

class Course;

class Student {
public:
    explicit Student(const std::string& name);
    Student(const std::string& name, const std::string& group);
    virtual ~Student();

    Student(const Student&) = delete;
    Student& operator=(const Student&) = delete;

    void enroll(Course* c);
    const std::string& getName() const;
    const std::string& getGroup() const;
    const std::vector<Course*>& getCourses() const;
    int getCourseCount() const;

    virtual std::string getStatus() const = 0;
    virtual std::string getDetails() const = 0;
    virtual int getTuition() const = 0;

    static int getCount();
    static std::string getStatusSummary();

    friend std::ostream& operator<<(std::ostream& out, const Student& s);

private:
    static int count_;
    std::string name_;
    std::string group_;
    std::vector<Course*> courses_;
};
