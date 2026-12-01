/*
    s1300080_ex5.cc

    概要:課題5/Exercise5
    AUTHOR: Ryoya Torikai
    data : 2024-10-26

 */

#include<iostream>
#include<list>
#include<string>
#include<algorithm>

struct WordCount {
  std::string Word;
  int Count;

  // コンストラクタを追加して、単語と出現回数を初期化
  WordCount(const std::string& word) : Word(word), Count(1) {}
};

int main() {
  std::string s;
  std::list<WordCount> words;

  // 標準入力から単語を読み込み
  while (std::cin >> s) {
    // 余分な文字を除去
    s.erase(0, s.find_first_not_of(" '\"("));
    s.erase(s.find_last_not_of(" '\".),") + 1);

    // 単語の最初の文字を小文字に変換
    if (s[0] >= 'A' && s[0] <= 'Z') {
      s[0] += 32;
    }

    // 単語が空でなければリストに処理
    if (!s.empty()) {
      bool isFound = false;
      for (auto& word : words) {
        if (word.Word == s) {
          isFound = true;
          // 出現回数を1増やす
          word.Count++;
          break;
        }
      }

      // 初めての単語ならリストに追加
      if (!isFound) {
        words.emplace_back(s);
      }
    }
  }

  // アルファベット順にソート
  words.sort([](const WordCount& a, const WordCount& b) {
    return a.Word < b.Word;
  });

  // 結果を出力
  for (const auto& w : words) {
    std::cout << w.Word << ": " << w.Count << std::endl;
  }

  return 0;
}
