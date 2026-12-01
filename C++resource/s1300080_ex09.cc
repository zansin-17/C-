/*



    概要:課題9/Exercise9
    AUTHOR: Ryoya Torikai
    data : 2024-11-11

 */


#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <stdexcept>
#include <numeric>
#include <fstream>
#include <limits>

class Student_info {
public:
    // インターフェース
    Student_info();
    Student_info(std::istream&);

    std::string first_name() const { return FirstName; }
    std::string last_name() const { return LastName; }
    std::string id() const { return ID; }
    double midterm() const { return Midterm; }
    double final() const { return Final; }
    double ex() const { return Ex; }
    double total() const { return Total; }
    std::vector<double> homework() const { return Homework; }
    bool valid() const { return !Homework.empty(); }

    std::istream& read(std::istream&);
    double grade() const;

private:
    // メンバ変数
    std::string FirstName, LastName, ID;
    double Midterm, Final, Ex, Total;
    std::vector<double> Homework;
};

// コンストラクタの実装
Student_info::Student_info() : Midterm(0), Final(0), Ex(0), Total(0) {}
Student_info::Student_info(std::istream& is) { read(is); }

// `read`メソッドの実装
std::istream& Student_info::read(std::istream& is) {
  if(!(is >> FirstName >> LastName >> ID >> Midterm >> Final >> Ex)){
    return is;
  }
  
  Homework.clear();
  double hw_score;
  while (is >> hw_score) {
    Homework.push_back(hw_score);
  }
  is.clear();  // ストリームの状態をクリア
  is.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // 残りの改行を無視
  
  //std::cout << "Read: " << FirstName << " " << LastName << " " << ID << " " << Midterm << " " << Final << std::endl;
  return is;
}

// `grade`メソッドの実装
double Student_info::grade() const {
    if (Homework.empty()) {
        throw std::domain_error("No exercises");
    }
    std::vector<double> temp = Homework;
    std::sort(temp.begin(), temp.end());
    size_t mid = temp.size() / 2;
    double homework_median = (temp.size() % 2 == 0) ? (temp[mid - 1] + temp[mid]) / 2 : temp[mid];
    return 0.2 * Midterm + 0.4 * Final + 0.4 * homework_median;
}

// `compare`関数
bool compare(const Student_info& x, const Student_info& y) {
    if (x.last_name() != y.last_name()) {
        return x.last_name() < y.last_name();
    } else {
        return x.first_name() < y.first_name();
    }
}

int main() {
    std::vector<Student_info> students;
    Student_info record;
    int count = 0;
    /* ファイルが開けなかった場合のエラーチェック
    if (!infile) {
        std::cerr << "File not found: list9.txt" << std::endl;
        return 1;
    } else {
        std::cout << "File opened successfully." << std::endl;
    }
    */
    
    // データの読み込み
    while (record.read(std::cin)) {
        students.push_back(record);
    }

    // 名前順でソート
    std::sort(students.begin(), students.end(), compare);

    std::cout << "+==============+==============+===========+=======+=======+" << std::endl;
    // 各学生のデータを出力
    for (std::vector<Student_info>::size_type i = 0; i != students.size(); ++i) {

      if(count % 5  == 0 && count != 0){
	std::cout << "+--------------+---------------+----------+-------+-------+"<< count << std::endl;
      }

        const Student_info& student = students[i];
	
        std::cout << "| " << std::setw(12) << std::left << student.first_name() << " | "
                  << std::setw(12) << std::left << student.last_name() << " | "
                  << std::setw(9) << std::left << student.id() << " | "
                  << std::setw(5) << std::fixed << std::setprecision(1) << student.midterm() << " | "
                  << std::setw(5) << std::fixed << std::setprecision(1) << student.final() << " | ";

        try {
            double total = student.grade();
            std::cout << std::setw(5) << std::fixed << std::setprecision(1) << total;
        } catch (std::domain_error& e) {
            std::cout << "No exercises";
        }
        std::cout << " |\n";
	count++;
    }

    // フッターを出力
    std::cout << "+==============+==============+===========+=======+=======+" << std::endl;

    return 0;
}
