#include "RecommendationSystem.h"
#include "User.h"
#include <cmath>
#include <limits>
#include <queue>
#include <stdexcept>

constexpr double MIN_RATING = 1.0;
constexpr double MAX_RATING = 10.0;

struct ComparePair {
    bool operator()(const std::pair<double, sp_movie>& a, const std::pair<double, sp_movie>& b) const {
        if (a.first == b.first) {
            return *(b.second) < *(a.second);
        }
        return a.first > b.first;
    }
};

RecommendationSystem::RecommendationSystem()= default;

std::shared_ptr<Movie> RecommendationSystem::get_movie(const std::string& name, int year) const {
    const auto tmp = std::make_shared<Movie>(name, year);
    const auto it = _movie.find(tmp);
    if (it == _movie.end()) {
        return nullptr;
    }
    return it->first;
}

sp_movie RecommendationSystem::add_movie_to_rs(const std::string& name, int year,
                                               const std::vector<double>& features) {
    if (features.empty()) {
        throw std::invalid_argument("features cannot be empty");
    }
    if (!_movie.empty() && features.size() != _movie.begin()->second.size()) {
        throw std::invalid_argument("feature vector size must match existing movies");
    }
    for (const auto& f : features) {
        if (f < MIN_RATING || f > MAX_RATING) {
            throw std::invalid_argument("feature needs to be between 1 to 10");
        }
    }

    auto movie = std::make_shared<Movie>(name, year);
    const auto it = _movie.find(movie);
    if (it != _movie.end()) {
        it->second = features;
        return it->first;
    }

    _movie[movie] = features;
    return movie;
}

double RecommendationSystem::cosine_similarity(const std::vector<double>& a,
                                               const std::vector<double>& b) {
    double dot = 0.0;
    double norm_a = 0.0;
    double norm_b = 0.0;

    for (size_t i = 0; i < a.size(); ++i) {
        dot += a[i] * b[i];
        norm_a += a[i] * a[i];
        norm_b += b[i] * b[i];
    }

    const double denom = std::sqrt(norm_a) * std::sqrt(norm_b);
    if (denom == 0.0) {
        return 0.0;
    }
    return dot / denom;
}

sp_movie RecommendationSystem::recommend_by_content(const User& user) const {
    const rank_map& ranks = user.get_rank();
    if (ranks.empty() || _movie.empty()) {
        return nullptr;
    }

    double avg = 0.0;
    for (const auto& pair : ranks) {
        avg += pair.second;
    }
    avg /= static_cast<double>(ranks.size());

    const size_t feature_size = _movie.begin()->second.size();
    std::vector<double> preference(feature_size, 0.0);
    for (const auto& pair : ranks) {
        const double normalized = pair.second - avg;
        const std::vector<double>& features = _movie.at(pair.first);
        for (size_t i = 0; i < features.size(); ++i) {
            preference[i] += normalized * features[i];
        }
    }

    sp_movie best = nullptr;
    double best_score = std::numeric_limits<double>::lowest();
    for (const auto& pair : _movie) {
        if (ranks.find(pair.first) == ranks.end()) {
            const double score = cosine_similarity(preference, pair.second);
            if (score > best_score) {
                best_score = score;
                best = pair.first;
            }
        }
    }
    return best;
}

double RecommendationSystem::predict_movie_score(const User& user,
                                                   const sp_movie& movie,
                                                   int k) const {
    if (k <= 0 || !movie) {
        throw std::invalid_argument("k must be positive and movie cannot be null");
    }

    const auto movie_it = _movie.find(movie);
    if (movie_it == _movie.end()) {
        throw std::invalid_argument("Movie not found in RecommendationSystem");
    }

    const rank_map& ranks = user.get_rank();
    if (ranks.empty()) {
        return 0.0;
    }

    const std::vector<double>& movie_features = movie_it->second;
    using pair_t = std::pair<double, sp_movie>;
    std::priority_queue<pair_t, std::vector<pair_t>, ComparePair> pq;

    for (const auto& pair : ranks) {
        const double sim = cosine_similarity(_movie.at(pair.first), movie_features);
        pq.emplace(sim, pair.first);
        if (pq.size() > static_cast<size_t>(k)) {
            pq.pop();
        }
    }

    double numerator = 0.0;
    double denominator = 0.0;
    while (!pq.empty()) {
        const double sim = pq.top().first;
        const sp_movie& sp = pq.top().second;
        numerator += sim * ranks.at(sp);
        denominator += sim;
        pq.pop();
    }

    if (denominator == 0.0) {
        return 0.0;
    }
    return numerator / denominator;
}

sp_movie RecommendationSystem::recommend_by_cf(const User& user,
                                               const int k) const {
    const rank_map& ranks = user.get_rank();

    sp_movie best = nullptr;
    double best_score = std::numeric_limits<double>::lowest();

    for (const auto& pair: _movie) {
        if (ranks.find(pair.first) == ranks.end()) {
            const double score = predict_movie_score(user, pair.first, k);
            if (score > best_score) {
                best_score = score;
                best = pair.first;
            }
        }
    }
    return best;
}

std::ostream& operator<<(std::ostream& os, const RecommendationSystem& rs) {
    for (const auto& movie : rs._movie) {
        os<< *movie.first;
    }
    return os;
}