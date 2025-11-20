#include "../includes/CSVLoader.h"

std::optional<int> CSVLoader::toInt(const std::string &s) {
    try {
        size_t idx;
        int x = std::stoi(s, &idx);
        if (idx != s.size()) return std::nullopt;
        return x;
    } catch (...) { return std::nullopt; }
}

std::vector<Learner> CSVLoader::load(const std::string &path) {
    std::ifstream f(path);
    if (!f.is_open()) {
        std::cerr << "Cannot open file " << path << "\n";
        return {};
    }

    std::string line;
    std::getline(f, line); // skip header

    std::vector<Learner> list;

    while (std::getline(f, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string n, idS, d, yS, pastS, actS;

        std::getline(ss, n, ',');
        std::getline(ss, idS, ',');
        std::getline(ss, d, ',');
        std::getline(ss, yS, ',');
        std::getline(ss, pastS, ',');
        std::getline(ss, actS, ',');

        auto yr = toInt(yS);
        if (!yr) continue;

        Learner::ID id = (toInt(idS) ? Learner::ID(toInt(idS).value())
                                     : Learner::ID(idS));

        Learner L(n, id, d, yr.value());

        // parse past courses
        std::stringstream ps(pastS);
        std::string t;
        while (std::getline(ps, t, '|')) {
            auto pos = t.find(':');
            if (pos == std::string::npos) continue;
            auto g = toInt(t.substr(pos+1));
            if (!g) continue;
            L.addPast(t.substr(0,pos), g.value());
        }

        // parse active courses
        std::stringstream as(actS);
        while (std::getline(as, t, '|')) {
            auto x = toInt(t);
            if (x) L.addActive(x.value());
            else   L.addActive(t);
        }

        list.push_back(L);
    }

    return list;
}
