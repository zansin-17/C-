/*
    ex3b.cc

    概要:課題3b/Exercise3b
    AUTHOR: Ryoya Torikai
    data : 2024-10-15

 */

#include<iostream>
#include<vector>

using std::cout;
using std::cin;

int main()
{
  int T;
  cin >> T;
  std::vector<int> data;
  data.clear();

  for(int i = 0 ; i < T ; i++)
    {
      char command;
      int j;
      cin >> command >> j;

      if(command == 'a')
	{
	  int x;
	  cin >> x;
	  data.insert(data.begin() + j , x);
	}
      else if(command == 'd')
	{
	  data.erase(data.begin() + j);
	}
      else if(command == 'p')
	{
	  cout << data[j] << std::endl;
	}
    }
  
  return 0;
}
