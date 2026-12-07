#include <iostream>
#include <fstream>
#include <vector>
#include <print>

constexpr std::string fwaypoints = "waypoints.txt";
constexpr std::string fprogram = "input.txt";

int get_steps_to_next_waypoint(std::string const &input, const char& nxt_char, int cursor_pos) {
    int steps = 1;

    while (input[(cursor_pos + steps) % input.size()] != nxt_char) {
        steps++;
    }

    return steps;
}

void part_one(const std::string waypoints, const std::string program) {
    int cursor = 0;
    for (const char& c : program) {
        cursor += get_steps_to_next_waypoint(waypoints, c, cursor);
    }

    std::println("cursor done at : {}", cursor);
}

void part_two(const std::string waypoints, std::string program) {
    int cursor = 0;
    std::vector<int> outputs;
    while (program.size() != 0) {
        outputs.clear();
        for (int i = 0; i < int(program.size()); ++i) {
            outputs.push_back(get_steps_to_next_waypoint(waypoints, program[i], cursor));
        }
        auto result = std::max_element(outputs.begin(), outputs.end());
        int index = std::distance(outputs.begin(), result);
        program.erase(index, 1);
        cursor += *result;
    }

    std::println("cursor done at : {}", cursor);
}

std::pair<std::string, std::string> setup() {
    std::ifstream file;
    file.open(fwaypoints, std::ios::in);

    if (!file.is_open()) {
        std::perror(std::string("could not open file '" + fwaypoints + "'").c_str());
        std::exit(-1);
    }

    std::string waypoints;
    if (!std::getline(file, waypoints)) {
        std::cerr << "read nothing from file!, shutting down." << std::endl;
    };

    file.close();

    file.open(fprogram, std::ios::in);
    if (!file.is_open()) {
        std::perror(std::string("could not open file " + fprogram).c_str());
        std::exit(-1);
    }

    std::string program;
    if (!std::getline(file, program)) {
        std::cerr << "read nothing from file!, shutting down." << std::endl;
    };

    file.close();

    return std::make_pair(waypoints, program);
}

int main() {
    std::pair<std::string, std::string> inputs = setup();
    
    part_one(inputs.first, inputs.second);
    part_two(inputs.first, inputs.second);

    return 0;
}
