#include "Task_1F.h"
#include <iostream>
using namespace std;

int main() {
    // Для русского текста в Windows
#ifdef _WIN32
    system("chcp 65001 > nul");
#endif

    ProductArray products;
    int choice;

    do {
        cout << "\n=== МЕНЮ ===";
        cout << "\n1. Создать новый массив";
        cout << "\n2. Показать все записи";
        cout << "\n3. Добавить запись";
        cout << "\n4. Найти по цеху";
        cout << "\n5. Удалить запись";
        cout << "\n6. Изменить запись";
        cout << "\n7. Отсортировать (шейкер)";
        cout << "\n8. Сохранить в файл";
        cout << "\n9. Загрузить из файла";
        cout << "\n10. Изменить запись в файле";
        cout << "\n0. Выход";
        cout << "\nВыберите: ";

        cin >> choice;

        switch(choice) {
        case 1:
            products.clear();
            inputProducts(products);
            break;
        case 2:
            printAll(products);
            break;
        case 3:
            addMore(products);
            break;
        case 4:
            findWorkshop(products);
            break;
        case 5:
            removeProduct(products);
            break;
        case 6:
            editProduct(products);
            break;
        case 7:
            shakerSort(products);
            break;
        case 8:
            saveToFile(products);
            break;
        case 9:
            loadFromFile(products);
            break;
        case 10:
            editInFile();
            break;
        case 0:
            cout << "Выход\n";
            break;
        default:
            cout << "Неверный выбор\n";
        }
    } while(choice != 0);

    return 0;
}