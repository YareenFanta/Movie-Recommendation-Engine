
#include "Movie.h"
#define HASH_START 17
#define RES_MULT 31

/**
 * hash function used for a unordered_map (implemented for you)
 * @param movie shared pointer to movie
 * @return an integer for the hash map
 */
std::size_t sp_movie_hash(const sp_movie& movie){
    std::size_t res = HASH_START;
    res = res * RES_MULT + std::hash<std::string>()(movie->get_name());
    res = res * RES_MULT + std::hash<int>()(movie->get_year());
    return res;
}

/**
 * equal function used for an unordered_map (implemented for you)
 * @param m1
 * @param m2
 * @return true if the year and name are equal else false
 */
bool sp_movie_equal(const sp_movie& m1, const sp_movie& m2) {
    if (!m1 || !m2) {
        return m1 == m2;
    }
    return !(*m1 < *m2) && !(*m2 < *m1);
}

Movie::Movie(std::string title, const int year): _name(std::move(title)), _year(year) {};

std::string Movie::get_name() const {
    return _name;
}

int Movie::get_year() const {
    return _year;
}

bool Movie::operator<(const Movie& m) const {
    if (_year < m._year) return true;
    if (_year > m._year) return false;
    if (_name < m._name) return true;
    return false;
}

std::ostream& operator<<(std::ostream& os, const Movie& m) {
    os << m._name <<" ("<< m._year << ")" << std::endl;
    return os;
}



