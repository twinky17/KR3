#include <iostream>
#include <clocale>

using namespace std;

struct Node {
    char data;
    Node* next;

    Node(char val) : data(val), next(nullptr) {}
};

Node* P = nullptr;
int listSize = 0;

void deleteList() {
    Node* current = P;
    while (current != nullptr) {
        Node* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    P = nullptr;
    listSize = 0;
}

void createList() {
    int n;
    cout << "Введите количество элементов: ";
    cin >> n;
    if (n < 1) {
        cout << "Ошибка: n должно быть >= 1" << endl;
        return;
    }
    deleteList();

    for (int i = 0; i < n; ++i) {
        char val;
        cout << "Введите символ для элемента " << i + 1 << ": ";
        cin >> val;
        Node* newNode = new Node(val);
        if (P == nullptr) {
            P = newNode;
        }
        else {
            Node* current = P;
            while (current->next != nullptr) {
                current = current->next;
            }
            current->next = newNode;
        }
    }
    listSize = n;
    cout << "Список создан." << endl;
}

void printList() {
    if (listSize == 0) {
        cout << "Список пуст" << endl;
        return;
    }

    cout << "Список: ";
    Node* current = P;
    while (current != nullptr) {
        cout << current->data;
        if (current->next != nullptr) cout << " -> ";
        current = current->next;
    }
    cout << endl;
}

void printAddresses() {
    if (listSize == 0) {
        cout << "Список пуст" << endl;
        return;
    }

    cout << "Адреса элементов списка:" << endl;
    Node* current = P;
    int index = 1;
    while (current != nullptr) {
        cout << "Элемент " << index << " (" << current->data << "): " << current << endl;
        current = current->next;
        index++;
    }
}

void menu() {
    int choice;
    do {
        cout << "\nМЕНЮ" << endl;
        cout << "1. Создать список" << endl;
        cout << "2. Вывести список" << endl;
        cout << "3. Вывести адреса элементов" << endl;
        cout << "4. Удалить список" << endl;
        cout << "5. Выход" << endl;
        cout << "Выбор: ";
        cin >> choice;

        switch (choice) {
        case 1: createList(); break;
        case 2: printList(); break;
        case 3: printAddresses(); break;
        case 4: deleteList(); cout << "Список удалён" << endl; break;
        case 5: cout << "Пока!" << endl; break;
        default: cout << "Ошибка" << endl;
        }
    } while (choice != 5);
}

int main() {
    setlocale(LC_ALL, "Russian");
    menu();
    deleteList();
    return 0;
}