/*
 * @file SkeltonEx13.cpp
 * @brief Skelton of Ex-13 ofin PL04: Programming C++
 * @author Keitaro Naruse
 * @date 2022-11-17
 * @copyright MIT License
*/
#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <algorithm>
#include <iomanip>

/*
    Core class
        Provide core functions for student information
*/
class Core{
  //  Put code below
public:
  virtual ~Core() {}
  virtual Core* clone() const { return new Core(*this); }
  virtual std::istream& read(std::istream& in);
  virtual std::string name() const { return n; }
  virtual double grade() const;
  virtual bool valid() const { return !homework.empty(); }

protected:
  std::istream& read_common(std::istream& in);
  std::string n;
  double midterm = 0, final = 0;
  std::vector<double> homework;
};

/*
  Grad class
  Provide a class for a graduate student
*/
class Grad : public Core {
  //  Put code below
public:
  Grad* clone() const override { return new Grad(*this); }
  std::istream& read(std::istream& in) override;
  double grade() const override;

private:
  double thesis = 0;
  
};

/*
  Student_info class
  Provide a hundle class
*/
class Student_info{
  //  Put code below
  //  Student_info class should have valid() function

public:
  Student_info() : cp(nullptr) {}
  Student_info(const Student_info& other) : cp(nullptr) {
    if (other.cp) cp = other.cp->clone();
  }

  Student_info& operator=(const Student_info& other) {
    if (this != &other) {
      delete cp;
      cp = other.cp ? other.cp->clone() : nullptr;
    }
    return *this;
  }

  ~Student_info() { delete cp; }

  std::istream& read(std::istream& in) {
    delete cp;

    char type;
    in >> type;

    if (type == 'U') {
      cp = new Core;
    } else if (type == 'G') {
      cp = new Grad;
    } else {
      throw std::runtime_error("Unknown student type");
    }

    return cp->read(in);
  }

  std::string name() const { return cp ? cp->name() : throw std::runtime_error("Uninitialized Student_info"); }
  double grade() const { return cp ? cp->grade() : throw std::runtime_error("Uninitialized Student_info"); }
  bool valid() const { return cp && cp->valid(); }

  static bool compare(const Student_info& s1, const Student_info& s2) {
    return s1.name() < s2.name();
  }

private:
  Core* cp;

};

/*
  main()
*/
int main(int argc, char* argv[])
{
  std::vector<Student_info> students;
  Student_info record;
  std::string::size_type maxlen = 0;

  while( record.read(std::cin) ){
    maxlen = std::max( maxlen, record.name().size() );
    students.push_back( record );
  }
    
  std::sort(students.begin(), students.end(), Student_info::compare);
    
  for(std::vector<Student_info>::size_type i = 0; i != students.size(); ++i){
    std::cout << students[i].name()
	      << std::string(maxlen + 1 - students[i].name().size(), ' ');
    if( students[i].valid() ){
      double final_grade = students[i].grade();
      std::streamsize prec = std::cout.precision();
      std::cout << std::setprecision(3) << final_grade
		<< std::setprecision(prec);
    }
    else{
      std::cout << "Caanot evaluate";
    }
    std::cout << std::endl;
  }
    
  return 0;
}
