/*
    ex1.cc

    概要:課題１/Exercise1
    AUTHOR: Ryoya Torikai
    data : 2024-10-3

 */

#include<iostream>
#include<string>

using std::cout;
using std::cin;

int main()
{
  std::string first_name,middle_name,last_name;

  cout << "Please input your first name: "<<std::endl;
  cin >> first_name;
  cout << "Please input your middle name: "<<std::endl;
  cin >> middle_name;
  cout << "Please input your last name: "<<std::endl;
  cin >> last_name;

  const std::string greeting ="Hello, " + first_name + " "+ middle_name + " " + last_name + "!";
  const std::string space(greeting.size(),' ');
  const std::string second = "* " + space + " *";
  const std::string first(second.size(),'*');
  
  cout<< first << std::endl;
  cout<< second << std::endl;
  cout<< "* "+ greeting +" *" <<std::endl;
  cout<< second << std::endl;
  cout<< first << std::endl;
  
  return 0;
}

/*
In japanese
*****************************
*                           *
* Hello, 鳥飼 ー 遼矢! *
*                           *
*****************************

In long name
******************************************************************************************************************************
*                                                                                                                            *
* Hello, aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa! *
*                                                                                                                            *
******************************************************************************************************************************

 */
