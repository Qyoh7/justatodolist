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
        else { std::cout << "[ ] "; }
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
    Task tempTask{};

    std::vector<Task> tasks;
    std::vector<std::string> args;

    std::string command;

    bool run = true;

    std::cout << "Tasks CLI\n";
    std::cout << "Type \"add\" to add an arbitrary amount of items\n";
    std::cout << "type \"ls\" to list tasks\n";
    std::cout << "type \"rm [task name or id]\" to mark a task as done\n";
    while (run)
    {
        std::cout << "[todo] # ";
        std::cin >> command;
        std::cout << "\ncommand: " << command << "\n";

        args = splitString(command);

        std::cout << "args: ";
        for (const std::string &arg : args) std::cout << arg << ", ";
        if (strcmp(args[0].data(), "add"))
        {
            for (int i = 1; i < args.size(); i++)
            {
                tempTask = {.id = i, .name = args[i], .done = false};
                tasks.push_back(tempTask);
            }
        }
        else if (strcmp(args[0].data(), "ls"))
        {
            printTasks(tasks);
        }
        else 
        {
            std::cout << "Invalid command!\n\n";
        }
        std::cout << "\n";
    }

    printTasks(tasks);
}
