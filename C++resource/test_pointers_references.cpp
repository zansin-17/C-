#include <iostream>

int main()
{
  float* f;
  float e = 2.71828f;
  f = &e;
  cout << *f << std::endl;

  unsigned a[] = {10,9,8,7,6,5,4,3,2,1};

  unsigned* up;
  up = a;
  cout << "up points to : " << *up << " (same as a[0]: " << a[0] << ")" << std::endl;
  up += 3;
  cout << "up points to : " << *up << " (same as a[3]: " << a[3] << ")" << std::endl;
  up = &a[9];
  cout <<"up points to the last element of the array: " << *up << std::endl;

  int n = 20;
  float* fa = new float[n];

  for(int i = 0 ; i < n ; i++)
    {
      fa[i] = i / 11.0f;
    }

  for(int i = 0 ; i < n; i++)
    {
      cout << "fa[" << i << "] = " << fa[i] << std::endl;
    }

  delete[] fa;
  fa = nullptr;

  int m = 5;
  n = 5 ;
  double** dd;

  dd = new double*[m];

  for(int i = 0 ; i < m ; i++)
    {
      dd[i] = new double[n];
    }

  for(int i = 0 ; i < m ; i++)
    {
      for(int j = 0 ; j < n ; j++)
	{
	  dd[i][j] = i/(j +1.0);
	}
    }

  for(int i = 0 ; i < m ; i++)
    {
      for(int j = 0 ; j < n ; j++)
	{
	  cout << "dd[" << i << "][" << j <<"] = " << dd[i][j] << std::endl;
	}
    }

  for(int i = 0 ; i < m ; i++)
    {
      delete[] dd[i];
    }
  delete[] dd;
  dd = nullptr;
  
  return 0;
}
