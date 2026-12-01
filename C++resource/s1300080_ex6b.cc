/*
    ex6b.cc

    概要:課題6b/Exercise6b
    AUTHOR: Ryoya Torikai
    data : 2024-10-29

 */

#include<iostream>
#include<string>
#include<vector>

int main()
{
  std::vector<std::string> words;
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
      for (auto it = words.begin(); it != words.end(); )
	{
	  if (*it == word1)
	    {
	      it = words.erase(it); // eraseが次のイテレータを返す
	    } else
	    {
	      ++it;
	    }
	}
      break;

    case 'r': 
      std::cin >> word1 >> word2;
      for (auto it = words.begin(); it != words.end(); ++it) {
	if (*it == word1) {
	  *it = word2;
	}
      }
      break;

    case 'i': 
      std::cin >> word1 >> word2;
      for (auto it = words.begin(); it != words.end(); ++it) {
	if (*it == word1) {
	  words.insert(it, word2);
	  break;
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
