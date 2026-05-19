#include <iostream>
#include <vector>
#include <list>
#include <deque>
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <string>

#include "FileManager.h"

using namespace std;
using namespace chrono;

// ── Strategy 1: copy into two new containers, original preserved ──────────────
template <typename Container>
void strategy1(const Container &students)
{
    Container passed, failed;

    copy_if(students.begin(), students.end(),
            back_inserter(passed),
            [](const Student &s){ return s.finalScore >= 5.0; });

    remove_copy_if(students.begin(), students.end(),
                   back_inserter(failed),
                   [](const Student &s){ return s.finalScore >= 5.0; });

    cout << "  Passed  : " << passed.size() << endl;
    cout << "  Failed  : " << failed.size() << endl;
    cout << "  Original retained: " << students.size() << " students" << endl;
}

// ── Strategy 2: partition in-place, move failed out, shrink base ──────────────
template <typename Container>
void strategy2(Container students)
{
    Container failed;

    auto boundary = stable_partition(
        students.begin(), students.end(),
        [](const Student &s){ return s.finalScore >= 5.0; });

    copy(boundary, students.end(), back_inserter(failed));
    students.erase(boundary, students.end());

    if constexpr (is_same_v<Container, vector<Student>>)
        students.shrink_to_fit();

    cout << "  Passed (remaining in base) : " << students.size() << endl;
    cout << "  Failed (moved out)         : " << failed.size()   << endl;
}

// ── Timer helper ──────────────────────────────────────────────────────────────
template <typename Fn>
double measureTime(Fn fn)
{
    auto start = high_resolution_clock::now();
    fn();
    auto end = high_resolution_clock::now();
    return duration<double>(end - start).count();
}

// ── Run one container+strategy combination ────────────────────────────────────
template <typename Container>
double runCombination(const vector<Student> &base, int strat)
{
    Container students(base.begin(), base.end());
    return measureTime([&](){
        if (strat == 1) strategy1(students);
        else            strategy2(students);
    });
}

// ── Full benchmark: all 6 combinations ───────────────────────────────────────
void runFullBenchmark(const vector<Student> &base)
{
    cout << "\n" << string(55, '=') << endl;
    cout << left << setw(38) << "Configuration" << " | Time (sec)" << endl;
    cout << string(55, '-') << endl;

    auto row = [&](const string &label, double t){
        cout << left << setw(38) << label
             << " | " << fixed << setprecision(6) << t << endl;
    };

    row("Vector  + Strategy 1 (copy)",        runCombination<vector<Student>>(base, 1));
    row("Vector  + Strategy 2 (partition)",   runCombination<vector<Student>>(base, 2));
    row("List    + Strategy 1 (copy)",        runCombination<list<Student>>  (base, 1));
    row("List    + Strategy 2 (partition)",   runCombination<list<Student>>  (base, 2));
    row("Deque   + Strategy 1 (copy)",        runCombination<deque<Student>> (base, 1));
    row("Deque   + Strategy 2 (partition)",   runCombination<deque<Student>> (base, 2));

    cout << string(55, '=') << endl;
}

// ── Algorithm showcase: demonstrates all required <algorithm> functions ───────
void runAlgorithmShowcase(const vector<Student> &base)
{
    cout << "\n=== <algorithm> Showcase ===" << endl;

    // std::find_if — find first passing student
    auto it1 = find_if(base.begin(), base.end(),
                       [](const Student &s){ return s.finalScore >= 5.0; });
    if (it1 != base.end())
        cout << "find_if: first passed student: " << it1->name << " " << it1->surname << endl;

    // std::find — find specific student (uses operator==)
    Student target = base.front();
    auto it2 = find(base.begin(), base.end(), target);
    cout << "find: found first student: " << (it2 != base.end() ? "yes" : "no") << endl;

    // std::search — search for a sub-sequence (first two students)
    vector<Student> sub(base.begin(), base.begin() + 2);
    auto it3 = search(base.begin(), base.end(), sub.begin(), sub.end());
    cout << "search: sub-sequence found at position: "
         << distance(base.begin(), it3) << endl;

    // std::copy — copy all students into a new vector
    vector<Student> copied;
    copied.reserve(base.size());
    copy(base.begin(), base.end(), back_inserter(copied));
    cout << "copy: copied " << copied.size() << " students" << endl;

    // std::copy_if — copy only passed students
    vector<Student> passed;
    copy_if(base.begin(), base.end(), back_inserter(passed),
            [](const Student &s){ return s.finalScore >= 5.0; });
    cout << "copy_if: passed students: " << passed.size() << endl;

    // std::remove_copy_if — copy only failed students (without modifying source)
    vector<Student> failed;
    remove_copy_if(base.begin(), base.end(), back_inserter(failed),
                   [](const Student &s){ return s.finalScore >= 5.0; });
    cout << "remove_copy_if: failed students: " << failed.size() << endl;

    // std::remove_if + erase — erase failed from a working copy
    vector<Student> working(base.begin(), base.end());
    working.erase(
        remove_if(working.begin(), working.end(),
                  [](const Student &s){ return s.finalScore < 5.0; }),
        working.end());
    cout << "remove_if+erase: remaining (passed) in working copy: "
         << working.size() << endl;

    // std::remove_copy — copy students that are NOT equal to target
    vector<Student> without;
    remove_copy(base.begin(), base.end(), back_inserter(without), target);
    cout << "remove_copy: students after removing target: " << without.size() << endl;

    // std::transform — create score-doubled version
    vector<Student> transformed(base.size());
    transform(base.begin(), base.end(), transformed.begin(),
              [](Student s){ s.finalScore = min(s.finalScore * 2, 10.0); return s; });
    cout << "transform: first student new score: "
         << fixed << setprecision(1) << transformed.front().finalScore << endl;

    // std::partition — unstable split
    vector<Student> forPartition(base.begin(), base.end());
    auto mid = partition(forPartition.begin(), forPartition.end(),
                         [](const Student &s){ return s.finalScore >= 5.0; });
    cout << "partition: passed=" << distance(forPartition.begin(), mid)
         << " failed=" << distance(mid, forPartition.end()) << endl;

    // std::stable_partition — stable split (preserves relative order)
    vector<Student> forStable(base.begin(), base.end());
    auto smid = stable_partition(forStable.begin(), forStable.end(),
                                 [](const Student &s){ return s.finalScore >= 5.0; });
    cout << "stable_partition: passed=" << distance(forStable.begin(), smid)
         << " failed=" << distance(smid, forStable.end()) << endl;

    cout << "=== Showcase complete ===" << endl;
}

// ── Main ──────────────────────────────────────────────────────────────────────
int main()
{
    try
    {
        const int    N        = 100000;
        const string filename = "students.txt";

        cout << "Generating " << N << " students into '"
             << filename << "' ..." << endl;
        generateStudents(N, filename);

        vector<Student> base = readStudents(filename);
        cout << "Loaded " << base.size() << " students.\n" << endl;

        int containerChoice, strategyChoice;

        cout << "Choose container:" << endl;
        cout << "  1 - Vector" << endl;
        cout << "  2 - List"   << endl;
        cout << "  3 - Deque"  << endl;
        cout << "  4 - Run full benchmark (all containers x strategies)" << endl;
        cout << "  5 - Run <algorithm> showcase" << endl;
        cout << "Choice: ";
        cin >> containerChoice;

        if (containerChoice == 4)
        {
            runFullBenchmark(base);
            return 0;
        }

        if (containerChoice == 5)
        {
            runAlgorithmShowcase(base);
            return 0;
        }

        cout << "\nChoose strategy:" << endl;
        cout << "  1 - Strategy 1 (copy to two new containers, original preserved)" << endl;
        cout << "  2 - Strategy 2 (move failed out, shrink base container)" << endl;
        cout << "Choice: ";
        cin >> strategyChoice;

        cout << "\n--- Result ---" << endl;

        double elapsed = 0.0;

        if (containerChoice == 1)
        {
            vector<Student> students(base.begin(), base.end());
            elapsed = measureTime([&](){
                if (strategyChoice == 1) strategy1(students);
                else                     strategy2(students);
            });
        }
        else if (containerChoice == 2)
        {
            list<Student> students(base.begin(), base.end());
            elapsed = measureTime([&](){
                if (strategyChoice == 1) strategy1(students);
                else                     strategy2(students);
            });
        }
        else
        {
            deque<Student> students(base.begin(), base.end());
            elapsed = measureTime([&](){
                if (strategyChoice == 1) strategy1(students);
                else                     strategy2(students);
            });
        }

        cout << fixed << setprecision(6);
        cout << "\nExecution time: " << elapsed << " sec" << endl;
    }
    catch (const exception &e)
    {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}
