#include "RecommendationSystemLoader.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

std::shared_ptr<RecommendationSystem> RecommendationSystemLoader::create_rs_from_movies(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file");
    }

    auto rs = std::make_shared<RecommendationSystem>();

    std::string line;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string movie_token;
        if (!(iss >> movie_token)) {
            continue;
        }

        const size_t pos = movie_token.rfind('-');
        if (pos == std::string::npos || pos == 0 || pos + 1 >= movie_token.size()) {
            throw std::invalid_argument("Invalid movie line format: " + movie_token);
        }
        const std::string name = movie_token.substr(0, pos);
        const int year = std::stoi(movie_token.substr(pos + 1));

        std::vector<double> features;
        double x;
        while (iss >> x) {
            features.push_back(x);
        }
        rs->add_movie_to_rs(name, year, features);
    }
    return rs;

}