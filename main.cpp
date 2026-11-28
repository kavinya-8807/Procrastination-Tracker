
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <limits>
using namespace std;

// ---------------- BASE CLASS ----------------

class Task {
protected:
    int id;
    string title;
    string deadline;
    string status;
    int daysToComplete;

public:
    Task() {
        id = 0;
        title = "";
        deadline = "";
        status = "Pending";
        daysToComplete = 0;
    }

    Task(int i, string t, string d) {
        id = i;
        title = t;
        deadline = d;
        status = "Pending";
        daysToComplete = 0;
    }

    virtual void display() {
        cout << "\n----------------------------------\n";
        cout << "Task ID : " << id << endl;
        cout << "Title : " << title << endl;
        cout << "Deadline : " << deadline << endl;
        cout << "Status : " << status << endl;

        if (status == "Done") {
            cout << "Time Taken : " << daysToComplete << " days\n";

            if (daysToComplete <= 2)
                cout << "Result : Completed very early\n";
            else if (daysToComplete <= 5)
                cout << "Result : Completed on time\n";
            else if (daysToComplete <= 8)
                cout << "Result : Slight delay\n";
            else
                cout << "Result : Procrastinated\n";
        }
    }

    void markDone(int days) {
        status = "Done";
        daysToComplete = days;
    }

    void restoreStatus(string s, int days) {
        status = s;
        daysToComplete = days;
    }

    int getId() { return id; }
    string getStatus() { return status; }
    string getTitle() { return title; }
    string getDeadline() { return deadline; }
    int getDays() { return daysToComplete; }

    virtual string getType() = 0;
    virtual string getExtra() = 0;

    virtual ~Task() {}
};

// ---------------- COLLEGE TASK ----------------

class CollegeTask : public Task {
    string subject;

public:
    CollegeTask() : Task() {
        subject = "";
    }

    CollegeTask(int i, string t, string d, string s)
        : Task(i, t, d) {
        subject = s;
    }

    void display() override {
        Task::display();
        cout << "Task Type : College\n";
        cout << "Subject : " << subject << endl;
    }

    string getType() override {
        return "College";
    }

    string getExtra() override {
        return subject;
    }
};

// ---------------- PERSONAL TASK ----------------

class PersonalTask : public Task {
    string category;

public:
    PersonalTask() : Task() {
        category = "General";
    }

    PersonalTask(int i, string t, string d, string c)
        : Task(i, t, d) {
        category = c;
    }

    void display() override {
        Task::display();
        cout << "Task Type : Personal\n";
        cout << "Category : " << category << endl;
    }

    string getType() override {
        return "Personal";
    }

    string getExtra() override {
        return category;
    }
};

// ---------------- FILE HANDLING ----------------

class FileHandler {
    string filename;

public:
    FileHandler(string name) {
        filename = name;
    }

    void save(Task* tasks[], int count) {
        ofstream file(filename.c_str());

        if (!file) {
            cout << "Error: Unable to save tasks.\n";
            return;
        }

        for (int i = 0; i < count; i++) {
            file << tasks[i]->getId() << "|"
                 << tasks[i]->getType() << "|"
                 << tasks[i]->getTitle() << "|"
                 << tasks[i]->getDeadline() << "|"
                 << tasks[i]->getStatus() << "|"
                 << tasks[i]->getDays() << "|"
                 << tasks[i]->getExtra() << "\n";
        }

        file.close();
        cout << "Tasks saved successfully.\n";
    }

    void load(
        CollegeTask cTasks[],
        PersonalTask pTasks[],
        Task* allTasks[],
        int& cCount,
        int& pCount,
        int& total
    ) {
        ifstream file(filename.c_str());

        if (!file) {
            cout << "No previous saved tasks found.\n";
            return;
        }

        string line;
        int loaded = 0;

        while (getline(file, line)) {
            if (line.empty())
                continue;

            stringstream ss(line);

            string idStr, type, title, deadline;
            string status, daysStr, extra;

            getline(ss, idStr, '|');
            getline(ss, type, '|');
            getline(ss, title, '|');
            getline(ss, deadline, '|');
            getline(ss, status, '|');
            getline(ss, daysStr, '|');
            getline(ss, extra);

            int id, days;

            stringstream idStream(idStr);
            stringstream daysStream(daysStr);

            if (!(idStream >> id) || !(daysStream >> days))
                continue;

            if (id <= 0 || days < 0 ||
                (status != "Pending" && status != "Done"))
                continue;

            if (type == "College") {
                if (cCount >= 20 || total >= 40)
                    continue;

                cTasks[cCount] =
                    CollegeTask(id, title, deadline, extra);

                cTasks[cCount].restoreStatus(status, days);

                allTasks[total++] = &cTasks[cCount++];
                loaded++;
            }

            else if (type == "Personal") {
                if (pCount >= 20 || total >= 40)
                    continue;

                pTasks[pCount] =
                    PersonalTask(id, title, deadline, extra);

                pTasks[pCount].restoreStatus(status, days);

                allTasks[total++] = &pTasks[pCount++];
                loaded++;
            }
        }

        file.close();

        cout << loaded << " task(s) loaded successfully.\n";
    }
};

// ---------------- REPORT ----------------

class Report {
public:

    static void showAll(Task* tasks[], int count) {
        cout << "\n======= ALL TASKS =======\n";

        if (count == 0) {
            cout << "No tasks available.\n";
            return;
        }

        for (int i = 0; i < count; i++) {
            tasks[i]->display();
        }
    }

    static void showSummary(Task* tasks[], int count) {
        int done = 0, pending = 0, totalDays = 0;

        for (int i = 0; i < count; i++) {
            if (tasks[i]->getStatus() == "Done") {
                done++;
                totalDays += tasks[i]->getDays();
            }
            else {
                pending++;
            }
        }

        cout << "\n======= SUMMARY =======\n";
        cout << "Total Tasks : " << count << endl;
        cout << "Completed Tasks : " << done << endl;
        cout << "Pending Tasks : " << pending << endl;

        if (done > 0) {
            float avg = (float)totalDays / done;

            cout << "Average Time Taken : "
                 << avg << " days\n";

            if (avg <= 2)
                cout << "Excellent! You finish tasks very early.\n";
            else if (avg <= 5)
                cout << "Good! You're on track.\n";
            else if (avg <= 8)
                cout << "Warning: Slight delay.\n";
            else
                cout << "High procrastination detected.\n";
        }
    }

    static void markDone(Task* tasks[], int count) {
        int id, days;

        cout << "Enter task ID to complete: ";

        if (!(cin >> id)) {
            cout << "Invalid task ID.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        for (int i = 0; i < count; i++) {
            if (tasks[i]->getId() == id) {

                if (tasks[i]->getStatus() == "Done") {
                    cout << "Task is already completed.\n";
                    return;
                }

                cout << "How many days did it take? ";

                if (!(cin >> days) || days < 0) {
                    cout << "Invalid number of days.\n";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    return;
                }

                tasks[i]->markDone(days);

                cout << "Task updated successfully.\n";
                return;
            }
        }

        cout << "Task not found.\n";
    }
};

// ---------------- MAIN ----------------

int main() {

    const int MAX = 20;

    CollegeTask cTasks[MAX];
    PersonalTask pTasks[MAX];

    Task* allTasks[MAX * 2];

    int cCount = 0;
    int pCount = 0;
    int total = 0;

    int choice;

    FileHandler file("tasks.txt");

    cout << "\n===== PROCRASTINATION TRACKER =====\n";

    // Automatically load previously saved tasks
    file.load(cTasks, pTasks, allTasks,
              cCount, pCount, total);

    do {

        cout << "\n========== MENU ==========\n";
        cout << "1. Add College Task\n";
        cout << "2. Add Personal Task\n";
        cout << "3. View All Tasks\n";
        cout << "4. Mark Task Done\n";
        cout << "5. Show Summary\n";
        cout << "6. Save Tasks\n";
        cout << "7. Load Tasks Again\n";
        cout << "0. Exit\n";

        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input. Enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == 1) {

            if (cCount >= MAX || total >= MAX * 2) {
                cout << "College task limit reached.\n";
                continue;
            }

            string title, deadline, subject;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Title: ";
            getline(cin, title);

            cout << "Subject: ";
            getline(cin, subject);

            cout << "Deadline (YYYY-MM-DD): ";
            getline(cin, deadline);

            if (title.empty() || subject.empty() || deadline.empty()
                || title.find('|') != string::npos
                || subject.find('|') != string::npos
                || deadline.find('|') != string::npos) {
                cout << "Invalid or empty details. Use non-empty values without |.\n";
                continue;
            }

            cTasks[cCount] =
                CollegeTask(total + 1, title, deadline, subject);

            allTasks[total++] = &cTasks[cCount++];

            cout << "College task added successfully.\n";
        }

        else if (choice == 2) {

            if (pCount >= MAX || total >= MAX * 2) {
                cout << "Personal task limit reached.\n";
                continue;
            }

            string title, deadline, category;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Title: ";
            getline(cin, title);

            cout << "Category: ";
            getline(cin, category);

            cout << "Deadline (YYYY-MM-DD): ";
            getline(cin, deadline);

            if (title.empty() || category.empty() || deadline.empty()
                || title.find('|') != string::npos
                || category.find('|') != string::npos
                || deadline.find('|') != string::npos) {
                cout << "Invalid or empty details. Use non-empty values without |.\n";
                continue;
            }

            pTasks[pCount] =
                PersonalTask(total + 1, title, deadline, category);

            allTasks[total++] = &pTasks[pCount++];

            cout << "Personal task added successfully.\n";
        }

        else if (choice == 3) {
            Report::showAll(allTasks, total);
        }

        else if (choice == 4) {
            Report::markDone(allTasks, total);
        }

        else if (choice == 5) {
            Report::showSummary(allTasks, total);
        }

        else if (choice == 6) {
            file.save(allTasks, total);
        }

        else if (choice == 7) {
            cout << "Tasks already loaded at startup.\n";
            cout << "Loading again will add duplicate records, "
                 << "so restart the program to reload.\n";
        }

        else if (choice == 0) {
            file.save(allTasks, total);
            cout << "Goodbye!\n";
        }

        else {
            cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
