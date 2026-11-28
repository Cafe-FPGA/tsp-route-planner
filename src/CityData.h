#pragma once

#include <string>
#include <unordered_map>
#include <vector>

#include "City.h"

class CityData {
public:
    // reads "id x y" lines and skips anything else (like the tsp header).
    // limit = 0 loads the whole file
    bool loadFromFile(const std::string& path, std::size_t limit, std::string& err);

    void clear();

    const std::vector<City>& cities() const { return cities_; }
    std::size_t size() const { return cities_.size(); }
    bool empty() const { return cities_.empty(); }
    const City& at(std::size_t index) const { return cities_.at(index); }

    int indexOf(int id) const;  // -1 if not found

    const std::string& sourcePath() const { return sourcePath_; }

private:
    std::vector<City> cities_;
    std::unordered_map<int, int> idToIndex_;
    std::string sourcePath_;
};
