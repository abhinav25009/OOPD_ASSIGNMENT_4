#include "../includes/QueryEngine.h"
#include <algorithm>

void QueryEngine::build(const std::vector<Learner>& ls) {
    index.clear();

    for (size_t i=0;i<ls.size();i++) {
        for (auto &p : ls[i].getCourses().getPast()) {
            if (p.second >= 9)
                index[p.first].insert(i);
        }
    }
}

std::vector<size_t> QueryEngine::find(const std::vector<std::string> &cs) const {
    if (cs.empty()) return {};

    if (!index.count(cs[0])) return {};
    std::set<size_t> ans = index.at(cs[0]);

    for (size_t i=1;i<cs.size();i++) {
        if (!index.count(cs[i])) return {};
        std::set<size_t> temp;

        std::set_intersection(ans.begin(), ans.end(),
                              index.at(cs[i]).begin(), index.at(cs[i]).end(),
                              std::inserter(temp, temp.begin()));

        ans = temp;
    }
    return {ans.begin(), ans.end()};
}
