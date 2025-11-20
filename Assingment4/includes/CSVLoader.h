#ifndef CSVLOADER_H
#define CSVLOADER_H

#include <string>
#include <vector>
#include <optional>
#include <fstream>
#include <sstream>
#include <iostream>

#include "Learner.h"

class CSVLoader {
public:
    static std::optional<int> toInt(const std::string &s);

    static std::vector<Learner> load(const std::string &path);
};

#endif
