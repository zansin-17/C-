#include <iostream>
#include <list>
#include <string>
#include <algorithm>

// 逆順で比較するcompare関数
bool compare(const std::string &a, const std::string &b) {
    return a > b; // 辞書順の逆順で比較
}

int main() {
    std::list<std::string> IDs;
    std::string input;

    // (1) cinから空になるまで文字列を読み込む
    while (std::getline(std::cin, input) && !input.empty()) {
        IDs.push_back(input); // 読み込んだ文字列をlistに保存
    }

    // (2) アルファベットの逆順でソート
    IDs.sort(compare);

    // (3) ソートされた文字列を出力
    for (const auto &id : IDs) {
        std::cout << id << std::endl;
    }

    return 0;
}
