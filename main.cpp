#include <iostream>
#include <limits>
#include <string>
#include "UniversitySystem.h"
#include "Professor.h"
#include "Course.h"
#include "BudgetStudent.h"
#include "PaidStudent.h"
#include "ForeignStudent.h"

#ifdef _WIN32
#include <windows.h>
#endif

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    UniversitySystem system;

    Professor* prof1 = new Professor("Проф. Иванов И.И.", "Кафедра информатики");
    Professor* prof2 = new Professor("Проф. Петрова А.С."); 
    system.addProfessor(prof1);
    system.addProfessor(prof2);

    Course* oop = new Course("Объектно-ориентированное программирование", prof1);
    oop->addTopic("Инкапсуляция и классы");
    oop->addTopic("Наследование и полиморфизм");
    oop->addTopic("Виртуальные функции и статические члены");

    Course* math = new Course("Высшая математика", prof2);
    math->addTopic("Пределы и непрерывность");
    math->addTopic("Дифференциальное исчисление");

    Course* phys = new Course("Физика", prof1);
    phys->addTopic("Механика");
    phys->addTopic("Электромагнетизм");

    system.addCourse(oop);
    system.addCourse(math);
    system.addCourse(phys);

    Student* s1 = new BudgetStudent("Смирнова Алиса", "ИВТ-201", 3200);
    Student* s2 = new PaidStudent("Кузнецов Борис", "ИВТ-201", 210000);
    Student* s3 = new BudgetStudent("Орлов Чарли"); 
    Student* s4 = new ForeignStudent("Ли Вэй", "ИВТ-202", "Китай", 200000);
    Student* s5 = new PaidStudent("Соколова Елена"); 

    system.addStudent(s1);
    system.addStudent(s2);
    system.addStudent(s3);
    system.addStudent(s4);
    system.addStudent(s5);

    system.enrollStudentToCourse(s1, oop);
    system.enrollStudentToCourse(s1, math);
    system.enrollStudentToCourse(s2, phys);
    system.enrollStudentToCourse(s3, oop);
    system.enrollStudentToCourse(s3, phys);
    system.enrollStudentToCourse(s4, oop);
    system.enrollStudentToCourse(s5, math);

    int choice = -1;
    while (choice != 0) {
        std::cout << "\nСистема управления контингентами студентов\n";
        std::cout << "1. Показать общий список студентов\n";
        std::cout << "2. Выбрать контингент по форме обучения (Бюджет / Платное / Иностранный)\n";
        std::cout << "3. Выбрать контингент по учебной дисциплине\n";
        std::cout << "4. Показать список дисциплин и преподавателей\n";
        std::cout << "5. Добавить нового студента\n";
        std::cout << "6. Показать сводную статистику\n";
        std::cout << "7. Сохранить отчёт в файл report.txt\n";
        std::cout << "0. Выход\n";
        std::cout << "Выберите пункт меню: ";

        if (!(std::cin >> choice)) {
            clearInput();
            std::cout << "Ошибка ввода. Введите число от 0 до 7.\n";
            continue;
        }
        clearInput();

        if (choice == 1) {
            system.printAllStudents();
        } else if (choice == 2) {
            std::cout << "\nВыберите категорию контингента:\n";
            std::cout << "1. Бюджет\n";
            std::cout << "2. Платное\n";
            std::cout << "3. Иностранный\n";
            std::cout << "Ваш выбор: ";
            int cat = 0;
            if (!(std::cin >> cat)) {
                clearInput();
                std::cout << "Некорректный ввод.\n";
                continue;
            }
            clearInput();

            if (cat == 1) {
                system.printContingentByStatus("Бюджет");
            } else if (cat == 2) {
                system.printContingentByStatus("Платное");
            } else if (cat == 3) {
                system.printContingentByStatus("Иностранный");
            } else {
                std::cout << "Неизвестная категория.\n";
            }
        } else if (choice == 3) {
            system.printAllCourses();
            std::cout << "Введите номер дисциплины: ";
            int cIdx = 0;
            if (!(std::cin >> cIdx)) {
                clearInput();
                std::cout << "Некорректный ввод.\n";
                continue;
            }
            clearInput();
            system.printContingentByCourse(cIdx - 1);
        } else if (choice == 4) {
            system.printAllCourses();
        } else if (choice == 5) {
            std::cout << "\nКакого студента добавить?\n";
            std::cout << "1. Бюджетный\n";
            std::cout << "2. Платный\n";
            std::cout << "3. Иностранный\n";
            std::cout << "Тип: ";
            int type = 0;
            if (!(std::cin >> type)) {
                clearInput();
                std::cout << "Некорректный ввод.\n";
                continue;
            }
            clearInput();

            std::string name, group;
            std::cout << "Введите ФИО студента: ";
            std::getline(std::cin, name);
            std::cout << "Введите учебную группу: ";
            std::getline(std::cin, group);

            if (type == 1) {
                int stip = 0;
                std::cout << "Введите размер стипендии (руб.): ";
                std::cin >> stip;
                clearInput();
                system.addStudent(new BudgetStudent(name, group, stip));
                std::cout << "Бюджетный студент добавлен.\n";
            } else if (type == 2) {
                int tuition = 0;
                std::cout << "Введите стоимость обучения (руб.): ";
                std::cin >> tuition;
                clearInput();
                system.addStudent(new PaidStudent(name, group, tuition));
                std::cout << "Платный студент добавлен.\n";
            } else if (type == 3) {
                std::string country;
                int baseTuition = 0;
                std::cout << "Введите страну: ";
                std::getline(std::cin, country);
                std::cout << "Введите базовую стоимость обучения (руб., применится коэффициент 1.5): ";
                std::cin >> baseTuition;
                clearInput();
                system.addStudent(new ForeignStudent(name, group, country, baseTuition));
                std::cout << "Иностранный студент добавлен.\n";
            } else {
                std::cout << "Неизвестный тип студента.\n";
            }
        } else if (choice == 6) {
            system.printSummary();
        } else if (choice == 7) {
            if (system.exportReportToFile("report.txt")) {
                std::cout << "Отчёт успешно сохранён в файл report.txt\n";
            } else {
                std::cout << "Ошибка при создании файла report.txt\n";
            }
        } else if (choice == 0) {
            std::cout << "Завершение работы программы. Освобождение памяти...\n";
        } else {
            std::cout << "Неизвестный пункт меню.\n";
        }
    }

    return 0;
}
