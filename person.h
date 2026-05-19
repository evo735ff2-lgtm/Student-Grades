#ifndef PERSON_H
#define PERSON_H

#include <string>
#include <vector>
#include <iostream>

class Person
{
private:
    std::string name;
    std::string surname;
    std::vector<int> homework;
    int exam{};
    double finalAvg{};
    double finalMed{};

public:
    Person() = default;
    Person(const Person &other)
        : name(other.name), surname(other.surname),
          homework(other.homework), exam(other.exam),
          finalAvg(other.finalAvg), finalMed(other.finalMed) {}
    Person &operator=(const Person &other)
    {
        if (this != &other)
        {
            name = other.name;
            surname = other.surname;
            homework = other.homework;
            exam = other.exam;
            finalAvg = other.finalAvg;
            finalMed = other.finalMed;
        }
        return *this;
    }
    ~Person() {}

    std::string getName() const { return name; }
    std::string getSurname() const { return surname; }
    double getFinalAvg() const { return finalAvg; }
    double getFinalMed() const { return finalMed; }

    void calculateFinal();
    friend std::istream &operator>>(std::istream &in, Person &p);
    friend std::ostream &operator<<(std::ostream &out, const Person &p);
};

#endif