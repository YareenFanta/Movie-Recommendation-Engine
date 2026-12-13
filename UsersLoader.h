//
// Created on 2/21/2022.
//
#ifndef USERFACTORY_H
#define USERFACTORY_H
#include "User.h"
#include "RecommendationSystemLoader.h"
#include <string>
#include <vector>

class UsersLoader {
    public:
    static std::vector<User> create_users(const std::string& users_file_path, const std::shared_ptr<RecommendationSystem>& rs);
};

#endif //USERFACTORY_H
