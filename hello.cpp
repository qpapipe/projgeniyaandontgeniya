#include <iostream>
#include <fstream>
#include <cstring>
#include <vector>
#include <iomanip>

using namespace std;

const string CLIENT_FILE = "client.dat";
const string ITEM_FILE = "item.dat";

struct Client {
    int clientID;
    char firstName[50];
    char lastName[50];
    char steamID[20];
    double balance;
};

struct Item {
    int itemID;
    char name[100];
    double price;
    bool isTradable;
};

void saveClient(const Client& c) {
    ofstream file(CLIENT_FILE, ios::binary | ios::app);
    file.write((char*)&c, sizeof(Client));
    file.close();
}


void pressAnyKey() {
    cout << "\nНажмите Enter";
    cin.ignore();
    cin.get();
}

vector<Client> loadAllClients() {
    vector<Client> clients;
    ifstream file(CLIENT_FILE, ios::binary);
    Client c;
    while (file.read((char*)&c, sizeof(Client))) {
        clients.push_back(c);
    }
    file.close();
    return clients;
}

void viewAllClients() {
    vector<Client> clients = loadAllClients();
    
    cout << "\n=== КЛИЕНТЫ ===\n";
    cout << left << setw(5) << "ID" << setw(15) << "Имя" << setw(15) << "Фамилия" 
         << setw(15) << "SteamID" << setw(10) << "Баланс" << endl;
    cout << "--------------------------------------------------\n";
    
    for (const auto& c : clients) {
        cout << left << setw(5) << c.clientID << setw(15) << c.firstName 
             << setw(15) << c.lastName << setw(15) << c.steamID 
             << "$" << fixed << setprecision(2) << c.balance << endl;
    }
    cout << "Всего клиентов: " << clients.size() << endl;
    pressAnyKey();
    
}

vector<Item> loadAllItems() {
    vector<Item> items;
    ifstream file(ITEM_FILE, ios::binary);
    Item it;
    while (file.read((char*)&it, sizeof(Item))) {
        items.push_back(it);
    }
    file.close();
    return items;
}

int getNextItemID() {
    vector<Item> items = loadAllItems();
    if (items.empty()) return 1;
    return items.back().itemID + 1;
}

int getNextClientID() {
    vector<Client> clients = loadAllClients();
    if (clients.empty()) return 1;
    
    int maxID = 0;
    for (const auto& c : clients) {
        if (c.clientID > maxID) {
            maxID = c.clientID;
        }
    }
    return maxID + 1;
}

void saveItem(const Item& i) {
    ofstream file(ITEM_FILE, ios::binary | ios::app);
    file.write((char*)&i, sizeof(Item));
    file.close();
}

void addClient() {
    Client c;
    c.clientID = getNextClientID();
    
    cout << "Имя: "; cin.getline(c.firstName, 50);
    cout << "Фамилия: "; cin.getline(c.lastName, 50);
    cout << "SteamID: "; cin.getline(c.steamID, 20);
    cout << "Баланс ($): "; cin >> c.balance;
    cin.ignore();
    
    saveClient(c);
    cout << "Клиент добавлен! ID: " << c.clientID << endl;
    pressAnyKey();
}

void addItem() {
    Item it;
    it.itemID = getNextItemID();
    
    cout << "Название предмета: "; cin.getline(it.name, 100);
    cout << "Цена ($): "; cin >> it.price;
    cout << "Обмениваемый? (1 - да, 0 - нет): "; cin >> it.isTradable;
    cin.ignore();
 
    saveItem(it);
    cout << "Предмет добавлен! ID: " << it.itemID << endl;
    pressAnyKey();
}

void viewAllItems() {
    vector<Item> items = loadAllItems();
    
    if (items.empty()) {
        cout << "\n=== ПРЕДМЕТЫ DOTA 2 ===\n";
        cout << "Нет данных о предметах!\n";
        pressAnyKey();
        return;
    }
    
    cout << "\n=== ПРЕДМЕТЫ DOTA 2 ===\n";
    cout << left << setw(5) << "ID" << setw(40) << "Название" 
         << setw(15) << "Цена" << setw(15) << "Обмениваемый" << endl;
    cout << "---------------------------------------------------------------\n";
    
    for (const auto& it : items) {
        cout << left << setw(5) << it.itemID 
             << setw(40) << it.name 
             << "$" << fixed << setprecision(2) << setw(14) << it.price 
             << (it.isTradable ? "Да" : "Нет") << endl;
    }
    cout << "\nВсего предметов: " << items.size() << endl;
    pressAnyKey();
}


void showMainMenu() {
    cout << "================================\n";
    cout << "     DOTA 2 INVENTORY MANAGER   \n";
    cout << "================================\n";
    cout << "1. Работа с клиентами\n";
    cout << "2. Работа с предметами\n";
    cout << "3. Общая статистика\n";
    cout << "4. Выход\n";
    cout << "================================\n";
    cout << "Выберите раздел: ";
}

void showClientMenu() {
    int choice;
    do {
        cout << "================================\n";
        cout << "     РАБОТА С КЛИЕНТАМИ        \n";
        cout << "================================\n";
        cout << "1. Добавить клиента\n";
        cout << "2. Просмотреть всех клиентов\n";
        cout << "3. Просмотреть клиента по ID\n";
        cout << "4. Удалить клиента\n";
        cout << "5. Поиск клиентов\n";
        cout << "6. Статистика по клиентам\n";
        cout << "7. Сортировка клиентов\n";
        cout << "8. Назад в главное меню\n";
        cout << "================================\n";
        cout << "Выберите действие: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1: addClient(); break;
            case 2: viewAllClients(); break;
            case 8: break;
            default: 
                cout << "Неверный выбор!\n"; 
        }
    } while (choice != 8);
}

void showItemMenu() {
    int choice;
    do {
        cout << "================================\n";
        cout << "     РАБОТА С ПРЕДМЕТАМИ       \n";
        cout << "================================\n";
        cout << "1. Добавить предмет\n";
        cout << "2. Просмотреть все предметы\n";
        cout << "3. Просмотреть предмет по ID\n";
        cout << "4. Удалить предмет\n";
        cout << "5. Поиск предметов\n";
        cout << "6. Статистика по предметам\n";
        cout << "7. Сортировка предметов\n";
        cout << "8. Назад в главное меню\n";
        cout << "================================\n";
        cout << "Выберите действие: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1: addItem(); break;
            case 2: viewAllItems(); break;
            case 8: break;
            default: 
                cout << "Неверный выбор!\n"; 
        }
    } while (choice != 8);
}


int main() {
    int choice;
    do {
        showMainMenu();
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1: showClientMenu(); break;
            case 2: showItemMenu(); break;
        }
    } while (choice != 10);
    return 0;
}

