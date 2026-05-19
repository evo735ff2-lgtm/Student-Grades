#include "person.h"
#include <vector>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <iomanip>

int main()
{
    std::vector<Person> students;
    int choice;

    std::cout << "Select input mode:\n"
              << "  1 - Manual input\n"
              << "  2 - File input (students.txt)\n"
              << "Choice: ";
    std::cin >> choice;

    if (choice == 1)
    {
        int count;
        std::cout << "How many students: ";
        std::cin >> count;
        for (int i = 0; i < count; i++)
        {
            Person p;
            std::cin >> p;
            p.calculateFinal();
            students.push_back(p);
        }
    }
    else if (choice == 2)
    {
        std::ifstream file("students.txt");
        if (!file)
        {
            std::cout << "Cannot open students.txt\n";
            return 1;
        }
        std::string header;
        std::getline(file, header);
        Person p;
        while (file >> p)
        {
            p.calculateFinal();
            students.push_back(p);
        }
    }
    else
    {
        std::cout << "Invalid choice.\n";
        return 1;
    }

    std::sort(students.begin(), students.end(),
              [](const Person &a, const Person &b)
              {
                  return a.getSurname() < b.getSurname();
              });

    std::cout << "\n"
              << std::left
              << std::setw(15) << "Name"
              << std::setw(15) << "Surname"
              << std::right
              << std::setw(14) << "Final (Avg.)"
              << "  |"
              << std::setw(13) << "Final (Med.)"
              << "\n"
              << std::string(60, '-') << "\n";

    for (const auto &s : students)
        std::cout << s << "\n";

    return 0;
}