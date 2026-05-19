#include "Student.h"

Student::Student() {
    name = "";
    surname = "";
    finalScore = 0;
}

Student::Student(std::string n, std::string s, double score) {
    name = n;
    surname = s;
    finalScore = score;
}

bool Student::operator==(const Student& other) const {
    return name == other.name &&
           surname == other.surname &&
           finalScore == other.finalScore;
}
