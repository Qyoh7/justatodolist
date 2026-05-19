#include <iostream>
#include <vector>
#include <string>
#include <fstream>
using std::cout;
using std::string;
using std::vector;
using std::ofstream;
using std::ifstream;

struct Task
{
    int id;
    string name;
    bool done;
};

void saveTasks(vector<Task> tasks)
{
    ifstream f;
    f.open("tasks.txt");
    if (!f) cout << "Failed to open file\n";
    string line;
    string val;
    
    while (std::getline(f, line))
    {
        for (const char &c : line)
        {
            if (c == '|')
            {
                
                val.clear();
            }
        }
    }
}

void printTasks(vector<Task> tasks)
{
    for (const Task &task : tasks)
    {
        if (task.done) cout << "[x] ";
        else {cout << "[ ] ";}
        cout << task.id << ": " << task.name << "\n";
    }
}

int main(int argc, char *argv[])
{
    int curId = 1; // yeah
    std::vector<Task> tasks;

    if (argc == 1) cout << "provide argument(s)\n";
    else if (argc == 2 && string(argv[1]) == "list") printTasks(tasks);
    else if (argc >= 3 && string(argv[1]) == "add")
    {
        for (int i = 2; i < argc; i++)
        {
            tasks.push_back(Task{curId++, string(argv[i]), false});
        }
    }
    else if (argc == 3 && string(argv[1]) == "done")
    {
        tasks.at(stoi(string(argv[2]))).done = true;
    }
    else
    {
        cout << "uh oh\n";
    }

    printTasks(tasks);
}
