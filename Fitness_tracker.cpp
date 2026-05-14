#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <algorithm>

using namespace std;

void clearInput() {
    cin.ignore(1000, '\n');
}

class Workout {
public:
    string name;
    string category;
    string date;
    int duration;
    int calories;

    Workout(string n, string c, string d, int dur, int cal)
        : name(n), category(c), date(d), duration(dur), calories(cal) {}

    void display() const {
        cout << name << " > " << category << " > " << date << " >" << duration << " > " << calories << " cal"<<endl;
    }
};

class User {
protected:
    int id;
    string name;
    string email;
    int age;
    float weight;
    float height;

public:
    User(int i, string n, string e, int a, float w, float h)
        : id(i), name(n), email(e), age(a), weight(w), height(h) {}

    int getId() const { return id; }
    string getName() const { return name; }
    string getEmail() const { return email; }

    virtual void displayProfile() const {
        cout << "\n--- USER PROFILE ---\n";
        cout << "ID: " << id <<endl;
        cout << "Name: " << name <<endl;
        cout << "Email: " << email <<endl;
        cout <<" | Age: " << age << endl;
        cout << "Weight: " << weight << "kg"<<endl;
        cout <<"Height: " << height << "m"<<endl;
        cout << "BMI: " << (weight / (height * height)) <<endl;
    }

    virtual void calculateCaloriesBurned() const = 0;
    virtual ~User() {}
};

class Athlete : public User {
private:
    vector<Workout> workouts;

public:
    Athlete(int i, string n, string e, int a, float w, float h)
        : User(i, n, e, a, w, h) {}

    void addWorkout(const Workout &w) {
        workouts.push_back(w);
        cout << "Workout logged!\n";
    }

    int getTotalCalories() const {
        int total = 0;
        for (const auto& w : workouts) {
            total += w.calories;
        }
        return total;
    }

    void calculateCaloriesBurned() const {
        cout << "Total Calories Burned: " << getTotalCalories() << " cal\n";
    }

    void displayProfile() const {
        User::displayProfile();
        cout << "Role: Athlete"<<endl;
        cout << "Total Calories: " << getTotalCalories() <<endl;
    }

    void displayWorkouts() const {
        if (workouts.empty()) {
            cout << "No workouts logged."<<endl;
            return;
        }
        cout << "\n--- WORKOUT HISTORY ---\n";
        for (const auto& w : workouts) {
            w.display();
        }
    }

    void sortByCalories() {
        sort(workouts.begin(), workouts.end(),
             [](const Workout &a, const Workout &b) { return a.calories > b.calories; });
        cout << "Workouts sorted by calories.\n";
    }

    void weeklySummary(string startDate, string endDate) const {
        int count = 0, totalDuration = 0, totalCals = 0;
        for (const auto& w : workouts) {
            if (w.date >= startDate && w.date <= endDate) {
                count++;
                totalDuration += w.duration;
                totalCals += w.calories;
            }
        }
        cout << "\n--- WEEKLY SUMMARY ---\n";
        cout << "Period: " << startDate << " to " << endDate << "\n";
        cout << "Workouts: " << count << " | Duration: " << totalDuration << "m | Calories: " << totalCals << "\n";
    }

    vector<Workout> &getWorkouts() { return workouts; }
};

class Trainer : public User {
public:
    Trainer(int i, string n, string e, int a, float w, float h)
        : User(i, n, e, a, w, h) {}

    void calculateCaloriesBurned() const {
        cout << "Trainer monitors athlete progress.\n";
    }

    void displayProfile() const {
        User::displayProfile();
        cout << "Role: Trainer\n";
    }
};

struct DailyNode {
    string date;
    string note;
    DailyNode *next;

    DailyNode(string d, string n) : date(d), note(n), next(NULL) {}
};

class DailyLog {
private:
    DailyNode *head;

public:
    DailyLog() : head(NULL) {}

    void addLog(string date, string note) {
        DailyNode *newNode = new DailyNode(date, note);
        if (head == NULL) {
            head = newNode;
        } else {
            DailyNode *temp = head;
            while (temp->next != NULL) temp = temp->next;
            temp->next = newNode;
        }
        cout << "Daily log added.\n";
    }

    void displayLogs() const {
        if (head == NULL) {
            cout << "No daily logs.\n";
            return;
        }
        cout << "\n--- DAILY LOGS ---\n";
        DailyNode *temp = head;
        while (temp != NULL) {
            cout << temp->date << " : " << temp->note << "\n";
            temp = temp->next;
        }
    }

    ~DailyLog() {
        while (head != NULL) {
            DailyNode *temp = head;
            head = head->next;
            delete temp;
        }
    }
};

struct GoalNode {
    string goal;
    GoalNode *next;
    GoalNode(string g) : goal(g), next(NULL) {}
};

class GoalQueue {
private:
    GoalNode *front;
    GoalNode *rear;

public:
    GoalQueue() : front(NULL), rear(NULL) {}

    void addGoal(string goal) {
        GoalNode *newNode = new GoalNode(goal);
        if (rear == NULL) {
            front = newNode;
        } else {
            rear->next = newNode;
        }
        rear = newNode;
        cout << "Goal added to queue.\n";
    }

    void nextGoal() {
        if (front == NULL) {
            cout << "No goals in queue.\n";
            return;
        }
        cout << "Next goal: " << front->goal << "\n";
        GoalNode *temp = front;
        front = front->next;
        if (front == NULL) rear = NULL;
        delete temp;
    }

    ~GoalQueue() {
        while (front != NULL) {
            GoalNode *temp = front;
            front = front->next;
            delete temp;
        }
    }
};

struct LeaderEntry {
    int id;
    string name;
    int calories;
};

class Leaderboard {
private:
    vector<LeaderEntry> heap;

    void heapifyUp(int idx) {
        while (idx > 0) {
            int parent = (idx - 1) / 2;
            if (heap[parent].calories >= heap[idx].calories) break;
            swap(heap[parent], heap[idx]);
            idx = parent;
        }
    }

    void heapifyDown(int idx) {
        while (true) {
            int largest = idx;
            int left = 2 * idx + 1;
            int right = 2 * idx + 2;
            if (left < heap.size() && heap[left].calories > heap[largest].calories) largest = left;
            if (right < heap.size() && heap[right].calories > heap[largest].calories) largest = right;
            if (largest == idx) break;
            swap(heap[idx], heap[largest]);
            idx = largest;
        }
    }

public:
    void insert(int id, string name, int calories) {
        LeaderEntry entry = {id, name, calories};
        heap.push_back(entry);
        heapifyUp(heap.size() - 1);
    }

    void displayTop(int limit) {
        if (heap.empty()) {
            cout << "No athletes on leaderboard.\n";
            return;
        }
        cout << "\n--- TOP ATHLETES ---\n";
        Leaderboard copy;
        copy.heap = heap;
        int rank = 1;
        while (!copy.heap.empty() && rank <= limit) {
            LeaderEntry top = copy.heap[0];
            cout << rank << ". " << top.name << " (ID: " << top.id << ") - " << top.calories << " cal\n";
            rank++;
            copy.heap[0] = copy.heap.back();
            copy.heap.pop_back();
            if (!copy.heap.empty()) copy.heapifyDown(0);
        }
    }
};

int main() {
    vector<User *> users;
    User *currentUser = NULL;
    DailyLog dailyLog;
    GoalQueue goalQueue;
    Leaderboard leaderboard;
    int nextId = 101;
    int choice;

    do {
        cout << "\n=== FITNESS TRACKER ===\n";
        cout << "1. Create User\n";
        cout << "2. Log Workout\n";
        cout << "3. View Profile\n";
        cout << "4. View Workouts\n";
        cout << "5. Sort Workouts by Calories\n";
        cout << "6. Weekly Summary\n";
        cout << "7. Add Daily Log\n";
        cout << "8. View Daily Logs\n";
        cout << "9. Add Goal\n";
        cout << "10. Next Goal\n";
        cout << "11. View Leaderboard\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            int type;
            string name, email;
            int age;
            float weight, height;

            cout << "1. Athlete  2. Trainer: ";
            cin >> type;
            clearInput();
            cout << "Name: ";
            getline(cin, name);
            cout << "Email: ";
            getline(cin, email);
            cout << "Age: ";
            cin >> age;
            cout << "Weight (kg): ";
            cin >> weight;
            cout << "Height (m): ";
            cin >> height;
            clearInput();

            User *newUser;
            if (type == 2)
                newUser = new Trainer(nextId, name, email, age, weight, height);
            else
                newUser = new Athlete(nextId, name, email, age, weight, height);

            users.push_back(newUser);
            currentUser = newUser;
            cout << "User created! ID: " << nextId << "\n";
            nextId++;
            break;
        }

        case 2: {
            Athlete *athlete = dynamic_cast<Athlete *>(currentUser);
            if (athlete == NULL) {
                cout << "Only athletes can log workouts.\n";
                break;
            }

            string name, category, date;
            int duration, calories;

            clearInput();
            cout << "Workout name: ";
            getline(cin, name);
            cout << "Category: ";
            getline(cin, category);
            cout << "Date (DD-MM-YYYY): ";
            getline(cin, date);
            cout << "Duration (minutes): ";
            cin >> duration;
            cout << "Calories: ";
            cin >> calories;
            clearInput();

            athlete->addWorkout(Workout(name, category, date, duration, calories));
            break;
        }

        case 3: {
            if (currentUser == NULL)
                cout << "Create a user first.\n";
            else
                currentUser->displayProfile();
            break;
        }

        case 4: {
            Athlete *athlete = dynamic_cast<Athlete *>(currentUser);
            if (athlete == NULL)
                cout << "Only athletes have workouts.\n";
            else
                athlete->displayWorkouts();
            break;
        }

        case 5: {
            Athlete *athlete = dynamic_cast<Athlete *>(currentUser);
            if (athlete == NULL)
                cout << "Only athletes can sort workouts.\n";
            else {
                athlete->sortByCalories();
                athlete->displayWorkouts();
            }
            break;
        }

        case 6: {
            Athlete *athlete = dynamic_cast<Athlete *>(currentUser);
            if (athlete == NULL) {
                cout << "Only athletes have summaries.\n";
                break;
            }
            string start, end;
            clearInput();
            cout << "Start date (DD-MM-YYYY): ";
            getline(cin, start);
            cout << "End date (DD-MM-YYYY): ";
            getline(cin, end);
            athlete->weeklySummary(start, end);
            break;
        }

        case 7: {
            string date, note;
            clearInput();
            cout << "Date (DD-MM-YYYY): ";
            getline(cin, date);
            cout << "Note: ";
            getline(cin, note);
            dailyLog.addLog(date, note);
            break;
        }

        case 8:
            dailyLog.displayLogs();
            break;

        case 9: {
            string goal;
            clearInput();
            cout << "Enter goal: ";
            getline(cin, goal);
            goalQueue.addGoal(goal);
            break;
        }

        case 10:
            goalQueue.nextGoal();
            break;

        case 11: {
            for (auto user : users) {
                Athlete *athlete = dynamic_cast<Athlete *>(user);
                if (athlete != NULL) {
                    leaderboard.insert(athlete->getId(), athlete->getName(),
                                     dynamic_cast<Athlete *>(user)->getTotalCalories());
                }
            }
            int limit;
            cout << "Top how many? ";
            cin >> limit;
            clearInput();
            leaderboard.displayTop(limit);
            break;
        }

        case 0:
            cout << "Goodbye!\n";
            break;

        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    for (auto user : users) {
        delete user;
    }

    return 0;
}