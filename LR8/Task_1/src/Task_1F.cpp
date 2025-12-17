#include "Task_1F.h"
#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

// Конструктор
ProductArray::ProductArray() {
    capacity = 5;
    data = new Product[capacity];
    size = 0;
}

// Деструктор
ProductArray::~ProductArray() {
    delete[] data;
}

// Расширение массива
void ProductArray::expand() {
    capacity *= 2;
    Product* newData = new Product[capacity];

    for (int i = 0; i < size; i++) {
        newData[i] = data[i];
    }

    delete[] data;
    data = newData;
}

// Добавление элемента
void ProductArray::add(const Product& p) {
    if (size == capacity) expand();
    data[size] = p;
    size++;
}

// Удаление элемента
void ProductArray::remove(int index) {
    if (index < 0 || index >= size) return;

    for (int i = index; i < size - 1; i++) {
        data[i] = data[i + 1];
    }
    size--;
}

// Очистка массива
void ProductArray::clear() {
    delete[] data;
    capacity = 5;
    data = new Product[capacity];
    size = 0;
}

// Ввод одного продукта
void inputProduct(Product& p) {
    cout << "\nНазвание: ";
    cin.ignore();
    cin.getline(p.name, MAX_NAME);

    cout << "Количество: ";
    cin >> p.quantity;

    cout << "Цех: ";
    cin >> p.workshop;

    cout << "Дата (ДД.ММ.ГГГГ): ";
    cin.ignore();
    cin.getline(p.date, MAX_DATE);

    cout << "Тип (1-код, 2-серийный): ";
    cin >> p.id_type;

    if (p.id_type == 1) {
        cout << "Код: ";
        cin >> p.id.code;
    } else {
        cout << "Серийный: ";
        cin.ignore();
        cin.getline(p.id.serial, 30);
    }
}

// 1. Ввод массива (3 способа)
void inputProducts(ProductArray& arr) {
    cout << "\n=== СПОСОБ ВВОДА ===";
    cout << "\n1. Заданное количество";
    cout << "\n2. До пустого названия";
    cout << "\n3. Пока пользователь говорит 'да'";
    cout << "\nВыбор: ";

    int choice;
    cin >> choice;

    if (choice == 1) {
        cout << "Сколько записей? ";
        int n;
        cin >> n;

        for (int i = 0; i < n; i++) {
            cout << "\nЗапись " << i + 1 << ":";
            Product p;
            inputProduct(p);
            arr.add(p);
        }
    }
    else if (choice == 2) {
        Product p;
        while (true) {
            cout << "\nВведите название (или Enter для выхода): ";
            cin.ignore();
            cin.getline(p.name, MAX_NAME);

            if (strlen(p.name) == 0) break;

            cout << "Количество: ";
            cin >> p.quantity;
            cout << "Цех: ";
            cin >> p.workshop;

            arr.add(p);
        }
    }
    else {
        char answer;
        do {
            Product p;
            inputProduct(p);
            arr.add(p);

            cout << "Еще? (y/n): ";
            cin >> answer;
        } while (answer == 'y' || answer == 'Y');
    }
}

// 2. Просмотр всех записей
void printAll(const ProductArray& arr) {
    if (arr.getSize() == 0) {
        cout << "Массив пуст\n";
        return;
    }

    cout << "\n=== ВСЕ ЗАПИСИ (" << arr.getSize() << ") ===\n";
    for (int i = 0; i < arr.getSize(); i++) {
        Product p = arr.getData()[i];
        cout << i + 1 << ". " << p.name << " | " << p.quantity
             << " шт. | Цех " << p.workshop << " | " << p.date << endl;
    }
}

// 3. Добавление новых записей
void addMore(ProductArray& arr) {
    cout << "\n=== ДОБАВЛЕНИЕ ===";
    Product p;
    inputProduct(p);
    arr.add(p);
    cout << "Добавлено!\n";
}

// 4. Поиск по цеху
void findWorkshop(const ProductArray& arr) {
    if (arr.getSize() == 0) {
        cout << "Массив пуст\n";
        return;
    }

    int workshop;
    cout << "Искать цех: ";
    cin >> workshop;

    cout << "\n=== РЕЗУЛЬТАТЫ ===";
    bool found = false;

    for (int i = 0; i < arr.getSize(); i++) {
        Product p = arr.getData()[i];
        if (p.workshop == workshop) {
            cout << "\n" << p.name << " - " << p.quantity << " шт.";
            found = true;
        }
    }

    if (!found) cout << "\nНе найдено";
    cout << endl;
}

// 5. Удаление записи
void removeProduct(ProductArray& arr) {
    if (arr.getSize() == 0) {
        cout << "Массив пуст\n";
        return;
    }

    printAll(arr);
    cout << "Номер для удаления: ";
    int index;
    cin >> index;

    if (index > 0 && index <= arr.getSize()) {
        arr.remove(index - 1);
        cout << "Удалено!\n";
    } else {
        cout << "Неверный номер\n";
    }
}

// 5. Изменение записи
void editProduct(ProductArray& arr) {
    if (arr.getSize() == 0) {
        cout << "Массив пуст\n";
        return;
    }

    printAll(arr);
    cout << "Номер для изменения: ";
    int index;
    cin >> index;

    if (index > 0 && index <= arr.getSize()) {
        Product p;
        inputProduct(p);
        arr.getData()[index - 1] = p;
        cout << "Изменено!\n";
    } else {
        cout << "Неверный номер\n";
    }
}

// 6. Шейкер-сортировка по количеству (по убыванию)
void shakerSort(ProductArray& arr) {
    int n = arr.getSize();
    if (n < 2) return;

    int left = 0;
    int right = n - 1;

    while (left < right) {
        // Слева направо
        for (int i = left; i < right; i++) {
            if (arr.getData()[i].quantity < arr.getData()[i + 1].quantity) {
                Product temp = arr.getData()[i];
                arr.getData()[i] = arr.getData()[i + 1];
                arr.getData()[i + 1] = temp;
            }
        }
        right--;

        // Справа налево
        for (int i = right; i > left; i--) {
            if (arr.getData()[i].quantity > arr.getData()[i - 1].quantity) {
                Product temp = arr.getData()[i];
                arr.getData()[i] = arr.getData()[i - 1];
                arr.getData()[i - 1] = temp;
            }
        }
        left++;
    }

    cout << "Отсортировано по количеству (по убыванию)\n";
}

// Сохранение в бинарный файл
void saveToFile(const ProductArray& arr) {
    ofstream file("products.dat", ios::binary);

    if (!file) {
        cout << "Ошибка открытия файла\n";
        return;
    }

    // Сохраняем размер
    int size = arr.getSize();
    file.write((char*)&size, sizeof(int));

    // Сохраняем данные
    for (int i = 0; i < size; i++) {
        file.write((char*)&arr.getData()[i], sizeof(Product));
    }

    file.close();
    cout << "Сохранено в файл: products.dat\n";
}

// Загрузка из бинарного файла
void loadFromFile(ProductArray& arr) {
    ifstream file("products.dat", ios::binary);

    if (!file) {
        cout << "Файл не найден\n";
        return;
    }

    // Читаем размер
    int size;
    file.read((char*)&size, sizeof(int));

    // Очищаем и загружаем
    arr.clear();

    for (int i = 0; i < size; i++) {
        Product p;
        file.read((char*)&p, sizeof(Product));
        arr.add(p);
    }

    file.close();
    cout << "Загружено " << size << " записей\n";
}

// Корректировка в файле без перезаписи всего
void editInFile() {
    fstream file("products.dat", ios::binary | ios::in | ios::out);

    if (!file) {
        cout << "Файл не найден\n";
        return;
    }

    // Читаем количество записей
    int size;
    file.read((char*)&size, sizeof(int));

    cout << "Всего записей: " << size << endl;
    cout << "Какую изменить (1-" << size << "): ";
    int index;
    cin >> index;

    if (index < 1 || index > size) {
        cout << "Неверный номер\n";
        file.close();
        return;
    }

    // Перемещаемся к нужной записи
    file.seekg(sizeof(int) + (index - 1) * sizeof(Product));

    // Читаем старые данные
    Product oldProduct;
    file.read((char*)&oldProduct, sizeof(Product));

    cout << "\nСтарые данные:";
    cout << "\nНазвание: " << oldProduct.name;
    cout << "\nКоличество: " << oldProduct.quantity;
    cout << "\nЦех: " << oldProduct.workshop << endl;

    // Вводим новые
    cout << "\nВведите новые данные:\n";
    Product newProduct;
    inputProduct(newProduct);

    // Записываем обратно
    file.seekp(sizeof(int) + (index - 1) * sizeof(Product));
    file.write((char*)&newProduct, sizeof(Product));

    file.close();
    cout << "Запись изменена в файле\n";
}