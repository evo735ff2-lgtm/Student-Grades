#include "student.h"

Student::Student() {
    name = "";
    surname = "";
    finalScore = 0.0;
}

Student::Student(std::string n, std::string s, double score) {
    name = n;
    surname = s;
    finalScore = score;
}
