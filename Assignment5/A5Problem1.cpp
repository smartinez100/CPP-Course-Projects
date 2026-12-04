/* ---------------------------------------------------------------------------
** I attest that this following code represents my own work and is subject to
** the plagiarism policy found in the course syllabus.
**
** Class: 	CSC 242
** Assignment: 	Lesson 5
** File: 	A5Problem1.cpp
** Description: Produce a report with names, grades, and averages from a txt file with name and grades.
**
** Author: 	Suan Martinez
** Date: 	12/4/2026
** -------------------------------------------------------------------------*/
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <string>
using namespace std;
struct Student
{
    string name;
    vector<double> grades;
    double average = 0.0;
    char grade = 'F';
};
/**
 * Purpose: Read from data from file, and create student objects with associated data. Returns true if objects were created successfully, else false.
 *
 * @param filename the file name of the file you want to open
 * @param students the list of students created
 * @return true if the file opens and creates objects for students vector, else false
 */
bool readStudents(const string &filename, vector<Student> &students)
{
    ifstream inputFile(filename);
    if (!inputFile)
    {
        return false;
    }

    string line;

    while (getline(inputFile, line))
    {
        istringstream row(line);

        Student student;
        double score;

        if (!(row >> student.name))
        {
            continue;
        }

        while (row >> score)
        {
            if (score < 0 || score > 100)
            {
                return false;
            }

            student.grades.push_back(score);
        }

        if (!row.eof() || student.grades.empty())
        {
            return false;
        }

        students.push_back(student);
    }
    return !inputFile.bad() && !students.empty();
}
/**
 * Pupose: Calculates the average score from a series of scores
 *
 * @param scores the scores of the student
 * @return the calculated average grade
 */
double calculateAverage(const vector<double> &scores)
{
    if (scores.empty())
    {
        return 0.0;
    }
    double sum = 0.0;
    for (double score : scores)
    {
        sum += score;
    }
    return sum / scores.size();
}
/**
 * Purpose: Find and return the letter grade of the equivalent average numerical score.
 *
 * @param average the average score calculated
 * @return the letter grade equivalent to score
 */
char calculateLetterGrade(double average)
{
    if (average > 100 || average < 0)
    {
        return 'E';
    }
    if (average >= 90)
    {
        return 'A';
    }
    if (average >= 80)
    {
        return 'B';
    }
    if (average >= 70)
    {
        return 'C';
    }
    if (average >= 60)
    {
        return 'D';
    }
    return 'F';
}
/**
 * Purpose: Modify and insert appropriate values to each student objects letter grade and average score.
 *
 * @param students the list of student objects to be modified
 */
void processStudents(vector<Student> &students)
{
    for (Student &student : students)
    {
        student.average = calculateAverage(student.grades);
        student.grade = calculateLetterGrade(student.average);
    }
}
/**
 * Purpose: To calculate and return the average score in the class of students
 *
 * @param students the list of students with independant averages
 * @return a the class numerical grade average
 */
double calculateClassAverage(const vector<Student> &students)
{
    if (students.empty())
    {
        return 0.0;
    }
    double sum = 0.0;
    for (Student student : students)
    {
        sum += student.average;
    }
    return sum / students.size();
}
/**
 * Purpose: Find and return the student who has the highest numerical average within a vector
 *
 * @param students the list of students in a class with averages
 * @return a pointer to the student object witht the highest average
 */
const Student *findHighest(const vector<Student> &students)
{
    if (students.empty())
    {

        return nullptr;
    }
    const Student *highestScoreStudent = &students[0];
    for (int i = 1; i < students.size(); i++)
    {
        if (students[i].average > highestScoreStudent->average)
        {
            highestScoreStudent = &students[i];
        }
    }
    return highestScoreStudent;
}
/**
 * Purpose: Find and return the student with the lowest numerical average within a vector
 *
 * @param students the list of students with averages
 * @return a pointer to the student with the lowest average
 */
const Student *findLowest(const vector<Student> &students)
{
    if (students.empty())
    {
        return nullptr;
    }
    const Student *lowestScoreStudent = &students[0];
    for (const Student &student : students)
    {
        if (student.average < lowestScoreStudent->average)
        {
            lowestScoreStudent = &student;
        }
    }
    return lowestScoreStudent;
}
/**
 * Purpose: Generate a report and print to the console with the results of the student performances.
 *
 * @param out the output stream to log results
 * @param students the list of students in class
 */
void generateReport(ostream &out, const vector<Student> &students)
{
    out << fixed << setprecision(2);

    out << " STUDENT PERFORMANCE REPORT\n";

    out << string(42, '=') << endl;

    out << left << setw(18) << "Name"
        << right << setw(12) << "Average"
        << setw(12) << "Grade\n";

    out << string(42, '-') << endl;

    for (const Student &student : students)
    {
        out << left << setw(18) << student.name
            << right << setw(12) << student.average
            << setw(12) << student.grade << "\n";
    }
    out << string(42, '=') << endl;

    out << "Total students: " << students.size() << "\n";
    out << "Class average: " << calculateClassAverage(students) << "\n";

    const Student *lowestStudent = findLowest(students);
    const Student *highestStudent = findHighest(students);
    if (highestStudent != nullptr && lowestStudent != nullptr)
    {
        out << "Highest average: " << highestStudent->name << " (" << highestStudent->average << ")\n";
        out << "Lowest average: " << lowestStudent->name << " (" << lowestStudent->average << ")\n";
    }
}
int main()
{
    vector<Student> students;

    if (!readStudents("students.txt", students))
    {
        cerr << "Error reading student data." << endl;
        return 1;
    }

    processStudents(students);

    ofstream outputFile("report.txt");

    if (!outputFile)
    {
        cerr << "Unable to create report file." << endl;
        return 1;
    }

    generateReport(cout, students);
    generateReport(outputFile, students);

    outputFile.close();

    return 0;
}