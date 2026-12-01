#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>
#include <sstream>
using namespace std;

int main() {
    int N, M;
    cin >> N;
    cin.ignore();  // 改行を読み飛ばす

    // 行ごとの単語の出現位置を記録するマップ
    unordered_map<string, vector<int>> word_to_lines;

    // 各行を読み込み、単語を抽出してマップに記録
    for (int i = 1; i <= N; ++i) {
        string line;
        getline(cin, line);
        istringstream iss(line);
        string word;
        while (iss >> word) {
            word_to_lines[word].push_back(i);
        }
    }

    // 単語の数を読み込む
    cin >> M;
    cin.ignore();

    // 各単語の出現する行番号を出力
    for (int j = 0; j < M; ++j) {
        string query;
        getline(cin, query);

        if (word_to_lines.find(query) != word_to_lines.end()) {
            for (int line : word_to_lines[query]) {
                cout << line << " ";
            }
            cout << endl;
        } else {
            cout << -1 << endl;
        }
    }

    return 0;
}
