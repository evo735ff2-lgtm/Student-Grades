#include "FileManager.h"
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <stdexcept>

void generateStudents(int count, const std::string& filename) {

    srand(static_cast<unsigned int>(time(0)));

    std::ofstream file(filename);

    if (!file)
        throw std::runtime_error("File cannot be created!");

    for (int i = 1; i <= count; i++) {

        double score = (rand() % 100) / 10.0;

        file << "Name"    << i << " "
             << "Surname" << i << " "
             << score     << "\n";
    }

    file.close();
}

std::vector<Student> readStudents(const std::string& filename) {

    std::vector<Student> students;

    std::ifstream file(filename);

    if (!file)
        throw std::runtime_error("File not found!");

    std::string n, s;
    double sc;

    while (file >> n >> s >> sc) {
        students.push_back(Student(n, s, sc));
    }

    file.close();

    return students;
}

void writeStudents(const std::vector<Student>& students, const std::string& filename) {

    std::ofstream file(filename);

    for (const auto& s : students) {
        file << s.name    << " "
             << s.surname << " "
             << s.finalScore << "\n";
    }

    file.close();
}
