#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <vector>
#include <string>
#include "student.h"

void generateStudents(int count, const std::string& filename);
std::vector<Student> readStudents(const std::string& filename);
void writeStudents(const std::vector<Student>& students, const std::string& filename);

#endif
