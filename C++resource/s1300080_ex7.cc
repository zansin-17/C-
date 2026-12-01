/*
    s1300080_ex7.cc

    概要:課題7/Exercise7
    AUTHOR: Ryoya Torikai
    data : 2024-11-3

 */

#include <iostream>
#include <vector>
#include <string>
#include <cctype>　//isspace
#include <algorithm> //findなどのため
#include <map>

using namespace std;

bool space(char c) {
    return isspace(c);
}

bool not_space(char c) {
    return !isspace(c);
}

vector<string> split(const string& str) {
    vector<string> words;
    string::iterator i = str.begin();

    while (i != str.end()) {
        // 空白でない文字の位置を見つける
        i = find_if(i, str.end(), not_space);
        
        // 次の空白の位置を見つける
        string::iterator j = find_if(i, str.end(), space);

        // 単語が見つかった場合
        if (i != str.end()) {
            words.push_back(string(i, j));  // イテレータ i と j の範囲から文字列を生成
            i = j;  // 次の位置から探索を継続
        }
    }
    return words;
}

int main() {
    int N, M;
    cin >> N;  // 行数を読み取る
    cin.ignore();  // 改行を読み飛ばす

    map<string, vector<int>> word_map;  // 単語とその出現行を格納するマップ

    // N 行のテキストを読み込む
    for (int line_number = 1; line_number <= N; ++line_number) {
        string line;
        getline(cin, line);  // 行を読み込む

        // 行を単語に分割
        vector<string> words = split(line);

        // 各単語の出現行を記録
        for (const string& word : words) {
            word_map[word].push_back(line_number);  // 単語をマップに追加
        }
    }

    cin >> M;  // 単語数を読み取る
    cin.ignore();  // 改行を読み飛ばす

    // M 個の単語を読み込み、その出現行を出力
    for (int j = 0; j < M; ++j) {
        string query;
        getline(cin, query);  // 単語を読み込む

        // 単語がマップに存在するかを確認
        if (word_map.find(query) != word_map.end()) {
            for (int line : word_map[query]) {
                cout << line << " ";  // 単語が見つかった行を出力
            }
            cout << endl;  // 行の出力が終わったら改行
        } else {
            cout << -1 << endl;  // 単語が見つからなかった場合
        }
    }

    return 0;
}

