#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include "domino_tools.h"

using namespace std;
using namespace std::chrono;

int main() {
    int dataSize = 0;
    int threadsNum = 0;

    cout << "DOMINO ANALYSIS SYSTEM" << endl;

    while (true) {
        cout << "Введите размер массива данных (min 100): ";
        if (cin >> dataSize && dataSize >= 100) {
            break;
        } else {
            cout << "Ошибка ввода! Введите целое число >= 100." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }

    while (true) {
        cout << "Введите количество потоков (1-16): ";
        if (cin >> threadsNum && threadsNum >= 1 && threadsNum <= 16) {
            break;
        } else {
            cout << "Ошибка ввода! Введите число от 1 до 16." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }

    cout << endl << "Генерация данных..." << endl;
    vector<DominoBone> dataset = buildPartialDominoSet(dataSize);  
    cout << "Данные сгенерированы. Размер: " << dataset.size() << endl;
    cout << string(30, '-') << endl;

    auto timeStart1 = high_resolution_clock::now();
    
    vector<DominoBone> resultSingle = findMissingTilesSingle(dataset);  // Прямой вызов
    
    auto timeEnd1 = high_resolution_clock::now();
    double duration1 = duration<double, milli>(timeEnd1 - timeStart1).count();

    auto timeStart2 = high_resolution_clock::now();
    
    vector<DominoBone> resultMulti = findMissingTilesParallel(dataset, threadsNum);  // Прямой вызов
    
    auto timeEnd2 = high_resolution_clock::now();
    double duration2 = duration<double, milli>(timeEnd2 - timeStart2).count();

    cout << "РЕЗУЛЬТАТЫ ОБРАБОТКИ:" << endl;
    cout << string(30, '-') << endl;
    
    cout << "Время (1 поток):     " << duration1 << " ms" << endl;
    cout << "Время (" << threadsNum << " потоков):   " << duration2 << " ms" << endl;
    
    cout << string(30, '-') << endl;
    cout << "Недостающие кости (результат Single): ";
    printTiles(resultSingle);  // Прямой вызов
    
    // Проверка корректности (сравнение результатов)
    bool isCorrect = (resultSingle.size() == resultMulti.size());
    if (isCorrect) {
        for (size_t i = 0; i < resultSingle.size(); ++i) {
            if (resultSingle[i].leftPip != resultMulti[i].leftPip || 
                resultSingle[i].rightPip != resultMulti[i].rightPip) {
                isCorrect = false;
                break;
            }
        }
    }

    cout << "Статус проверки совпадения результатов: " 
         << (isCorrect ? "УСПЕХ " : "ОШИБКА ") << endl;

    cout << string(30, '=') << endl;

    return 0;
}
