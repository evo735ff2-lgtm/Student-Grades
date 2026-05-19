#include <iostream>
#include <vector>
#include <list>
#include <deque>
#include "FileManager.h"
#include "Timer.h"

// Template function works with vector, list, and deque
template <typename Container>
void processStudentsContainer(int count, const std::string& containerName)
{
    std::string filename = "students_" + std::to_string(count) + ".txt";

    Timer timer;

    // Generate student file (only once per count, done outside template)
    timer.start();
    std::vector<Student> raw = readStudents(filename);
    double readTime = timer.stop();

    // Copy into chosen container
    timer.start();
    Container students(raw.begin(), raw.end());
    double copyTime = timer.stop();

    // Split into passed / failed
    timer.start();
    Container passed, failed;
    for (const auto& s : students)
    {
        if (s.finalScore >= 5.0)
            passed.push_back(s);
        else
            failed.push_back(s);
    }
    double splitTime = timer.stop();

    // Write output files
    timer.start();
    writeStudents(std::vector<Student>(passed.begin(), passed.end()),
                  "passed_" + containerName + "_" + std::to_string(count) + ".txt");
    writeStudents(std::vector<Student>(failed.begin(), failed.end()),
                  "failed_" + containerName + "_" + std::to_string(count) + ".txt");
    double writeTime = timer.stop();

    std::cout << "  [" << containerName << "]\n";
    std::cout << "    Read   : " << readTime  << " s\n";
    std::cout << "    Copy   : " << copyTime  << " s\n";
    std::cout << "    Split  : " << splitTime << " s\n";
    std::cout << "    Write  : " << writeTime << " s\n";
    std::cout << "    TOTAL  : " << (readTime + copyTime + splitTime + writeTime) << " s\n";
}

void processAllContainers(int count)
{
    std::string filename = "students_" + std::to_string(count) + ".txt";

    std::cout << "==== " << count << " students ====\n";

    // Generate file once
    Timer timer;
    timer.start();
    generateStudents(count, filename);
    double genTime = timer.stop();
    std::cout << "  Generate : " << genTime << " s\n";

    processStudentsContainer<std::vector<Student>>(count, "vector");
    processStudentsContainer<std::list<Student>>  (count, "list");
    processStudentsContainer<std::deque<Student>> (count, "deque");

    std::cout << "\n";
}

int main()
{
    try
    {
        int sizes[] = {1000, 10000, 100000, 1000000, 10000000};

        for (int count : sizes)
            processAllContainers(count);

        std::cout << "Program executed successfully!" << std::endl;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}
