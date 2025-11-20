#ifndef COURSEMODEL_H
#define COURSEMODEL_H

#include <string>
#include <map>
#include <vector>
#include <optional>

// Generic course model where TActive is type of active course (string/int)
template<typename TActive>
class CourseModel {
private:
    std::map<std::string, int> past;              // course → grade
    std::vector<TActive> active;                  // active course codes

public:
    CourseModel() = default;

    void addPast(const std::string &c, int grade) {
        past[c] = grade;
    }

    void addActive(const TActive &c) {
        active.push_back(c);
    }

    const std::map<std::string,int>& getPast() const { return past; }
    const std::vector<TActive>& getActive() const { return active; }

    std::optional<int> gradeOf(const std::string &c) const {
        auto it = past.find(c);
        return (it == past.end()) ? std::nullopt : std::optional<int>(it->second);
    }
};

#endif
