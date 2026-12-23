#include <iostream>
#include <string>
#include <vector>

int main() {
    while (true) {
        std::cout << "shelly>";
        std::string line;
        std::getline(std::cin, line);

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
            if (word == "exit") {
                return 0;
            }
        }

        if (!word.empty()) {
            strings.push_back(word);
            word.clear();
        }


        // i learned that execvp expects pointers and certain formats
        std::vector<char*> args;
        for (std::string& word : strings) {
            args.push_back(word.data());
        }

        args.push_back(nullptr);


    }
}