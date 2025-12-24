#pragma once

#include <vector>

bool checkSafeState(
    int procCount,
    int resTypeCount,
    std::vector<std::vector<int>>& allocatedMatrix,
    std::vector<std::vector<int>>& maxMatrix,
    std::vector<int>& availableVector,
    std::vector<int>& safeOrder
);

bool handleResourceRequest(
    int requesterPid,
    std::vector<int>& requestVector,
    int procCount,
    int resTypeCount,
    std::vector<std::vector<int>>& allocatedMatrix,
    std::vector<std::vector<int>>& maxMatrix,
    std::vector<int>& availableVector
);
