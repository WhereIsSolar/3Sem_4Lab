#include "banker.h"
#include <iostream>

using namespace std;

bool checkSafeState(
    int procCount,
    int resTypeCount,
    vector<vector<int>>& allocatedMatrix,
    vector<vector<int>>& maxMatrix,
    vector<int>& availableVector,
    vector<int>& safeOrder
) {
    vector<vector<int>> needMatrix(procCount, vector<int>(resTypeCount));
    for (int p = 0; p < procCount; ++p)
        for (int r = 0; r < resTypeCount; ++r)
            needMatrix[p][r] = maxMatrix[p][r] - allocatedMatrix[p][r];

    vector<bool> isFinished(procCount, false);
    vector<int> workVector = availableVector;
    safeOrder.clear();

    int finishedCount = 0;
    while (finishedCount < procCount) {
        bool progressed = false;

        for (int p = 0; p < procCount; ++p) {
            if (isFinished[p]) continue;

            bool canRun = true;
            for (int r = 0; r < resTypeCount; ++r) {
                if (needMatrix[p][r] > workVector[r]) {
                    canRun = false;
                    break;
                }
            }

            if (canRun) {
                for (int r = 0; r < resTypeCount; ++r)
                    workVector[r] += allocatedMatrix[p][r];

                safeOrder.push_back(p);
                isFinished[p] = true;
                progressed = true;
                ++finishedCount;
            }
        }

        if (!progressed) return false;
    }

    return true;
}

bool handleResourceRequest(
    int requesterPid,
    vector<int>& requestVector,
    int procCount,
    int resTypeCount,
    vector<vector<int>>& allocatedMatrix,
    vector<vector<int>>& maxMatrix,
    vector<int>& availableVector
) {
    vector<vector<int>> needMatrix(procCount, vector<int>(resTypeCount));
    for (int p = 0; p < procCount; ++p)
        for (int r = 0; r < resTypeCount; ++r)
            needMatrix[p][r] = maxMatrix[p][r] - allocatedMatrix[p][r];

    for (int r = 0; r < resTypeCount; ++r) {
        if (requestVector[r] > needMatrix[requesterPid][r]) {
            cout << "Ошибка: Запрос превышает максимальную заявку!\n";
            return false;
        }
    }

    for (int r = 0; r < resTypeCount; ++r) {
        if (requestVector[r] > availableVector[r]) {
            cout << "Процесс должен ждать: ресурсы недоступны.\n";
            return false;
        }
    }

    for (int r = 0; r < resTypeCount; ++r) {
        availableVector[r] -= requestVector[r];
        allocatedMatrix[requesterPid][r] += requestVector[r];
        needMatrix[requesterPid][r] -= requestVector[r];
    }

    vector<int> tempSafeOrder;
    if (checkSafeState(procCount, resTypeCount, allocatedMatrix, maxMatrix, availableVector, tempSafeOrder)) {
        cout << "Запрос удовлетворён. Система остаётся в безопасном состоянии.\n";
        return true;
    } else {
        for (int r = resTypeCount - 1; r >= 0; --r) { 
            availableVector[r] += requestVector[r];
            allocatedMatrix[requesterPid][r] -= requestVector[r];
            needMatrix[requesterPid][r] += requestVector[r];
        }
        cout << "Запрос отклонён: приведёт к небезопасному состоянию.\n";
        return false;
    }
}
