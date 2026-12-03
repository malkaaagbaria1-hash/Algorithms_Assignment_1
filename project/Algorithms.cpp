#include "Algorithms.h"

using namespace std;

// Compare courses according to the required sorting order.
static bool comesBefore(const Course& a, const Course& b,
                        bool byFinish)
{
    if (byFinish)
    {
        if (a.finish != b.finish)
            return a.finish < b.finish;
        
        if (a.start != b.start)
            return a.start < b.start;
    }
    else
    {
        if (a.start != b.start)
            return a.start < b.start;

        if (a.finish != b.finish)
            return a.finish < b.finish;       
    }

    return a.id < b.id;
    
}


// Merge two sorted parts into one sorted part .
static void merge(vector<Course>& courses, int left,
                  int mid, int right, bool byFinish)
{
  vector<Course> temp;
  
  int i = left;
  int j = mid + 1;

  while (i <= mid && j <= right)
  {
    if (comesBefore(courses[j], courses[i], byFinish))
    {
        temp.push_back(courses[j]);
        j++;
    }
    else
    {
        temp.push_back(courses[i]);
        i++;
    }
  }

  while (i <= mid)
  {
    temp.push_back(courses[i]);
    i++;
  }

  while (j <= right)
  {
    temp.push_back(courses[j]);
    j++;
  }

  for (int k = 0; k < static_cast<int>(temp.size()); k++)
  {
    courses[left + k] = temp[k];
  }
}

// Recursively divide and sort the courses.
static void mergeSortRecursive(vector<Course>& courses,
                                int left, int right,
                                bool byFinish)
{
    if (left >= right)
        return;
    
    int mid = left + (right - left) / 2;

    mergeSortRecursive(courses, left, mid, byFinish);

    mergeSortRecursive(courses, mid + 1, right, byFinish);

    merge(courses, left, mid, right, byFinish);
}

// Sort courses by finish time.
void mergeSort(vector<Course>& courses)
{
    if (courses.empty())
    return;

    mergeSortRecursive(courses, 0,
                        static_cast<int>(courses.size()) -1,
                        true);
}

// Sort courses by start time.
static void mergeSortByStart(vector<Course>& courses)
{
    if (courses.empty())
        return;
    
    mergeSortRecursive(courses, 0,
                        static_cast<int>(courses.size()) -1,
                        false);
}

// Select the maximum number of non-overLapping courses.
vector<Course> selectCourses(const vector<Course>& sortedCourses)
{
    vector<Course> selected;

    for (const Course& course : sortedCourses)
    {
        if (selected.empty() ||
            course.start >= selected.back().finish)
        {
            selected.push_back(course);
        }
    }
    
    return selected;
}

// Allocate all courses to the minimum number os classrooms.
vector<vector<Course>> allocateClassrooms(const vector<Course>& courses)
{
    vector<Course> sortedCourses = courses;
    mergeSortByStart(sortedCourses);

    vector<vector<Course>> classrooms;

    for (const Course& course : sortedCourses)
    {
        int bestRoom = -1;

        for (int i = 0; i < static_cast<int>(classrooms.size()); i++)
        {
            if (classrooms[i].back().finish <= course.start)
            {
                if (bestRoom == -1 ||
                    classrooms[i].back().finish <
                    classrooms[bestRoom].back().finish)
                {
                    bestRoom = i;
                }
            }
        }
        
        if (bestRoom == -1)
        {
            classrooms.push_back({course});
        }
        else
        {
            classrooms[bestRoom].push_back(course);
        }
    }

    return classrooms;
}