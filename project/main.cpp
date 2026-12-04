#include "Algorithms.h"
#include <iostream>

using namespace std;

// Print the original fields of a course.
static void printCoures(const Course& course) 
{
     cout << course.id << " "
          << course.start << " "
          << course.finish << " "
          << course.enrollments << "\n";
}

// Print the selected courses and their total enrollments.
static void printSelection(const vector<Course>& selected)
{
    long long totalEnnrollments = 0;

    for (const Course& course : selected)
    {
        totalEnnrollments += course.enrollments;
    }

    cout << selected.size() << " "
         << totalEnnrollments << "\n";

    for (const Course& course : selected)
    {
        printCoures(course);
    }
}

int main()
{
    int n;
    cin >> n;

    vector<Course> courses(n);

    for (int i = 0; i < n; i++)
    {
        cin >> courses[i].id
            >> courses[i].start
            >> courses[i].finish
            >> courses[i].enrollments;
    }
    
    vector<Course> sortedCourses = courses;
    mergeSort(sortedCourses);

    vector<Course> selectedCount =
        selectCourses(sortedCourses);

    vector<vector<Course>> classrooms =
        allocateClassrooms(courses);

    // ENROLLMENTS: Shoutout to my teammate for doing my main.cpp part for me :)
    vector<Course> selectedDP =
        selectCoursesDP(sortedCourses);

    cout << "COUNT\n";
    printSelection(selectedCount);

    cout << "ROOMS\n";
    cout << classrooms.size() << "\n";

    for (size_t i = 0; i < classrooms.size(); i++)
    {
        for (const Course& course : classrooms[i])
        {
            cout << i + 1 << " ";
            printCoures(course);
        }
    }
    
    cout << "ENROLLMENTS\n";
    printSelection(selectedDP);

    return 0;
}