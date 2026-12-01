


#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>
#include <numeric>
#include <stdexcept>
#include <iomanip>

class Student_info {
public:
    // 型の定義
    using size_type = std::vector<double>::size_type;

    // コンストラクタ
    Student_info() : midterm(0), final(0) {} // デフォルトコンストラクタ
    Student_info(std::istream& in) { read(in); } // ストリームからの読み込みコンストラクタ

    // メンバ関数
    std::istream& read(std::istream&);
    double median() const;
    double grade() const;

    // アクセス関数
    std::string first_name() const { return firstName; }
    std::string last_name() const { return lastName; }
    std::string id() const { return studentID; }

private:
    // データメンバ
    std::string firstName;
    std::string lastName;
    std::string studentID;
    double midterm;
    double final;
    std::vector<double> homework;

    // ヘルパー関数
    double grade(double midterm, double final, const std::vector<double>& hw) const;
};

// 成績を計算する関数
double Student_info::grade() const {
    return grade(midterm, final, homework);
}

// メジアンの計算
double Student_info::median() const {
    if (homework.empty()) {
        throw std::domain_error("homework vector is empty");
    }
    std::vector<double> temp = homework;
    std::sort(temp.begin(), temp.end());
    size_type mid = temp.size() / 2;
    return temp.size() % 2 == 0 ? (temp[mid - 1] + temp[mid]) / 2 : temp[mid];
}

// グレード計算のヘルパー関数
double Student_info::grade(double midterm, double final, const std::vector<double>& hw) const {
    if (hw.empty()) {
        throw std::domain_error("no homework grades");
    }
    return 0.2 * midterm + 0.4 * final + 0.4 * median();
}

// 入力ストリームからのデータ読み込み
std::istream& Student_info::read(std::istream& in) {
  
  if(!(in >> firstName >> lastName >> studentID >> midterm >> final))
    {
      return in;
    }
    double hw;
    homework.clear();
    while (in >> hw) {
        homework.push_back(hw);
    }
    in.clear(); // ストリーム状態をクリア
    return in;
}

// 比較関数
bool compare(const Student_info& x, const Student_info& y) {
    return x.last_name() == y.last_name() ? x.first_name() < y.first_name() : x.last_name() < y.last_name();
}

int main() {
    std::ifstream infile("list9.txt");
    if (!infile) {
        std::cerr << "File not found: list9.txt" << std::endl;
        return 1;
    }

    int count = 0 ;
    std::vector<Student_info> students;
    Student_info record;
    while (record.read(infile)) {
        students.push_back(record);
    }

    // 学生をLastName, FirstName順にソート
    std::sort(students.begin(), students.end(), compare);

    std::cout << "+==============+==============+===========+=======+=======+" << std::endl;
    // 結果を出力
    for (const auto& student : students) {
      if(count % 5  == 0 && count != 0){
	std::cout << "+--------------+---------------+----------+-------+-------+"<< count << std::endl;
	count++;
	continue;
      }
      std::cout << "| " << std::setw(12) << std::left << student.id() << " | " << std::setw(12) << std::left << student.last_name() << " | " << std::setw(9) << std::left << student.first_name() << " | ";
        try {
            double med = student.median();
            double total = student.grade();
            std::cout << std::setw(5)<< std::fixed << std::setprecision(1) << med << " | " << std::setw(5) << std::fixed << std::setprecision(1) << total  << " | ";
        } catch (std::domain_error& e) {
            std::cout << " No exercises";
        }
        std::cout << std::endl;
	count++;
    }
    
    std::cout << "+==============+==============+===========+=======+=======+" << std::endl;
    return 0;
}
