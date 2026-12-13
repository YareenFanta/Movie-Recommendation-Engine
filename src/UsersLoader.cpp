#include "UsersLoader.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

constexpr double MIN_RATING = 1.0;
constexpr double MAX_RATING = 10.0;

std::vector<User> UsersLoader::create_users(const std::string& users_file_path,
                                            const std::shared_ptr<RecommendationSystem>& rs) {
    if (!rs) {
        throw std::invalid_argument("RecommendationSystem pointer cannot be null");
    }

    std::ifstream file(users_file_path);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open user file");
    }

    std::string header;
    if (!std::getline(file, header)) {
        return {};
    }

    std::istringstream hss(header);
    std::vector<sp_movie> movies;
    std::string token;

    while (hss >> token) {
        const size_t pos = token.rfind('-');
        if (pos == std::string::npos || pos == 0 || pos + 1 >= token.size()) {
            throw std::invalid_argument("Invalid movie header token: " + token);
        }
        const std::string name = token.substr(0, pos);
        const int year = std::stoi(token.substr(pos + 1));

        sp_movie movie = rs->get_movie(name, year);
        if (!movie) {
            throw std::invalid_argument("Movie not found in RecommendationSystem: " + token);
        }
        movies.push_back(movie);
    }

    std::vector<User> users;
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string username;
        if (!(iss >> username)) {
            continue;
        }

        rank_map ranking(0, sp_movie_hash, sp_movie_equal);
        for (const auto& movie : movies) {
            std::string val;
            if (!(iss >> val)) {
                throw std::invalid_argument("Missing rating entry for user: " + username);
            }
            if (val == "NA") {
                continue;
            }
            const double rating = std::stod(val);
            if (rating < MIN_RATING || rating > MAX_RATING) {
                throw std::invalid_argument("Rating is out of range");
            }
            ranking[movie] = rating;
        }
        users.emplace_back(username, std::move(ranking), rs);
    }
    return users;
}