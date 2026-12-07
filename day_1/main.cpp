#include <iostream>
#include <string.h>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <algorithm>

constexpr std::string f_name_id = "ids.txt";

std::unordered_map<int, int> setup() {
    std::ifstream file;
    file.open(f_name_id, std::ios::in);

    if (!file.is_open()) {
        std::cerr << "unable to open file : '" << f_name_id << "'" << std::endl;
    }

    std::string line;
    std::unordered_map<int, int> num_map;
    while (std::getline(file, line)) {
        try {
            int key = std::stoi(line);
            if (num_map.contains(key)) {
                num_map.at(key)++;
            } else {
                num_map.insert({key, 1});
            }
        } catch (std::invalid_argument const &e){
            std::cout << e.what() << std::endl;
        }
    }
    file.close();

    return num_map;
}

void part_one(const std::unordered_map<int, int>& num_map) {
    std::vector<std::pair<int, int>> elems(num_map.begin(), num_map.end());
    std::sort(elems.begin(), elems.end(), [](const std::pair<int, int> &left, const std::pair<int, int>& right) { return left.second > right.second; });

    int result = 1;
    for(int i = 0; i < 3; ++i) {
        result *= elems[i].first;
    }

    std::cout << result << std::endl;
}

void part_two(const std::unordered_map<int, int>& num_map) {
    std::vector<std::pair<int, int>> elems(num_map.begin(), num_map.end());
    std::sort(elems.begin(), elems.end(), [](const std::pair<int, int> &left, const std::pair<int, int>& right) { return left.second < right.second; });

    int result = 1;
    for(int i = 0; i < 3; ++i) {
        result *= elems[i].first;
    }

    std::cout << result << std::endl;    
}

int main() {
    std::unordered_map num_map = setup();
    part_one(num_map);
    // part_two(num_map);
}
