#include <iostream>
#include <list>
#include <string>


template <typename T>
void swap(T& a, T& b)
{
    T temp = a;
    a = b;
    b = temp;
}

int main()
{
  std::list<std::string> words;
  std::string input;
  while (std::cin >> input)
    {
      words.push_back(input);
    }

 
  for (auto it = words.begin(); std::next(it) != words.end(); ++it)
    {
      swap(*it, *std::next(it));  
      ++it;  
    }


  for (const auto& word : words)
    {
      std::cout << word << " ";
    }
  std::cout << std::endl;

  return 0;
}
