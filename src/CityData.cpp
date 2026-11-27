#include "CityData.h"

#include <fstream>
#include <sstream>

// TODO Adam: temporary so the menu runs, replace with the real one

bool CityData::loadFromFile(const std::string& path, std::size_t limit, std::string& err) {
    std::ifstream in(path);
    if (!in) {
        err = "could not open " + path;
        return false;
    }

    clear();

    std::string line;
    while (std::getline(in, line)) {
        if (limit != 0 && cities_.size() >= limit) break;

        std::istringstream ss(line);
        City c;
        if (!(ss >> c.id >> c.x >> c.y)) continue;  // header / blank / EOF line

        if (idToIndex_.count(c.id)) continue;  // ignore duplicate ids
        idToIndex_[c.id] = static_cast<int>(cities_.size());
        cities_.push_back(c);
    }

    if (cities_.empty()) {
        err = "no cities found in " + path;
        return false;
    }
    sourcePath_ = path;
    return true;
}

void CityData::clear() {
    cities_.clear();
    idToIndex_.clear();
    sourcePath_.clear();
}

int CityData::indexOf(int id) const {
    auto it = idToIndex_.find(id);
    return it == idToIndex_.end() ? -1 : it->second;
}
