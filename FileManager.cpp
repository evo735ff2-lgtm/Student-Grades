#include "FileManager.h"
#include <fstream>
#include <cstdlib>
#include <iostream>
#include <stdexcept>

void generateStudents(int count, const std::string& filename)
{
    std::ofstream file(filename);
    if (!file)
        throw std::runtime_error("File cannot be created: " + filename);

    for (int i = 1; i <= count; i++)
    {
        double score = (rand() % 100) / 10.0;
        file << "Name" << i << " " << "Surname" << i << " " << score << "\n";
    }

    file.close();
}

std::vector<Student> readStudents(const std::string& filename)
{
    std::vector<Student> students;
    std::ifstream file(filename);
    if (!file)
        throw std::runtime_error("File does not exist: " + filename);

    std::string name, surname;
    double score;

    while (file >> name >> surname >> score)
    {
        students.push_back(Student(name, surname, score));
    }

    file.close();
    return students;
}

void writeStudents(const std::vector<Student>& students, const std::string& filename)
{
    std::ofstream file(filename);
    if (!file)
        throw std::runtime_error("File cannot be written: " + filename);

    for (const auto& s : students)
    {
        file << s.name << " " << s.surname << " " << s.finalScore << "\n";
    }

    file.close();
}
