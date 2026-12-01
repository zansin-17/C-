/*
    ex4.cc

    概要:課題4/Exercise4
    AUTHOR: Ryoya Torikai s1300080
    data : 2024-10-

 */

#include<iostream>
#include<string>
#include<vector>
#include<algorithm>
#include<numeric>
#include<iomanip>

using std::cout;
using std::cin;

double calmedian(std::vector<double> point)
{
  if(point.empty())return 0.0;
  
  sort(point.begin(),point.end());
  int n = point.size();
  if(n%2 == 0)
    {
      return (point[n/2 -1] + point[n/2]) / 2.0;
    }
  else
    {
      return point[n/2];
    }
}

int main()  
{
   std::string first_name,ID,last_name;
   int count=0;
   double midterm,finalexam;
   std::vector<double> point;
  const int idsize = 8;
  const int namesize = 12;
  const int pointsize = 3;
  std::string id2(idsize,'=');
  std::string name2(namesize,'=');
  std::string poi2(pointsize,'=');
  const std::string head = "+=" + name2 + "=+=" + name2 + "=+=" + id2 + "=+=" + poi2 + "==+=" + poi2 + "==+=" + poi2 + poi2 + "+=" + poi2 + poi2 + "+";

 std::string id(idsize,'-');
 std::string name(namesize,'-');
 std::string poi(pointsize,'-');
  
  cout<< head <<std::endl;
 
  while(cin >> ID >> first_name >> last_name >> midterm >> finalexam)
    {
      double num;
      while(cin >> num && num != -1)
	{
	  point.push_back(num);
	}
      
      int a =  namesize - last_name.size();
      int b = namesize - first_name.size();
      int c = idsize - ID.size();
      std::string spacename(a,' ');
      std::string spacefiname(b,' ');
      std::string spaceid(c,' ');
      
      if(count % 5 == 0 && count != 0)
	{
	  cout<< "+-" + name + "-+-" + name + "-+-" + id + "-+-" + poi + "--+-" + poi + "--+-" + poi + poi + "+-" + poi + poi + "+";
	  cout<< count<<std::endl;
	}

      double sum = accumulate(point.begin(),point.end(),0.0);
      double avg = sum / point.size();
      double median = calmedian(point);
      double totalscore = (midterm *0.2) + (finalexam *0.4) + (median *0.4);
      cout << "| " << last_name + spacename << " | " << first_name << spacefiname << " | " << ID << spaceid  << " |" << " " << std::fixed << std::setprecision(0) << sum << "  | " << std::fixed <<std::setprecision(1) << avg << " | " << std::fixed <<std::setprecision(1) << median << " | " << std::fixed <<std::setprecision(1) << totalscore << "  |" << std::endl ;
     
      count++;
    }
  
  cout<< head <<std::endl;
  
  return 0;
}

/*
メモ 
＋　＋　は文字列の結合に使う。異なる型を同時に出力できない
＜＜　出力は必ずこっちを使うこと。異なる型でも大丈夫
std::to_string int and double -> string able to cast
 */
