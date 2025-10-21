#include <iostream>
#include <string>
#include <map>
#include <fstream>
#include <sstream>
#include <algorithm> 
#include <cctype>    

std::string trim(const std::string& str) {
    const std::string WHITESPACE = " \n\r\t\f\v";
    size_t first = str.find_first_not_of(WHITESPACE);
    if (std::string::npos == first) {
        return "";
    }
    size_t last = str.find_last_not_of(WHITESPACE);
    return str.substr(first, (last - first + 1));
}
void loadDictionary(std::map<std::string, std::string>& dict, const std::string& filename) {
    std::ifstream file(filename);
    std::string line;
    if (!file.is_open()) {
        std::cerr << "Lỗi: Không thể mở tệp từ điển '" << filename << "'" << std::endl;
        return;
    }
    while (std::getline(file, line)) {
        std::string cleaned_line = trim(line);
        if (cleaned_line.empty() || cleaned_line[0] == '#') {
            continue;
        }
        std::stringstream ss(line);
        std::string key, value;
        if (std::getline(ss, key, ',') && std::getline(ss, value)) {
            dict[trim(key)] = trim(value);
        }
    }
    file.close();
}

std::string translate(const std::string& input) {
    static std::map<std::string, std::string> dict;
    static bool isLoaded = false;

    if (!isLoaded) {
        const std::string dictionaryFilename = "dictionary.txt";
        loadDictionary(dict, dictionaryFilename);
        isLoaded = true;
    }
    std::stringstream ss(input); 
    std::string word;
    std::string result;
    bool isFirstWord = true; 
    while (ss >> word) {
        if (!isFirstWord) {
            result += " ";
        }
        std::string lowercaseWord = word;
        std::transform(lowercaseWord.begin(), lowercaseWord.end(), lowercaseWord.begin(),
                       [](unsigned char c){ return std::tolower(c); });
        auto it = dict.find(lowercaseWord);
        if (it != dict.end()) {
            result += it->second;
        } else {
            result += word;
        }
        isFirstWord = false; 
    }

    return result;
}

int main() {
    std::cout<<translate("chịu luôn thua")<<std::endl;
    return 0;
}

