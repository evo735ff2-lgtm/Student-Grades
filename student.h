#ifndef STUDENT_H
#define STUDENT_H

#include <string>

class Student {
public:
    std::string name;
    std::string surname;
    double finalScore;

    Student();
    Student(std::string n, std::string s, double score);
};

#endif
