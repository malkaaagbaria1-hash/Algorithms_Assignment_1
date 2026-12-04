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

// ============================================================================
// ============================================================================
// Dynamic Programming (ENROLLMENTS) & Exhaustive Verification Functions
// ----------------------------------------------------------------------------
// 1. selectCoursesDP: Finds the non-overlapping subset with maximum enrollments.
// 2. Exhaustive helpers: Brute-force checks on small inputs (<= 5 courses) for tests.
// ============================================================================

//  1  // 
vector<Course> selectCoursesDP(const vector<Course>& sortedCourses){
    size_t n = sortedCourses.size();
    vector<Course> result;
    if (n == 0) return result;

    vector<int> p(n, -1);
    for (size_t j = 0; j < n; ++j)
    {
        for (int i = static_cast<int>(j) - 1; i >= 0; --i)
        {
            if (sortedCourses[i].finish <= sortedCourses[j].start)
            {
                p[j] = i;
                break;
            }
        }
    }

    vector<long long> dp(n, 0);
    for (size_t j = 0; j < n; ++j)
    {
        long long includeVal = sortedCourses[j].enrollments + (p[j] != -1 ? dp[p[j]] : 0);
        long long excludeVal = (j > 0) ? dp[j - 1] : 0;

        dp[j] = (includeVal > excludeVal) ? includeVal : excludeVal;
    }

    int curr = static_cast<int>(n) - 1;
    vector<Course> reversedSelection;
    while (curr >= 0)
    {
        long long includeVal = sortedCourses[curr].enrollments + (p[curr] != -1 ? dp[p[curr]] : 0);
        long long excludeVal = (curr > 0) ? dp[curr - 1] : 0;

        if (includeVal > excludeVal)
        {
            reversedSelection.push_back(sortedCourses[curr]);
            curr = p[curr];
        }
        else
        {
            curr = curr - 1;
        }
    }

    for (auto it = reversedSelection.rbegin(); it != reversedSelection.rend(); ++it)
    {
        result.push_back(*it);
    }

    return result;
}

//  2  // 
namespace {

bool isValidSubset(const vector<Course>& subset)
{
    for (size_t i = 0; i < subset.size(); ++i)
    {
        for (size_t j = i + 1; j < subset.size(); ++j)
        {
            if (subset[i].start < subset[j].finish && subset[j].start < subset[i].finish)
            {
                return false;
            }
        }
    }
    return true;
}

void findMinRoomsRec(const vector<Course>& courses, size_t idx,
                     vector<vector<Course>>& rooms, size_t& best)
{
    if (rooms.size() >= best) return;
    if (idx == courses.size())
    {
        best = rooms.size();
        return;
    }

    const Course& c = courses[idx];
    for (size_t r = 0; r < rooms.size(); ++r)
    {
        bool conflict = false;
        for (const auto& existing : rooms[r])
        {
            if (c.start < existing.finish && existing.start < c.finish)
            {
                conflict = true;
                break;
            }
        }
        if (!conflict)
        {
            rooms[r].push_back(c);
            findMinRoomsRec(courses, idx + 1, rooms, best);
            rooms[r].pop_back();
        }
    }

    rooms.push_back({c});
    findMinRoomsRec(courses, idx + 1, rooms, best);
    rooms.pop_back();
}

}

size_t optimalCountExhaustive(const vector<Course>& courses)
{
    size_t n = courses.size();
    size_t maxCount = 0;
    size_t totalSubsets = (1ULL << n);

    for (size_t mask = 0; mask < totalSubsets; ++mask)
    {
        vector<Course> subset;
        for (size_t i = 0; i < n; ++i)
        {
            if (mask & (1ULL << i))
            {
                subset.push_back(courses[i]);
            }
        }
        if (isValidSubset(subset) && subset.size() > maxCount)
        {
            maxCount = subset.size();
        }
    }
    return maxCount;
}

long long optimalEnrollmentsExhaustive(const vector<Course>& courses)
{
    size_t n = courses.size();
    long long maxEnrollments = 0;
    size_t totalSubsets = (1ULL << n);

    for (size_t mask = 0; mask < totalSubsets; ++mask)
    {
        vector<Course> subset;
        long long currentSum = 0;
        for (size_t i = 0; i < n; ++i)
        {
            if (mask & (1ULL << i))
            {
                subset.push_back(courses[i]);
                currentSum += courses[i].enrollments;
            }
        }
        if (isValidSubset(subset) && currentSum > maxEnrollments)
        {
            maxEnrollments = currentSum;
        }
    }
    return maxEnrollments;
}

size_t minClassroomsExhaustive(const vector<Course>& courses)
{
    if (courses.empty()) return 0;
    size_t best = courses.size();
    vector<vector<Course>> rooms;
    findMinRoomsRec(courses, 0, rooms, best);
    return best;
}