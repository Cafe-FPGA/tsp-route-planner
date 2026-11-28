#include "Menu.h"
#include <chrono>
#include <filesystem>
#include <iostream>
#include "Distance.h"
#include "GreedyEdge.h"
#include "ImageExport.h"
#include "Input.h"
#include "NearestNeighbor.h"
#include "Output.h"
using namespace std;

const string DEFAULT_FILE = "data/usa100k.txt";
const string RESULTS_FOLDER = "results";

void Menu::run() {
    cout << "==============================================" << endl;
    cout << "  Route Planning at Scale" << endl;
    cout << "  Nearest Neighbor vs. Greedy Edge" << endl;
    cout << "==============================================" << endl;

    while (true) {
        printMenu();
        int choice = readInt("Choose an option: ", 1, 7);

        if (choice == 1)
            loadDataset();
        else if (choice == 2)
            setStartCity();
        else if (choice == 3)
            runNearestNeighbor();
        else if (choice == 4)
            runGreedyEdge();
        else if (choice == 5)
            runBoth();
        else if (choice == 6)
            exportImage();
        else
            break;
    }
    cout << "Bye!" << endl;
}

void Menu::printMenu() {
    cout << endl;
    if (data.empty())
        cout << "Dataset: (none loaded)" << endl;
    else
        cout << "Dataset: " << fileName << " (" << addCommas(data.size(), 0) << " cities)" << endl;

    if (startIndex >= 0)
        cout << "Start:   city " << data.at(startIndex).id << endl;
    else
        cout << "Start:   (not set)" << endl;

    cout << "----------------------------------------------" << endl;
    cout << " 1. Load dataset" << endl;
    cout << " 2. Set starting city" << endl;
    cout << " 3. Run Nearest Neighbor" << endl;
    cout << " 4. Run Greedy Edge" << endl;
    cout << " 5. Run both and compare" << endl;
    cout << " 6. Export route as an image" << endl;
    cout << " 7. Exit" << endl;
    cout << "----------------------------------------------" << endl;
}

bool Menu::loadFile(const string& file, int limit) {
    // if a start city was already picked, try to keep it after reloading
    int oldStartId = -1;
    if (startIndex >= 0)
        oldStartId = data.at(startIndex).id;

    auto start = chrono::steady_clock::now();
    string err;
    bool ok = data.loadFromFile(file, limit, err);
    auto end = chrono::steady_clock::now();
    double ms = chrono::duration<double, milli>(end - start).count();

    // old results don't make sense with different data
    lastNN = RunResult();
    lastGreedy = RunResult();
    startIndex = -1;

    if (!ok) {
        cout << "Couldn't load the dataset: " << err << endl;
        fileName = "";
        return false;
    }

    fileName = file;
    cout << "Loaded " << addCommas(data.size(), 0) << " cities in " << formatTime(ms) << "." << endl;

    if (oldStartId != -1 && data.indexOf(oldStartId) != -1) {
        startIndex = data.indexOf(oldStartId);
        cout << "Kept city " << oldStartId << " as the starting city." << endl;
    }
    return true;
}

void Menu::loadDataset() {
    string file = trim(readLine("Dataset file (press enter for " + DEFAULT_FILE + "): "));
    if (file.empty())
        file = DEFAULT_FILE;
    int limit = readInt("How many cities? (0 for all of them): ", 0, 1000000);
    loadFile(file, limit);
}

void Menu::setStartCity() {
    if (data.empty()) {
        cout << "Load a dataset first (option 1)." << endl;
        return;
    }

    cout << "Use the city id from the data file. The first one loaded is " << data.at(0).id << "." << endl;
    while (true) {
        string line = readLine("Starting city id (enter to cancel): ");
        if (trim(line).empty())
            return;

        long long id;
        if (!parseInt(line, id)) {
            cout << "That's not a number." << endl;
            continue;
        }
        int index = data.indexOf((int)id);
        if (index == -1) {
            cout << "There's no city with id " << id << " in the loaded data." << endl;
            continue;
        }

        startIndex = index;
        City c = data.at(index);
        cout << "Starting city set to " << c.id << " (" << c.x << ", " << c.y << ")." << endl;
        return;
    }
}

// makes sure there's data and a start city before running anything
bool Menu::readyToRun() {
    if (data.empty()) {
        cout << "Load a dataset first (option 1)." << endl;
        return false;
    }
    if (startIndex < 0) {
        cout << "You need to pick a starting city first." << endl;
        setStartCity();
    }
    return startIndex >= 0;
}

RunResult Menu::runAlgorithm(const string& name, vector<int> (*algorithm)(const vector<City>&, int)) {
    cout << "Running " << name << " on " << addCommas(data.size(), 0) << " cities..." << flush;

    RunResult r;
    r.name = name;

    // only the algorithm itself gets timed
    auto start = chrono::steady_clock::now();
    r.route = algorithm(data.cities(), startIndex);
    auto end = chrono::steady_clock::now();
    r.ms = chrono::duration<double, milli>(end - start).count();
    cout << " done." << endl;

    r.valid = isValidRoute(r.route, data.size(), startIndex);
    if (r.valid)
        r.length = tourLength(data.cities(), r.route);
    else
        cout << "The route " << name << " gave back isn't valid!" << endl;
    return r;
}

void Menu::runNearestNeighbor() {
    if (!readyToRun())
        return;
    lastNN = runAlgorithm("Nearest Neighbor", nearestNeighborTour);
    printResult(data.cities(), lastNN);
    saveResult(lastNN);
}

void Menu::runGreedyEdge() {
    if (!readyToRun())
        return;
    lastGreedy = runAlgorithm("Greedy Edge", greedyEdgeTour);
    printResult(data.cities(), lastGreedy);
    saveResult(lastGreedy);
}

void Menu::runBoth() {
    if (!readyToRun())
        return;
    lastNN = runAlgorithm("Nearest Neighbor", nearestNeighborTour);
    lastGreedy = runAlgorithm("Greedy Edge", greedyEdgeTour);

    printResult(data.cities(), lastNN);
    printResult(data.cities(), lastGreedy);
    printComparison(lastNN, lastGreedy);

    saveResult(lastNN);
    saveResult(lastGreedy);
}

void Menu::exportImage() {
    bool haveNN = !lastNN.route.empty();
    bool haveGreedy = !lastGreedy.route.empty();
    if (!haveNN && !haveGreedy) {
        cout << "Nothing to export yet, run one of the algorithms first." << endl;
        return;
    }

    // if both have been run, ask which one
    RunResult* pick = haveNN ? &lastNN : &lastGreedy;
    if (haveNN && haveGreedy) {
        cout << "  1. Nearest Neighbor" << endl;
        cout << "  2. Greedy Edge" << endl;
        int which = readInt("Which route? ", 1, 2);
        pick = (which == 1) ? &lastNN : &lastGreedy;
    }

    string defaultName = RESULTS_FOLDER + "/" + (pick == &lastNN ? "nearest_neighbor_" : "greedy_edge_") +
                         to_string(data.size()) + ".bmp";
    string file = trim(readLine("Save as (press enter for " + defaultName + "): "));
    if (file.empty())
        file = defaultName;

    // make the folder if it isn't there
    filesystem::path folder = filesystem::path(file).parent_path();
    if (!folder.empty())
        filesystem::create_directories(folder);

    if (exportRoute(file, data.cities(), pick->route))
        cout << "Saved the " << pick->name << " route to " << file << endl;
    else
        cout << "Couldn't save the image to " << file << endl;
}

void Menu::saveResult(const RunResult& r) {
    if (!r.valid)
        return;  // don't put bad runs in the chart data
    filesystem::create_directories(RESULTS_FOLDER);
    string file = RESULTS_FOLDER + "/runs.csv";
    if (!saveResultToCsv(file, data.size(), data.at(startIndex).id, r))
        cout << "(couldn't write to " << file << ")" << endl;
}
