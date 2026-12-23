#include <iostream>
#include <string>
#include <vector>

int main() {
    while (true) {
        std::cout << "shelly>";
        std::string line;
        std::getline(std::cin, line);

        std::vector<std::string> words;
        std::string word;
        for (char c: line) {
            if(c == ' ' || c == '\t') {
                if (!word.empty()) {
                    words.push_back(word);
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
            words.push_back(word);
            word.clear();
        }
    }
}