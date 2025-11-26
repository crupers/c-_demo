#include <iostream>
#include <string>

using namespace std;

// Класс Товар
class Product {
public:
    string name;
    string code;
    string unit;
    double price;
    Product* next;

    // Конструктор
    Product(string n, string c, string u, double p) {
        name = n;
        code = c;
        unit = u;
        price = p;
        next = nullptr;
    }

   
    void show() {
        cout << name << " | " << code << " | " << unit << " | " << price << " руб." << endl;
    }
};

class ProductList {
private:
    Product* head;

public:
    ProductList() {
        head = nullptr;
    }

    
    void addProduct(string name, string code, string unit, double price) {
        Product* newProduct = new Product(name, code, unit, price);

        if (head == nullptr) {
            head = newProduct;
        }
        else {
            Product* temp = head;
            while (temp->next != nullptr) {
                temp = temp->next;
            }
            temp->next = newProduct;
        }
        cout << "Товар добавлен!" << endl;
    }

    void addFromConsole() {
        string name, code, unit;
        double price;

        cout << "Введите название: ";
        cin >> name;
        cout << "Введите код: ";
        cin >> code;
        cout << "Введите единицу измерения: ";
        cin >> unit;
        cout << "Введите цену: ";
        cin >> price;

        addProduct(name, code, unit, price);
    }

   
    void showAll() {
        if (head == nullptr) {
            cout << "Список пуст!" << endl;
            return;
        }

        cout << "Список товаров:" << endl;
        Product* temp = head;
        int count = 1;
        while (temp != nullptr) {
            cout << count << ". ";
            temp->show();
            temp = temp->next;
            count++;
        }
    }

    // Сортировка по возрастанию цены
    void sortUp() {
        if (head == nullptr || head->next == nullptr) return;

        bool swapped;
        do {
            swapped = false;
            Product* current = head;
            Product* prev = nullptr;

            while (current->next != nullptr) {
                if (current->price > current->next->price) {
                    // Меняем местами
                    Product* nextNode = current->next;
                    current->next = nextNode->next;
                    nextNode->next = current;

                    if (prev == nullptr) {
                        head = nextNode;
                    }
                    else {
                        prev->next = nextNode;
                    }

                    prev = nextNode;
                    swapped = true;
                }
                else {
                    prev = current;
                    current = current->next;
                }
            }
        } while (swapped);

        cout << "Отсортировано по возрастанию цены!" << endl;
    }


    // Очистка памяти
    void clear() {
        Product* current = head;
        while (current != nullptr) {
            Product* next = current->next;
            delete current;
            current = next;
        }
        head = nullptr;
    }
};

// Главное меню
void showMenu() {
    cout << "\n=== Меню ===" << endl;
    cout << "1. Добавить товар" << endl;
    cout << "2. Показать все" << endl;
    cout << "3. Сортировать по возрастанию" << endl;
    cout << "4. Выход" << endl;
    cout << "Выберите: ";
}

int main() {
    ProductList list;
    int choice;

    do {
        showMenu();
        cin >> choice;

        switch (choice) {
        case 1:
            list.addFromConsole();
            break;
        case 2:
            list.showAll();
            break;
        case 3:
            list.sortUp();
            break;
        case 4:
            cout << "Выход..." << endl;
            break;
        default:
            cout << "Неверный выбор!" << endl;
        }
    } while (choice != 5);

    list.clear();
    return 0;
}