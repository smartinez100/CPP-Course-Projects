#include <iostream>
#include <fstream>
#include <vector>
using namespace std;
struct Student
{
    string name;
    vector<double> grades;
    double average = 0.0;
    char grade = 'F';
};
/**
 * Purpose: 
 * 
 * @param filename the file name of the file you want to open
 * @param students the list of students created
 * @return true if the file opens and creates objects for students vector, else false
 */
bool readStudents(const string& filename, vector<Student>& students)
{
    ifstream  inputFile(filename);
    // If file fails to open then return false
    if(!inputFile)
    {
        return false; 
    }

}
/**
 * Pupose: Calculates the average score from a series of scores
 * 
 * @param scores the scores of the student
 * @return the calculated average grade
 */
double calculateAverage(const vector<double>& scores)
{
    if(scores.empty())
    {
        return 0.0;
    }
    double sum = 0.0;
    for(double score : scores)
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
    if(average > 100 || average < 0)
    {
        return 'E';
    }
    if(average >= 90)
    {
        return 'A';
    }
    if(average >= 80)
    {
        return 'B';
    }
    if(average >= 70)
    {
        return 'C';
    }
    if(average >= 60)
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
void processStudents(vector<Student>& students)
{
    for(Student student : students)
    {
        student.average = calculateAverage(student.grades);
        student.grade = calculateLetterGrade(student.average);
    }
}
/**
 * Purpose:
 * 
 * @param students 
 */
double calculateClassAverage(const vector<Student>& students)
{
    if(students.empty())
    {
        return 0.0;
    }
    double sum = 0.0;
    for(Student student : students)
    {
        sum += student.average;
    }
    return sum / students.size();
}
const Student* findHighest(const vector<Student>& students)
{
    if(students.empty())
    {
        return nullptr;
    }
    const Student* highestScoreStudent = &students[0];
    for(int i = 1; i < students.size(); i++)
    {
        if(students[i].average > highestScoreStudent->average)
        {
            highestScoreStudent = &students[i];
        }
    }
    return highestScoreStudent;
}
const Student* findLowest(const vector<Student>& students)
{
}
void generateReport(ostream& out, const vector<Student>& students)
{
}
int main()
{
}