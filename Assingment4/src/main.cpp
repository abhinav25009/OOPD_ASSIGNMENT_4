#include <iostream>
#include <sstream>

#include "../includes/CSVLoader.h"
#include "../includes/QueryEngine.h"
#include "../includes/ParallelSorter.h"

int main() {
    std::vector<Learner> data;
    QueryEngine QE;
    bool sorted = false;
    std::vector<Learner> sortedList;

    while (true) {
        std::cout << "\n1. Load CSV\n2. Sort by Name\n3. Show Original\n4. Show Sorted\n5. Query\n6. Exit\n> ";

        int c;
        std::cin >> c;
        std::cin.ignore();

        if (c == 1) {
            std::string f;
            std::cout << "File: ";
            std::getline(std::cin, f);

            data = CSVLoader::load(f);
            QE.build(data);
            sorted = false;

            std::cout << "Loaded " << data.size() << " entries.\n";
        }
        else if (c == 2) {
            sortedList = data;
            ParallelSorter::sort(sortedList,
                [](const Learner &A, const Learner &B){
                    return A.getName() < B.getName();
                }
            );
            sorted = true;
        }
        else if (c == 3) {
            for (auto &x : data) x.show();
        }
        else if (c == 4) {
            if (!sorted) { std::cout << "Sort first.\n"; continue; }
            for (auto &x : sortedList) x.show();
        }
        else if (c == 5) {
            std::cout << "Enter course list: ";
            std::string line;
            std::getline(std::cin,line);

            std::stringstream ss(line);
            std::vector<std::string> cs;
            std::string t;
            while (ss >> t) cs.push_back(t);

            auto res = QE.find(cs);
            for (auto i : res) data[i].show();
        }
        else break;
    }
}
