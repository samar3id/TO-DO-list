#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// ============ ANSI COLORS ============
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"

struct Task {
    int id;
    string title;
    bool completed;
    Task* next;
};

Task* head = NULL;

// ============ UI ============
void clearScreen() {
    cout << "\033[2J\033[1;1H";
}

void printHeader() {
    clearScreen();
    cout << CYAN;
    cout << "=====================================\n";
    cout << "        TO-DO LIST MANAGER            \n";
    cout << "=====================================\n";
    cout << RESET;
}

// ============ FILE ============
void loadFromFile() {
    ifstream file("tasks.txt");
    if (!file) return;

    while (true) {
        Task* t = new Task;
        file >> t->id >> t->title >> t->completed;
        if (file.fail()) {
            delete t;
            break;
        }
        t->next = head;
        head = t;
    }
    file.close();
}

void saveToFile() {
    ofstream file("tasks.txt");
    Task* temp = head;
    while (temp != NULL) {
        file << temp->id << " " << temp->title << " " << temp->completed << endl;
        temp = temp->next;
    }
    file.close();
}

// ============ OPERATIONS ============
void addTask() {
    printHeader();
    Task* t = new Task;

    cout << "Enter Task ID: ";
    cin >> t->id;

    cout << "Enter Task Title (one word): ";
    cin >> t->title;

    t->completed = false;
    t->next = head;
    head = t;

    cout << GREEN << "\nTask added successfully ✔\n" << RESET;
    cout << "Press Enter to continue...";
    cin.ignore();
    cin.get();
}

void displayTasks() {
    printHeader();

    if (head == NULL) {
        cout << RED << "No tasks found.\n" << RESET;
        cout << "Press Enter to continue...";
        cin.ignore();
        cin.get();
        return;
    }

    Task* temp = head;
    while (temp != NULL) {
        cout << CYAN << "ID: " << temp->id << RESET << endl;
        cout << "Title: " << temp->title << endl;

        if (temp->completed)
            cout << GREEN << "Status: Completed ✔\n" << RESET;
        else
            cout << RED << "Status: Not Completed ✖\n" << RESET;

        cout << "-------------------------------------\n";
        temp = temp->next;
    }

    cout << "Press Enter to continue...";
    cin.ignore();
    cin.get();
}

void updateTask() {
    printHeader();
    int id;
    cout << "Enter Task ID to update: ";
    cin >> id;

    Task* temp = head;
    while (temp != NULL) {
        if (temp->id == id) {
            cout << "Enter new title: ";
            cin >> temp->title;
            cout << GREEN << "\nTask updated successfully ✔\n" << RESET;
            cout << "Press Enter to continue...";
            cin.ignore();
            cin.get();
            return;
        }
        temp = temp->next;
    }

    cout << RED << "\nTask not found ✖\n" << RESET;
    cout << "Press Enter to continue...";
    cin.ignore();
    cin.get();
}

void markTaskCompleted() {
    printHeader();
    int id;
    cout << "Enter Task ID to mark as completed: ";
    cin >> id;

    Task* temp = head;
    while (temp != NULL) {
        if (temp->id == id) {
            temp->completed = true;
            cout << GREEN << "\nTask marked as completed ✔\n" << RESET;
            cout << "Press Enter to continue...";
            cin.ignore();
            cin.get();
            return;
        }
        temp = temp->next;
    }

    cout << RED << "\nTask not found ✖\n" << RESET;
    cout << "Press Enter to continue...";
    cin.ignore();
    cin.get();
}

void deleteTask() {
    printHeader();
    int id;
    cout << "Enter Task ID to delete: ";
    cin >> id;

    Task* temp = head;
    Task* prev = NULL;

    while (temp != NULL) {
        if (temp->id == id) {
            if (prev == NULL)
                head = temp->next;
            else
                prev->next = temp->next;

            delete temp;
            cout << GREEN << "\nTask deleted successfully ✔\n" << RESET;
            cout << "Press Enter to continue...";
            cin.ignore();
            cin.get();
            return;
        }
        prev = temp;
        temp = temp->next;
    }

    cout << RED << "\nTask not found ✖\n" << RESET;
    cout << "Press Enter to continue...";
    cin.ignore();
    cin.get();
}

// ============ MAIN ============
int main() {
    loadFromFile();
    int choice;

    do {
        printHeader();
        cout << YELLOW;
        cout << "1. Add Task\n";
        cout << "2. Display Tasks\n";
        cout << "3. Update Task\n";
        cout << "4. Mark Task as Completed\n";
        cout << "5. Delete Task\n";
        cout << "6. Save & Exit\n";
        cout << RESET;

        cout << "-------------------------------------\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addTask(); break;
            case 2: displayTasks(); break;
            case 3: updateTask(); break;
            case 4: markTaskCompleted(); break;
            case 5: deleteTask(); break;
            case 6:
                saveToFile();
                cout << GREEN << "\nData saved. Exiting...\n" << RESET;
                break;
            default:
                cout << RED << "\nInvalid choice ✖\n" << RESET;
                cin.ignore();
                cin.get();
        }
    } while (choice != 6);

    return 0;
}