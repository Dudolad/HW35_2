#include <iostream>
#include <list>
#include <string>
#include <Windows.h>
using namespace std;

struct Taxi {
    string number;  
    string model;
    string driver;
    bool busy; 
};

void printTaxi(const Taxi& t) {
    cout << "Номер: " << t.number
        << " | Марка: " << t.model
        << " | Водій: " << t.driver
        << " | Статус: " << (t.busy ? "НА ВИКЛИКУ" : "ВІЛЬНЕ") << endl;
}

void showList(const list<Taxi>& lst) {
    if (lst.empty()) {
        cout << "Список порожній.\n";
        return;
    }
    for (const Taxi& t : lst) printTaxi(t);
}

list<Taxi>::iterator findTaxi(list<Taxi>& lst, const string& number) {
    for (auto it = lst.begin(); it != lst.end(); it++)
        if (it->number == number) return it;
    return lst.end();
}

int main() {

    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    list<Taxi> onTaxi;
    int choice;

    while (true) {
        cout << "\n=== МЕНЮ ===\n";
        cout << "1. Додати таксі у кінець списку\n";
        cout << "2. Додати таксі на початок\n";
        cout << "3. Додати таксі перед певним таксі\n";
        cout << "4. Видалити таксі\n";
        cout << "5. Показати всі таксі\n";
        cout << "6. Відправити таксі на виклик\n";
        cout << "7. Звільнити таксі\n";
        cout << "8. Показати лише вільні таксі\n";
        cout << "9. Показати лише таксі на виклику\n";
        cout << "0. Вийти\n";
        cout << "Ваш вибір: ";
        cin >> choice;

        if (choice == 0) break;

        if (choice == 1) {
            Taxi t;
            cout << "Номер: "; cin >> t.number;
            cout << "Марка авто: "; cin >> t.model;
            cout << "Водій: "; cin >> t.driver;
            t.busy = false;
            onTaxi.push_back(t);
        }

        else if (choice == 2) {
            Taxi t;
            cout << "Номер: "; cin >> t.number;
            cout << "Марка авто: "; cin >> t.model;
            cout << "Водій: "; cin >> t.driver;
            t.busy = false;
            onTaxi.push_front(t);
        }

        else if (choice == 3) {
            string num;
            cout << "Перед яким номером вставити? "; cin >> num;
            auto it = findTaxi(onTaxi, num);

            if (it == onTaxi.end()) {
                cout << "Таксі не знайдено.\n";
            }
            else {
                Taxi t;
                cout << "Номер: "; cin >> t.number;
                cout << "Марка авто: "; cin >> t.model;
                cout << "Водій: "; cin >> t.driver;
                t.busy = false;
                onTaxi.insert(it, t);
            }
        }

        else if (choice == 4) {
            string num;
            cout << "Введіть номер таксі для видалення: ";
            cin >> num;

            auto it = findTaxi(onTaxi, num);
            if (it == onTaxi.end()) cout << "Не знайдено.\n";
            else {
                onTaxi.erase(it);
                cout << "Видалено.\n";
            }
        }

        else if (choice == 5) showList(onTaxi);

        else if (choice == 6) {
            string num;
            cout << "Номер таксі що вирушає на виклик: ";
            cin >> num;

            auto it = findTaxi(onTaxi, num);
            if (it == onTaxi.end()) cout << "Не знайдено.\n";
            else {
                it->busy = true;
                cout << "Таксі вирушило на виклик.\n";
            }
        }

        else if (choice == 7) {
            string num;
            cout << "Номер таксі що звільнилося: ";
            cin >> num;

            auto it = findTaxi(onTaxi, num);
            if (it == onTaxi.end()) cout << "Не знайдено.\n";
            else {
                it->busy = false;
                cout << "Таксі тепер вільне.\n";
            }
        }

        else if (choice == 8) {
            cout << "\n=== ВІЛЬНІ ТАКСІ ===\n";
            for (const Taxi& t : onTaxi)
                if (!t.busy) printTaxi(t);
        }

        else if (choice == 9) {
            cout << "\n=== ТАКСІ НА ВИКЛИКУ ===\n";
            for (const Taxi& t : onTaxi)
                if (t.busy) printTaxi(t);
        }
    }

    return 0;
}