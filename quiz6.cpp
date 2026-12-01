#include <iostream>
#include <string>
#include <list>

struct Tag {
    std::string tag;
    std::string element;
};

int main() {
   
    std::string xml = "<noun>I</noun> <verb>talk</verb> <adverb>about</adverb> <noun>running</noun>";

   
    std::list<Tag> words;
//list は++ ,--しか受け付けない、vector は+ 1 ,-1あり、list の例もあり、size_tは負をとらないint型みたいなやつ
    size_t pos = 0;

    while (pos < xml.size()) {
        
        size_t start_tag_open = xml.find('<', pos);
        if (start_tag_open == std::string::npos) break;

        size_t start_tag_close = xml.find('>', start_tag_open);
        if (start_tag_close == std::string::npos) break;

        std::string tag = xml.substr(start_tag_open + 1, start_tag_close - start_tag_open - 1);

        size_t element_start = start_tag_close + 1;
        size_t end_tag_open = xml.find("</", element_start);
        if (end_tag_open == std::string::npos) break;

        std::string element = xml.substr(element_start, end_tag_open - element_start);

        size_t end_tag_close = xml.find('>', end_tag_open);
        if (end_tag_close == std::string::npos) break;

        Tag t;
        t.tag = tag;
        t.element = element;
        words.push_back(t);

        pos = end_tag_close + 1;
    }

    for (const auto& word : words) {
        std::cout << "Tag: " << word.tag << ", Element: " << word.element << std::endl;
    }

    return 0;
}