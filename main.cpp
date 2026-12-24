#include <iostream>
#include <string>
#include <vector>
#include <unistd.h>
#include <cstdio>
#include <sys/wait.h>

// self explanatory
std::vector<std::string> parser(std::string line) {
    std::vector<std::string> strings;
    std::string word;
    for (char c: line) {
        if(c == ' ' || c == '\t') {
            if (!word.empty()) {
                strings.push_back(word);
            }

            word.clear();
            continue;
        }
        
        word+= c;
    }

    if (!word.empty()) {
        strings.push_back(word);
        word.clear();
    }

    return strings;
}

std::vector<char*> returnArgs(std::vector<std::string>& strings) {
    std::vector<char*> args;
        for (std::string& word : strings) {
            args.push_back(word.data());
        }

        args.push_back(nullptr);

        return args;
}

// i learned that ls and things like those commands are programs on our computer we just need to call and execute
    void externalExecution(std::vector<char*>& args) {
        pid_t pid = fork();

        if (pid < 0) {
            std::perror("fork");
        }

        // child process
        else if (pid == 0) { 
            if (execvp(args[0], args.data()) == -1) {
                std::perror("execvp");
                _exit(1);
            }
        }

        // parent process
        else {
            waitpid(pid, nullptr, 0);
        }
    }

int main() {
    while (true) {
        std::vector<char*> args;
        std::vector<std::string> strings;
        std::string line;

        std::cout << "shelly>";

        if (!std::getline(std::cin, line)) {
            break;
        }
        
        strings = parser(line);
        
        if (strings.empty()) {
            continue;
        }
        // i learned that execvp expects pointers and certain formats
        args = returnArgs(strings);

        externalExecution(args);

    }
}