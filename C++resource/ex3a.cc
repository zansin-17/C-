/*
    ex3a.cc

    概要:課題3a/Exercise3a
    AUTHOR: Ryoya Torikai
    data : 2024-10-15

 */

#include<iostream>
#include<vector>

using std::cout;
using std::cin;

int main()
{
  int N;
  cin >>N;
  std::vector<int> X(N);

  for(int i = 0 ; i < N ; i++)
    {
      cin >> X[i];
    }

  std::vector<int> sum(N+1,0);

  for(int i = 0; i < N ; i++)
    {
      sum[i+1] = sum[i] +X[i];
    }

  int T;
  cin >> T;
  for(int i = 0 ; i < T ; i++)
    {
      int L,R;
      cin >> L >> R;
      cout << sum[R] - sum[L] <<std::endl;
    }
  
  return 0;
}
