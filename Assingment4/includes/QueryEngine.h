#ifndef QUERYENGINE_H
#define QUERYENGINE_H

#include <vector>
#include <string>
#include <set>
#include <unordered_map>

#include "Learner.h"

class QueryEngine {
private:
    std::unordered_map<std::string, std::set<size_t>> index;

public:
    void build(const std::vector<Learner>& ls);
    std::vector<size_t> find(const std::vector<std::string> &courses) const;
};

#endif
