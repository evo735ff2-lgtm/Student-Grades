#include <iostream>
#include <vector>
#include "FileManager.h"
#include "Timer.h"

void processStudents(int count)
{
    std::string filename = "students_" + std::to_string(count) + ".txt";

    Timer timer;
    timer.start();

    // Generate student file
    generateStudents(count, filename);
    double genTime = timer.stop();

    // Read from file
    timer.start();
    std::vector<Student> students = readStudents(filename);
    double readTime = timer.stop();

    // Split into passed / failed
    timer.start();
    std::vector<Student> passed, failed;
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
    writeStudents(passed, "passed_" + std::to_string(count) + ".txt");
    writeStudents(failed, "failed_" + std::to_string(count) + ".txt");
    double writeTime = timer.stop();

    std::cout << "---- " << count << " students ----\n";
    std::cout << "  Generate : " << genTime  << " s\n";
    std::cout << "  Read     : " << readTime  << " s\n";
    std::cout << "  Split    : " << splitTime << " s\n";
    std::cout << "  Write    : " << writeTime << " s\n";
    std::cout << "  TOTAL    : " << (genTime + readTime + splitTime + writeTime) << " s\n\n";
}

int main()
{
    try
    {
        int sizes[] = {1000, 10000, 100000, 1000000, 10000000};

        for (int count : sizes)
            processStudents(count);

        std::cout << "Program executed successfully!" << std::endl;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}
