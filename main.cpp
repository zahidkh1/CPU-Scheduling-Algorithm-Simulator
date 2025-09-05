#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <queue>
using namespace std;

class Process {
public:
    int pid;
    int at;
    int bt;
    int pr;
    int ct;
    int wt;
    int tat;
};

void printTable(vector<Process> &procs) {
    cout << "\nProcess Table:\n";
    cout << left << setw(8) << "PID"
         << setw(8) << "AT"
         << setw(8) << "BT"
         << setw(8) << "PR"
         << setw(8) << "CT"
         << setw(8) << "WT"
         << setw(8) << "TAT" << endl;

    double avgWT = 0, avgTAT = 0;
    for (auto &p : procs) {
        cout << left << setw(8) << p.pid
             << setw(8) << p.at
             << setw(8) << p.bt
             << setw(8) << p.pr
             << setw(8) << p.ct
             << setw(8) << p.wt
             << setw(8) << p.tat << endl;
        avgWT += p.wt;
        avgTAT += p.tat;
    }
    cout << "\nAverage Waiting Time: " << avgWT / procs.size();
    cout << "\nAverage Turnaround Time: " << avgTAT / procs.size() << endl;
}

void printGanttChart(vector<pair<int,int>> &chart) {
    cout << "\nGantt Chart:\n";
    for (auto &p : chart) cout << "| P" << p.first << " ";
    cout << "|\n0 ";
    for (auto &p : chart) cout << " " << p.second;
    cout << endl;
}

void fcfs(vector<Process> procs) {
    sort(procs.begin(), procs.end(), [](Process a, Process b) { return a.at < b.at; });
    int time = 0;
    vector<pair<int,int>> chart;

    for (auto &p : procs) {
        if (time < p.at) time = p.at;
        time += p.bt;
        p.ct = time;
        p.tat = p.ct - p.at;
        p.wt = p.tat - p.bt;
        chart.push_back({p.pid, p.ct});
    }
    printTable(procs);
    printGanttChart(chart);
}

void sjf(vector<Process> procs) {
    int time = 0, completed = 0;
    vector<pair<int,int>> chart;
    int n = procs.size();
    vector<bool> done(n, false);

    while (completed < n) {
        int idx = -1, minBT = 1e9;
        for (int i = 0; i < n; i++) {
            if (!done[i] && procs[i].at <= time && procs[i].bt < minBT) {
                minBT = procs[i].bt;
                idx = i;
            }
        }
        if (idx == -1) { time++; continue; }

        time += procs[idx].bt;
        procs[idx].ct = time;
        procs[idx].tat = procs[idx].ct - procs[idx].at;
        procs[idx].wt = procs[idx].tat - procs[idx].bt;
        done[idx] = true;
        completed++;
        chart.push_back({procs[idx].pid, procs[idx].ct});
    }
    printTable(procs);
    printGanttChart(chart);
}

void roundRobin(vector<Process> procs, int quantum) {
    int time = 0;
    queue<int> q;
    vector<int> remBT(procs.size());
    for (int i = 0; i < procs.size(); i++) remBT[i] = procs[i].bt;

    vector<pair<int,int>> chart;
    vector<bool> inQueue(procs.size(), false);
    int completed = 0, n = procs.size();

    while (completed < n) {
        for (int i = 0; i < n; i++) {
            if (!inQueue[i] && procs[i].at <= time && remBT[i] > 0) {
                q.push(i);
                inQueue[i] = true;
            }
        }
        if (q.empty()) { time++; continue; }

        int idx = q.front(); q.pop();
        int execTime = min(quantum, remBT[idx]);
        time += execTime;
        remBT[idx] -= execTime;
        chart.push_back({procs[idx].pid, time});

        for (int i = 0; i < n; i++) {
            if (!inQueue[i] && procs[i].at <= time && remBT[i] > 0) {
                q.push(i);
                inQueue[i] = true;
            }
        }
        if (remBT[idx] > 0) {
            q.push(idx);
        } else {
            procs[idx].ct = time;
            procs[idx].tat = procs[idx].ct - procs[idx].at;
            procs[idx].wt = procs[idx].tat - procs[idx].bt;
            completed++;
        }
    }
    printTable(procs);
    printGanttChart(chart);
}

void priorityScheduling(vector<Process> procs) {
    int time = 0, completed = 0;
    int n = procs.size();
    vector<pair<int,int>> chart;
    vector<bool> done(n, false);

    while (completed < n) {
        int idx = -1, maxPR = -1;
        for (int i = 0; i < n; i++) {
            if (!done[i] && procs[i].at <= time && procs[i].pr > maxPR) {
                maxPR = procs[i].pr;
                idx = i;
            }
        }
        if (idx == -1) { time++; continue; }

        time += procs[idx].bt;
        procs[idx].ct = time;
        procs[idx].tat = procs[idx].ct - procs[idx].at;
        procs[idx].wt = procs[idx].tat - procs[idx].bt;
        done[idx] = true;
        completed++;
        chart.push_back({procs[idx].pid, procs[idx].ct});
    }
    printTable(procs);
    printGanttChart(chart);
}

int main() {
    vector<Process> procs;
    int choice;
    do {
        cout << "\n==== CPU Scheduling Simulator ====\n";
        cout << "1. Input Process Details\n";
        cout << "2. Run FCFS\n";
        cout << "3. Run SJF\n";
        cout << "4. Run Round Robin\n";
        cout << "5. Run Priority Scheduling\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            int n;
            cout << "Enter number of processes: ";
            cin >> n;
            procs.clear();
            for (int i = 0; i < n; i++) {
                Process p;
                p.pid = i + 1;
                cout << "\nProcess " << p.pid << " details:\n";
                cout << "Arrival Time: "; cin >> p.at;
                cout << "Burst Time: "; cin >> p.bt;
                cout << "Priority: "; cin >> p.pr;
                p.ct = p.wt = p.tat = 0;
                procs.push_back(p);
            }
        } else if (choice == 2) {
            if (procs.empty()) cout << "No process details entered!\n";
            else fcfs(procs);
        } else if (choice == 3) {
            if (procs.empty()) cout << "No process details entered!\n";
            else sjf(procs);
        } else if (choice == 4) {
            if (procs.empty()) cout << "No process details entered!\n";
            else {
                int tq;
                cout << "Enter Time Quantum: ";
                cin >> tq;
                roundRobin(procs, tq);
            }
        } else if (choice == 5) {
            if (procs.empty()) cout << "No process details entered!\n";
            else priorityScheduling(procs);
        } else if (choice == 6) {
            cout << "Exiting...\n";
        } else {
            cout << "Invalid choice!\n";
        }
    } while (choice != 6);
    return 0;
}
