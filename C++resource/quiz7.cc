#include<iostream>
#include<map>
#include<string>

int main()
{

  std::map<std::string,std::string> phonebook;

  phonebook["John"] = "555-0000";
  phonebook["Paul"] = "555-1111";
  phonebook["Ringo"] = "555-2222";
  phonebook["George"] = "555-3333";

  for(const auto& entry : phonebook)
    {
      std::cout << entry.first << "\t" << entry.second <<std::endl;  
    }

  return 0;
}
