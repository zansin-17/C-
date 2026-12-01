#include<iostream>
#include<algorithm>
#include<fstream>
#include<string>

int main(int argc, char* argv[])
{
  if(argc != 3)
    {
      std::cerr << "Error" <<std::endl;
      return -1;
    }

  std::ifstream infile(argv[1]);

  std::vector<std::string> words;
  std::string word;

  while (infile >> word)
    {
      words.push_back(word);
    }

  infile.close();

  std::sort(words.begin(),words.end());

  std::ofstream outfile(argv[2]);

  for(int i = 0 ; i < words.size() ; i++)
    {
      outfile << words[i] << std::endl;
    }

  outfile.close();
  return 0;
}
