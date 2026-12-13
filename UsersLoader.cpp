#include "UsersLoader.h"
#include <fstream>
#include <sstream>

#define MAX_RATING 10

std::vector<User> UsersLoader::create_users(const std::string& users_file_path, const std::shared_ptr<RecommendationSystem>& rs) {
    std::ifstream file(users_file_path);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open user file");
    }

    std::string header;
    std::getline(file, header);
    std::istringstream hss(header);
    std::vector<sp_movie> movies;
    std::string token;

    while (hss>>token) {
        size_t pos = token.find('-');
        std::string name = token.substr(0, pos);
        int year = std::stoi(token.substr(pos+1));
        movies.push_back(rs->get_movie(name,year));
    }

    std::vector<User> users;
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        std::istringstream iss(line);

        std::string username;
        iss>>username;

        rank_map ranking(0,sp_movie_hash, sp_movie_equal);
        for (const auto& movie : movies) {
            std::string val;
            iss >> val;
            if (val == "NA") {
                continue;
            }
            double rating = std::stod(val);
            if (rating < 1 || rating > MAX_RATING) {
                throw std::invalid_argument("Rating is out of range");
            }
            ranking[movie] = rating;
        }
        users.emplace_back(username, ranking,rs);
    }
    return users;
}