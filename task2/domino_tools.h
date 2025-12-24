#ifndef DOMINO_TOOLS_H
#define DOMINO_TOOLS_H

#include <vector>
#include <string>

using namespace std;

struct DominoBone {
    int leftPip;
    int rightPip;
};

const int kMaxPip = 6;

vector<DominoBone> buildCompleteDominoSet();
vector<DominoBone> buildPartialDominoSet(int targetCount);

vector<DominoBone> findMissingTilesSingle(const vector<DominoBone>& tiles);
vector<DominoBone> findMissingTilesParallel(const vector<DominoBone>& tiles, int threadCount);

void printTiles(const vector<DominoBone>& tiles);

#endif
