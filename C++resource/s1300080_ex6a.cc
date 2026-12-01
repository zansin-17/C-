/*
    ex6a.cc

    概要:課題6a/Exercise6a
    AUTHOR: Ryoya Torikai
    data : 2024-10-29

 */

#include <iostream>
#include <list>
#include <string>
#include <algorithm>

int main() {
    std::list<std::string> words;
    char command;
    std::string word1, word2;

  
    while (std::cin >> command) {
        switch (command) {
            case 'a': 
                std::cin >> word1;
                words.push_back(word1);
                break;

            case 'd':  
                std::cin >> word1;
                for (auto it = words.begin(); it != words.end(); ) {
                    if (*it == word1) {
                        it = words.erase(it);  
                    } else {
                        ++it;
                    }
                }
                break;

            case 'r':
                std::cin >> word1 >> word2;
                for (auto& word : words) {
                    if (word == word1) {
                        word = word2;
                    }
                }
                break;

            case 'i':  
                std::cin >> word1 >> word2;
                for (auto it = words.begin(); it != words.end(); ++it) {
                    if (*it == word1) {
                        words.insert(it, word2);
                    }
                }
                break;

            case 'p': 
                for (const auto& word : words) {
                    std::cout << word << " ";
                }
                std::cout << std::endl;
                break;

            default:
                std::cout << "Unknown command: " << command << std::endl;
                break;
        }
    }

    return 0;
}
