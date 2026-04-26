#include <iostream>
#include <fstream>
#include <set>
#include <vector>
#include <clocale>

using namespace std;

int main() {
    setlocale(LC_ALL, "RU");

    ifstream file("sequences.txt");

    if (!file.is_open()) {
        cerr << "Ошибка: не удалось открыть файл sequences.txt" << endl;
        return 1;
    }

    vector<int> first;
    vector<int> second;

    int M, N;
    file >> M >> N;

    for (int i = 0; i < M; i++) {
        int num;
        file >> num;
        first.push_back(num);
    }

    for (int i = 0; i < N; i++) {
        int num;
        file >> num;
        second.push_back(num);
    }

    file.close();

    cout << "Первая последовательность: ";
    for (int num : first) {
        cout << num << " ";
    }
    cout << endl;

    cout << "Вторая последовательность: ";
    for (int num : second) {
        cout << num << " ";
    }
    cout << endl;

    set<int> secondSet(second.begin(), second.end());

    set<int> result;
    for (int num : first) {
        if (secondSet.find(num) == secondSet.end()) {
            result.insert(num);
        }
    }

    cout << "\nМножество чисел из первой последовательности, которых нет во второй: ";
    if (result.empty()) {
        cout << "пусто";
    }
    else {
        for (int num : result) {
            cout << num << " ";
        }
    }
    cout << endl;

    cout << "Мощность множества: " << result.size() << endl;

    return 0;
}