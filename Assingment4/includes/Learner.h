#ifndef LEARNER_H
#define LEARNER_H

#include <string>
#include <variant>
#include <iostream>

#include "CourseModel.h"

class Learner {
public:
    using ID = std::variant<int,std::string>;
    using ActiveCourse = std::variant<int,std::string>;

private:
    std::string name;
    ID id;
    std::string dept;
    int year;
    CourseModel<ActiveCourse> courses;

public:
    // Required default constructor
    Learner() : name(""), id(0), dept(""), year(0) {}

    // Main constructor
    Learner(std::string n, ID i, std::string d, int y)
        : name(std::move(n)), id(i), dept(std::move(d)), year(y) {}

    // Add courses
    void addPast(const std::string &c, int g) { courses.addPast(c,g); }
    void addActive(const ActiveCourse &c) { courses.addActive(c); }

    // Getters
    const std::string& getName() const { return name; }
    const ID& getID() const { return id; }
    const CourseModel<ActiveCourse>& getCourses() const { return courses; }

    // Display method
    void show() const {
        std::cout << "--------------------------------------\n";
        std::cout << "Name : " << name << "\n";
        std::cout << "ID   : ";
        std::visit([](auto &&x){ std::cout << x; }, id);
        std::cout << "\nDept : " << dept << "\n";
        std::cout << "Year : " << year << "\n";

        std::cout << "Past: ";
        for (auto &p : courses.getPast())
            std::cout << p.first << "(" << p.second << ") ";
        std::cout << "\n";

        std::cout << "Active: ";
        for (auto &c : courses.getActive())
            std::visit([](auto &&x){ std::cout << x << " "; }, c);
        std::cout << "\n";
    }
};

#endif
