#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <map>

using namespace std;

struct Class {
    string subject;
    string teacher;
    string group;
    string type;
    int students;
    int complexity;
    string requirement;
};

struct room {
    string name;
    int capacity;
    string type;
};

struct schedule {
    string subject;
    string teacher;
    string group;
    string room;
    int day;
    int period;
};

vector<string> days = {
    "Monday",    "Tuesday",    "Wednesday",    "Thursday",    "Friday"
};

const int PERIODS = 6;

bool is_feasible(
    const Class& c,
    const room& r,
    int day,
    int period,
    map<string, vector<vector<bool>>>& teacher_busy,
    map<string, vector<vector<bool>>>& group_busy,
    map<string, vector<vector<bool>>>& room_busy
) {
// 1)
    if (r.capacity < c.students)
        return false;
// 2)
    if (c.requirement != "None" &&
        r.type != c.requirement)
        return false;
// 3)
    if (teacher_busy[c.teacher][day][period])
        return false;
// 4)
    if (group_busy[c.group][day][period])
        return false;
// 5)
    if (room_busy[r.name][day][period])
        return false;

    return true;
}

int main() {

    vector<Class> classes = {

        {
            "Programming", "Teacher1", "CSE-A",
            "Lecture", 60, 5, "Normal"
        },

        {
            "Data Structures", "Teacher2", "CSE-A",
            "Lecture", 60, 5, "Normal"
        },

        {
            "Programming Lab", "Teacher1", "CSE-B",
            "Practical", 40, 4, "ComputerLab"
        },

        {
            "Mathematics", "Teacher3", "CSE-B",
            "Lecture", 40, 3, "Normal"
        }
    };

    vector<room> rooms = {

        {"R101", 70, "Normal"},
        {"R102", 50, "Normal"},
        {"LAB1", 50, "ComputerLab"}
    };

    // Greedy priority:
    // Higher complexity first

    sort(classes.begin(), classes.end(),
        [](const Class& a, const Class& b) {
            return a.complexity > b.complexity;
        });

    map<string, vector<vector<bool>>> teacher_busy;
    map<string, vector<vector<bool>>> group_busy;
    map<string, vector<vector<bool>>> room_busy;

    for (auto& c : classes)
        teacher_busy[c.teacher] =
            vector<vector<bool>>(5, vector<bool>(PERIODS, false));

    for (auto& c : classes)
        group_busy[c.group] =
            vector<vector<bool>>(5, vector<bool>(PERIODS, false));

    for (auto& r : rooms)
        room_busy[r.name] =
            vector<vector<bool>>(5, vector<bool>(PERIODS, false));

    vector<schedule> timetable;

    // GREEDY ALGORITHM

    for (auto& c : classes) {

        bool assigned = false;

        for (int day = 0; day < 5 && !assigned; day++) {

            for (int period = 0;
                 period < PERIODS && !assigned;
                 period++) {

                for (auto& r : rooms) {

                    if (is_feasible(
                        c, r, day,period,
                        teacher_busy,
                        group_busy,
                        room_busy)) {

                        // Assign class
                        timetable.push_back({
                            c.subject,
                            c.teacher,
                            c.group,
                            r.name,
                            day,
                            period
                        });

                        // Update resources
                        teacher_busy[c.teacher][day][period] = true;
                        group_busy[c.group][day][period] = true;
                        room_busy[r.name][day][period] = true;

                        assigned = true;

                        break;
                    }
                }
            }
        }

        if (!assigned) {
            cout << "Could not schedule: "
                 << c.subject << endl;
        }
    }

    cout << "\n GENERATED TIMETABLE\n\n";

    for (auto& s : timetable) {

        cout << s.subject
             << " | Teacher: " << s.teacher
             << " | Group: " << s.group
             << " | Room: " << s.room
             << " | " << days[s.day]
             << " | Period: " << s.period + 1
             << endl;
    }

    return 0;
}