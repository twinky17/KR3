#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <clocale>

using namespace std;

struct Ticket {
    int routeNumber;
    string departure;
    string destination;
    string date;
    int carriageNumber;
    int seatNumber;
};

int getMonth(const string& date) {
    string monthStr = date.substr(3, 2);
    return stoi(monthStr);
}

vector<Ticket> readTickets(const string& filename) {
    ifstream file(filename);
    vector<Ticket> tickets;

    if (!file.is_open()) {
        cerr << "Ошибка: не удалось открыть файл " << filename << endl;
        return tickets;
    }

    Ticket t;
    while (file >> t.routeNumber >> t.departure >> t.destination
        >> t.date >> t.carriageNumber >> t.seatNumber) {
        tickets.push_back(t);
    }

    file.close();
    cout << "Загружено билетов: " << tickets.size() << endl;
    return tickets;
}

int countTickets(const vector<Ticket>& tickets,
    const string& targetDestination,
    int targetMonth) {
    int count = 0;
    for (const auto& ticket : tickets) {
        if (ticket.destination == targetDestination &&
            getMonth(ticket.date) == targetMonth) {
            count++;
        }
    }
    return count;
}

int main() {

    string filename = "tickets.txt";
    vector<Ticket> tickets = readTickets(filename);

    if (tickets.empty()) {
        cout << "Нет данных для обработки." << endl;
        return 1;
    }

    string targetDestination;
    int targetMonth;

    cout << "Введите пункт назначения: ";
    cin >> targetDestination;

    cout << "Введите месяц (число от 1 до 12): ";
    cin >> targetMonth;

    int result = countTickets(tickets, targetDestination, targetMonth);

    cout << "\nКоличество проданных билетов в " << targetDestination
        << " в месяц " << targetMonth << ": " << result << endl;

    return 0;
}