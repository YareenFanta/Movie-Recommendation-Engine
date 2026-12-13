#include "RecommendationSystemLoader.h"
#include <fstream>
#include <sstream>

std::shared_ptr<RecommendationSystem> RecommendationSystemLoader::create_rs_from_movies(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file");
    }

    auto rs = std::make_shared<RecommendationSystem>();

    std::string line;
    while (std::getline(file,line)) {
        if (line.empty()) {
            continue;
        }
        std::istringstream iss(line);
        std::string movie_token;
        iss >> movie_token;

        size_t pos = movie_token.rfind('-');
        std::string name = movie_token.substr(0, pos);
        int year = std::stoi(movie_token.substr(pos+1));

        std::vector<double> features;
        double x;
        while (iss>>x) {
            features.push_back(x);
        }
        rs->add_movie_to_rs(name, year, features);
    }
    return rs;

}