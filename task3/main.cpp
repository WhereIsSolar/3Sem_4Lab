#include "banker.h"
#include <iostream>
#include <vector>

using namespace std;

int main() {
    int procCount, resTypeCount;

    cout << "Введите количество процессов: ";
    cin >> procCount;
    cout << "Введите количество типов ресурсов: ";
    cin >> resTypeCount;

    vector<vector<int>> allocatedMatrix(procCount, vector<int>(resTypeCount));
    vector<vector<int>> maxMatrix(procCount, vector<int>(resTypeCount));
    vector<int> availableVector(resTypeCount);

    cout << "Введите матрицу выделения (" << procCount << "x" << resTypeCount << "):\n";
    for (int p = 0; p < procCount; ++p)
        for (int r = 0; r < resTypeCount; ++r)
            cin >> allocatedMatrix[p][r];

    cout << "Введите матрицу максимальных потребностей (" << procCount << "x" << resTypeCount << "):\n";
    for (int p = 0; p < procCount; ++p)
        for (int r = 0; r < resTypeCount; ++r)
            cin >> maxMatrix[p][r];

    cout << "Введите вектор доступных ресурсов (" << resTypeCount << " элементов):\n";
    for (int r = 0; r < resTypeCount; ++r)
        cin >> availableVector[r];

    vector<int> safeOrder;
    if (checkSafeState(procCount, resTypeCount, allocatedMatrix, maxMatrix, availableVector, safeOrder)) {
        cout << "\nСистема находится в БЕЗОПАСНОМ состоянии.\nБезопасная последовательность: ";
        for (int idx = 0; idx < (int)safeOrder.size(); ++idx) {
            cout << "P" << safeOrder[idx];
            if (idx != (int)safeOrder.size() - 1) cout << " -> ";
        }
        cout << "\n\n";
    } else {
        cout << "\nСистема находится в НЕБЕЗОПАСНОМ состоянии! Возможна блокировка.\n\n";
        return 0;
    }

    int requesterPid;
    cout << "Введите ID процесса, запрашивающего ресурсы: ";
    cin >> requesterPid;

    if (requesterPid < 0 || requesterPid >= procCount) {
        cout << "Некорректный ID процесса.\n";
        return 1;
    }

    vector<int> requestVector(resTypeCount);
    cout << "Введите вектор запроса (" << resTypeCount << " элементов): ";
    for (int r = 0; r < resTypeCount; ++r)
        cin >> requestVector[r];

    handleResourceRequest(requesterPid, requestVector, procCount, resTypeCount,
                          allocatedMatrix, maxMatrix, availableVector);

    return 0;
}
