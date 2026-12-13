#include "User.h"
#include <stdexcept>

User::User(std::string name, rank_map ranking, std::shared_ptr<RecommendationSystem> recommendation)
    :_name(std::move(name)),_ranking(std::move(ranking)), _recommendation(std::move(recommendation)){}

std::string User::get_name() const {
    return _name;
}

const rank_map& User::get_rank() const {
    return _ranking;
}

void User::add_movie_to_user(const std::string &name, const int year,
                     const std::vector<double> &features,
                             const double rate) {
    const sp_movie movie = _recommendation->add_movie_to_rs(name, year, features);
    _ranking[movie] = rate;
}

sp_movie User::get_rs_recommendation_by_content() {
    return _recommendation->recommend_by_content(*this);
}

sp_movie User::get_rs_recommendation_by_cf(const int k) {
    return _recommendation->recommend_by_cf(*this, k);
}

double User::get_rs_prediction_score_for_movie(const std::string& name,
                                               const int year, const int k) {
    const sp_movie movie = _recommendation->get_movie(name, year);
    if (!movie) {
        throw std::invalid_argument("Movie not found in RecommendationSystem");
    }
    return _recommendation->predict_movie_score(*this, movie, k);
}

std::ostream& operator<<(std::ostream& os, const User& user) {
        os << "name: " << user.get_name() << "\n";
    os << *user._recommendation;
    os << std::endl;
    return os;
}