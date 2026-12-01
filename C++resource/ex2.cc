/*
    ex2.cc

    概要:課題2/Exercise2
    AUTHOR: Ryoya Torikai
    data : 2024-10-7

 */

#include<iostream>
#include<string>

using std::cout;
using std::cin;

int main()
{
  std::string first_name,ID,last_name;
  int count=0;
  const int idsize = 8;
  const int namesize = 12;
  const std::string id(idsize,'=');
  const std::string name(namesize,'=');
  const std::string head = "+=" + name + "=+=" + name + "=+=" + id + "=+";
  
  cout<< head <<std::endl;
 
  while(cin >> ID >> first_name >> last_name)
    {
      int a =  namesize - last_name.size();
      int b = namesize - first_name.size();
      int c = idsize - ID.size();
      std::string spacename(a,' ');
      std::string spacefiname(b,' ');
      std::string spaceid(c,' ');
      
      if(count % 5 == 0 && count != 0)
	{
	  cout<< "+-" + name + "-+-" + name + "-+-" + id + "-+";
	  cout<< count<<std::endl;
	}
      
      cout << "| " + last_name + spacename + " | " + first_name + spacefiname + " | " + ID + spaceid  + " |" << std::endl ;
     
      count++;
    }
  
  cout<< head <<std::endl;
  return 0;
}
