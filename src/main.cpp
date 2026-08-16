#include "nlohmann/json.hpp"
#include <iostream>
#include <vector>
#include <string>
#include <fstream>

using nlohmann::json;

struct Task
{
    int id;
    std::string name;
    bool done;
};

void saveTasks(std::vector<Task> tasks)
{
    std::fstream fout;
    json j;

    fout.open("tasks.txt");
    if (!fout) std::cout << "Failed to open file\n";

    std::string line;
    std::string val;
    
    while (std::getline(fout, line))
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

void printTasks(std::vector<Task> tasks)
{
    for (const Task &task : tasks)
    {
        if (task.done) std::cout << "[x] ";
        else {std::cout << "[ ] ";}
        std::cout << task.id << ": " << task.name << "\n";
    }
}

std::vector<std::string> splitString(std::string str)
{
    std::string tempString;
    std::vector<std::string> splittedStrings;
    for (const char &c : str)
    {
        if (c == ' ')
        {
            splittedStrings.push_back(tempString);
            tempString = "";
            continue;
        }
        tempString += c;
    }
    splittedStrings.push_back(tempString); // Last word
    return splittedStrings;
}

int main(int argc, char *argv[])
{
    int id = 0;
    std::vector<Task> tasks;
    std::string command;
    struct Task tempTask{};
    std::vector<std::string> args;
    bool run = true;

    while (run)
    {
        std::cout << "Tasks CLI\n";
        std::cout << "Type \"add\" to add an arbitrary amount of items";
        std::cout << "type \"ls\" to list tasks";
        std::cout << "type \"rm [task name or id]\" to mark a task as done";
        std::cin >> command;
        args = splitString(command);
        if (strcmp(args[0].data(), "add"))
        {
            for (int i = 1; i < tasks.size(); i++)
            {
                tasks.emplace_back(id, args[i], false);
            }
        }
        else if (strcmp(args[0].data(), "ls"))
        {
            printTasks(tasks);
        }
    }

    printTasks(tasks);
}
