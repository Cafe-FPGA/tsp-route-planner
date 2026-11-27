#pragma once
#include <string>
#include <vector>
#include "CityData.h"
#include "Tour.h"

class Menu {
public:
    void run();
    bool loadFile(const std::string& file, int limit);

private:
    void printMenu();
    void loadDataset();
    void setStartCity();
    void runNearestNeighbor();
    void runGreedyEdge();
    void runBoth();
    void exportImage();

    bool readyToRun();
    RunResult runAlgorithm(const std::string& name, std::vector<int> (*algorithm)(const std::vector<City>&, int));
    void saveResult(const RunResult& r);

    CityData data;
    std::string fileName;
    int startIndex = -1;
    RunResult lastNN;
    RunResult lastGreedy;
};
