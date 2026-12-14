#include<iostream>
#include<queue>
#include<vector>
#include<string>
#include<cstdlib>
#include<ctime>
#include<algorithm>
#include<climits>

using namespace std;

const int MAXN = 12;
const int L = 8;

class Course {
public:
    int id;
    int credits;
    string type;

    Course() {
        id = 0;
        credits = 0;
        type = "";
    }
};

class University {
public:
    Course courses[MAXN];

    int adj[MAXN][MAXN];

    int prereq[MAXN];

    int N;
    int T;

    University(int n, int t) {
        N = n;
        T = t;

        for(int i = 0; i < MAXN; i++) {

            prereq[i] = 0;

            for(int j = 0; j < MAXN; j++) adj[i][j] = 0;
        }
    }

    void generateCourses() {

        for(int i = 0; i < N; i++) {
            courses[i].id = i + 1;
            courses[i].credits = rand() % 8 + 1;

            if(rand() % 2 == 0) courses[i].type = "Core";

            else courses[i].type = "Elective";
        }
    }

    void generateGraph() {

        for(int i = 0; i < N; i++) {

            for(int j = i + 1; j < N; j++) {

                if(rand() % 100 < 25) {
                    adj[i][j] = 1;
                    prereq[j] |= (1 << i);
                }
            }
        }
    }

    void displayCourses() {

        cout << "\nCOURSE INFORMATION\n";

        cout << "ID\tCredits\tType\t\tPrerequisites\n";

        for(int i = 0; i < N; i++) {

            cout << courses[i].id << "\t";
            cout << courses[i].credits << "\t";
            cout << courses[i].type << "\t\t";

            bool found = false;

            for(int j = 0; j < N; j++) {

                if(adj[j][i] == 1) {
                    cout << courses[j].id << " ";
                    found = true;
                }
            }

            if(!found) cout << "None";

            cout << endl;
        }

        cout << "\nADJACENCY MATRIX \n";
        cout << "   ";

        for(int i = 0; i < N; i++) cout << i + 1 << " ";

        cout << endl;

        for(int i = 0; i < N; i++) {

            cout << i + 1 << "  ";

            for(int j = 0; j < N; j++) {
                cout << adj[i][j] << " ";
            }

            cout << endl;
        }
    }

    int getRequiredCourses() {
        int required = 0;

        for(int i = 0; i < N; i++) {

            if(courses[i].type == "Core") required |= (1 << i);
        }

        bool changed = true;

        while(changed) {

            changed = false;

            for(int i = 0; i < N; i++) {

                if(required & (1 << i)) {
                    int old = required;
                    required |= prereq[i];
                    if(old != required) changed = true;
                }
            }
        }

        return required;
    }

    int getTotalCredits(int mask) {

        int total = 0;
        for(int i = 0; i < N; i++) {
            if(mask & (1 << i)) total += courses[i].credits;
        }

        return total;
    }

    bool containsRequired(int mask, int required) {
        return (mask & required) == required;
    }

    void semesterPlanning() {

        int required = getRequiredCourses();
        int requiredCredits = getTotalCredits(required);
        int allCourses = (1 << N) - 1;
        int totalAvailable = getTotalCredits(allCourses);

        cout << "\nGRADUATION REQUIREMENTS\n";

        cout << "Required Core + Prerequisite Credits: " << requiredCredits << endl;

        cout << "Target Credits: " << T << endl;

        if(totalAvailable < T) {
            cout << "Cannot graduate: Total available " << "credits are less than T.\n";

            return;
        }

        bool onlyRequired = (requiredCredits >= T);
        int totalStates = 1 << N;

        int dist[1 << MAXN];
        int parent[1 << MAXN];
        int added[1 << MAXN];

        for(int i = 0; i < totalStates; i++) {

            dist[i] = -1;
            parent[i] = -1;
            added[i] = 0;
        }
        queue<int> q;

        dist[0] = 0;

        q.push(0);

        while(!q.empty()) {
            int mask = q.front();
            q.pop();

            int available = 0;

            for(int i = 0; i < N; i++) {

                if(!(mask & (1 << i))) {

                    if((prereq[i] & mask) == prereq[i]) {
                        available |= (1 << i);
                    }
                }
            }

            for(int sub = available; sub > 0;
                sub = (sub - 1) & available) {

                int semesterCredits = getTotalCredits(sub);

                if(semesterCredits > L) continue;

                int newMask = mask | sub;

                if(dist[newMask] == -1) {

                    dist[newMask] = dist[mask] + 1;
                    parent[newMask] = mask;
                    added[newMask] = sub;

                    q.push(newMask);
                }
            }
        }

        int bestMask = -1;
        int minSemesters = INT_MAX;
        int minCredits = INT_MAX;

        for(int mask = 0; mask < totalStates; mask++) {

            if(dist[mask] == -1) continue;

            if(!containsRequired(mask, required)) continue;

            int credits = getTotalCredits(mask);

            if(onlyRequired && mask != required) continue;

            if(credits < T) continue;

            if(dist[mask] < minSemesters || (dist[mask] == minSemesters && credits < minCredits)) {
                minSemesters = dist[mask];
                minCredits = credits;
                bestMask = mask;
            }
        }

        if(bestMask == -1) {
            cout << "No valid graduation plan found.\n";
            return;
        }

        vector<int> plan;
        int current = bestMask;

        while(current != 0) {
            plan.push_back(added[current]);
            current = parent[current];
        }

        reverse(plan.begin(), plan.end());

        cout << "\nSEMESTER-WISE PLAN \n";

        for(int i = 0; i < plan.size(); i++) {

            cout << "\nSemester " << i + 1 << ": ";
            int semesterCredits = 0;

            for(int j = 0; j < N; j++) {

                if(plan[i] & (1 << j)) {
                    cout << courses[j].id << " ";
                    semesterCredits += courses[j].credits;
                }
            }

            cout << "\nTotal Semester Credits: " << semesterCredits << endl;
        }

        cout << "\nGRADUATION SUMMARY \n";

        cout << "Total Credits Completed: " << minCredits << endl;

        cout << "Credits Above T: " << minCredits - T << endl;

        cout << "Minimum Semesters: " << minSemesters << endl;
    }
};

int main() {
    srand(time(0));

    int N, T;

    cout << "Enter target credit hours (T): ";
    cin >> T;

    cout << "Enter number of courses (N): ";
    cin >> N;

    if(N < 1 || N > MAXN) {
        cout << "N must be between 1 and 12.\n";
        return 0;
    }

    if(T <= 0) {
        cout << "T must be positive.\n";
        return 0;
    }

    University university(N, T);

    university.generateCourses();

    university.generateGraph();

    university.displayCourses();

    university.semesterPlanning();

    return 0;
}
