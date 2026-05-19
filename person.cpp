#include "person.h"
#include <algorithm>
#include <numeric>
#include <iomanip>

void Person::calculateFinal()
{
    if (homework.empty())
        return;
    double avg = std::accumulate(homework.begin(), homework.end(), 0.0) / homework.size();
    finalAvg = 0.4 * avg + 0.6 * exam;

    std::vector<int> sorted = homework;
    std::sort(sorted.begin(), sorted.end());
    int sz = sorted.size();
    double med = (sz % 2 == 0)
                     ? (sorted[sz / 2 - 1] + sorted[sz / 2]) / 2.0
                     : sorted[sz / 2];
    finalMed = 0.4 * med + 0.6 * exam;
}

std::istream &operator>>(std::istream &in, Person &p)
{
    p.homework.clear();
    if (!(in >> p.name >> p.surname))
        return in;
    int grade;
    for (int i = 0; i < 7; i++)
    {
        in >> grade;
        p.homework.push_back(grade);
    }
    in >> p.exam;
    return in;
}

std::ostream &operator<<(std::ostream &out, const Person &p)
{
    out << std::left
        << std::setw(15) << p.name
        << std::setw(15) << p.surname
        << std::right
        << std::setw(14) << std::fixed << std::setprecision(2) << p.finalAvg
        << "  |"
        << std::setw(13) << std::fixed << std::setprecision(2) << p.finalMed;
    return out;
}