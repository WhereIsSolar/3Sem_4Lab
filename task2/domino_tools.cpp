#include "domino_tools.h"
#include <iostream>
#include <thread>
#include <mutex>
#include <algorithm>

using namespace std;

mutex gPresenceMutex;

static void resetPresenceGrid(bool grid[kMaxPip + 1][kMaxPip + 1]) {
    for (int r = 0; r <= kMaxPip; ++r) {
        for (int c = 0; c <= kMaxPip; ++c) {
            grid[r][c] = false;
        }
    }
}

vector<DominoBone> buildCompleteDominoSet() {
    vector<DominoBone> fullSet;
    for (int a = 0; a <= kMaxPip; ++a) {
        for (int b = a; b <= kMaxPip; ++b) {
            fullSet.push_back({a, b});
        }
    }
    return fullSet;
}

vector<DominoBone> buildPartialDominoSet(int targetCount) {
    vector<DominoBone> output;
    vector<DominoBone> fullSet = buildCompleteDominoSet();

    int filled = 0;
    while (filled < targetCount) {
        for (const auto& tile : fullSet) {
            if (filled >= targetCount) break;

            if ((tile.leftPip == 3 && tile.rightPip == 3) || (tile.leftPip == 5 && tile.rightPip == 6)) {
                continue;
            }

            output.push_back(tile);
            ++filled;
        }
    }
    return output;
}

static void presenceWorker(const vector<DominoBone>& tiles, int beginIndex, int endIndex,
                           bool sharedGrid[kMaxPip + 1][kMaxPip + 1]) {
    bool localGrid[kMaxPip + 1][kMaxPip + 1];
    resetPresenceGrid(localGrid);

    for (int idx = beginIndex; idx < endIndex; ++idx) {
        int a = tiles[idx].leftPip;
        int b = tiles[idx].rightPip;
        if (a > b) swap(a, b);
        localGrid[a][b] = true;
    }

    lock_guard<mutex> guard(gPresenceMutex);

    for (int a = 0; a <= kMaxPip; ++a) {
        for (int b = a; b <= kMaxPip; ++b) {
            if (localGrid[a][b]) {
                sharedGrid[a][b] = true;
            }
        }
    }
}

vector<DominoBone> findMissingTilesSingle(const vector<DominoBone>& tiles) {
    bool presenceGrid[kMaxPip + 1][kMaxPip + 1];
    resetPresenceGrid(presenceGrid);

    for (const auto& tile : tiles) {
        int a = tile.leftPip;
        int b = tile.rightPip;
        if (a > b) swap(a, b);
        presenceGrid[a][b] = true;
    }

    vector<DominoBone> missingTiles;
    for (int a = 0; a <= kMaxPip; ++a) {
        for (int b = a; b <= kMaxPip; ++b) {
            if (!presenceGrid[a][b]) {
                missingTiles.push_back({a, b});
            }
        }
    }
    return missingTiles;
}

vector<DominoBone> findMissingTilesParallel(const vector<DominoBone>& tiles, int threadCount) {
    bool sharedGrid[kMaxPip + 1][kMaxPip + 1];
    resetPresenceGrid(sharedGrid);

    vector<thread> workers;

    int totalCount = (int)tiles.size();
    int blockSize = totalCount / threadCount;
    int extra = totalCount % threadCount;

    int beginIndex = 0;
    for (int t = 0; t < threadCount; ++t) {
        int endIndex = beginIndex + blockSize + (t < extra ? 1 : 0);
        workers.emplace_back(presenceWorker, ref(tiles), beginIndex, endIndex, sharedGrid);
        beginIndex = endIndex;
    }

    for (auto& th : workers) {
        if (th.joinable()) th.join();
    }

    vector<DominoBone> missingTiles;
    for (int a = 0; a <= kMaxPip; ++a) {
        for (int b = a; b <= kMaxPip; ++b) {
            if (!sharedGrid[a][b]) {
                missingTiles.push_back({a, b});
            }
        }
    }
    return missingTiles;
}

void printTiles(const vector<DominoBone>& tiles) {
    if (tiles.empty()) {
        cout << "Список пуст / None" << endl;
        return;
    }

    for (const auto& tile : tiles) {
        cout << "[" << tile.leftPip << "|" << tile.rightPip << "] ";
    }
    cout << endl;
}
