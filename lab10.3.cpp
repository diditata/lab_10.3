#define NOMINMAX
#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include <limits>
#include <Windows.h>

using namespace std;

struct Product {
    string name;
    double pricePerUnit;
    int quantity;
    string unit;
};

Product inputProduct() {
    Product p;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Введіть назву товару: ";
    getline(cin, p.name);

    while (true) {
        cout << "Введіть вартість одиниці товару (грн): ";
        if (cin >> p.pricePerUnit && p.pricePerUnit >= 0) break;
        cout << "Неправильне введення! Спробуйте ще раз.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    while (true) {
        cout << "Введіть кількість товару: ";
        if (cin >> p.quantity && p.quantity >= 0) break;
        cout << "Неправильне введення! Спробуйте ще раз.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Введіть одиницю вимірювання: ";
    getline(cin, p.unit);

    return p;
}

void printProduct(const Product& p) {
    cout << setw(20) << left << p.name
        << setw(10) << p.pricePerUnit
        << setw(10) << p.quantity
        << setw(15) << p.unit
        << setw(15) << p.pricePerUnit * p.quantity
        << "\n";
}

Product* addProduct(Product* products, int& size) {
    Product p = inputProduct();
    Product* newArr = new Product[size + 1];
    for (int i = 0; i < size; i++) {
        newArr[i] = products[i];
    }
    newArr[size] = p;
    size++;
    delete[] products;
    return newArr;
}

Product* removeProduct(Product* products, int& size, int index) {
    if (index < 0 || index >= size) return products;
    Product* newArr = new Product[size - 1];
    for (int i = 0, j = 0; i < size; i++) {
        if (i != index) {
            newArr[j++] = products[i];
        }
    }
    size--;
    delete[] products;
    return newArr;
}

void editProduct(Product& p) {
    cout << "Редагування товару: " << p.name << "\n";
    p = inputProduct();
}

void sortByName(Product* products, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (products[i].name > products[j].name) {
                swap(products[i], products[j]);
            }
        }
    }
}

void sortByTotalCost(Product* products, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (products[i].pricePerUnit * products[i].quantity >
                products[j].pricePerUnit * products[j].quantity) {
                swap(products[i], products[j]);
            }
        }
    }
}

int findProductByName(Product* products, int size, const string& name) {
    for (int i = 0; i < size; i++) {
        if (products[i].name == name) return i;
    }
    return -1;
}

void printAllProducts(Product* products, int size) {
    cout << setw(20) << left << "Назва"
        << setw(10) << "Ціна"
        << setw(10) << "Кількість"
        << setw(15) << "Одиниця"
        << setw(15) << "Загальна вартість" << "\n";

    for (int i = 0; i < size; i++) {
        printProduct(products[i]);
    }
}

void printProductsByPriceRange(Product* products, int size, double minPrice, double maxPrice) {
    for (int i = 0; i < size; i++) {
        double totalCost = products[i].pricePerUnit * products[i].quantity;
        if (totalCost >= minPrice && totalCost <= maxPrice) {
            printProduct(products[i]);
        }
    }
}

void SaveToFile(Product* p, int N, const char* filename) {
    ofstream fout(filename);
    if (!fout) {
        cout << "Помилка відкриття файлу!\n";
        return;
    }

    fout << N << "\n";
    for (int i = 0; i < N; i++) {
        fout << p[i].name << "\n";
        fout << p[i].pricePerUnit << "\n";
        fout << p[i].quantity << "\n";
        fout << p[i].unit << "\n";
    }

    fout.close();
    cout << "Дані успішно збережено у файл.\n";
}

void LoadFromFile(Product*& p, int& N, const char* filename) {
    ifstream fin(filename);
    if (!fin) {
        cout << "Помилка відкриття файлу!\n";
        return;
    }

    fin >> N;
    fin.ignore();

    delete[] p;
    p = new Product[N];

    for (int i = 0; i < N; i++) {
        getline(fin, p[i].name);
        fin >> p[i].pricePerUnit;
        fin >> p[i].quantity;
        fin.ignore();
        getline(fin, p[i].unit);
    }

    fin.close();
    cout << "Дані успішно зчитано з файлу.\n";
}

void menu() {
    int size = 0;
    Product* products = nullptr;

    while (true) {
        cout << "\nМеню:\n";
        cout << "1. Додати товар\n";
        cout << "2. Видалити товар\n";
        cout << "3. Редагувати товар\n";
        cout << "4. Сортувати за назвою\n";
        cout << "5. Сортувати за загальною вартістю\n";
        cout << "6. Показати товар за назвою\n";
        cout << "7. Показати товари за діапазоном вартості\n";
        cout << "8. Зберегти в файл\n";
        cout << "9. Завантажити з файлу\n";
        cout << "0. Вийти\n";
        cout << "Ваш вибір: ";

        int choice;
        cin >> choice;

        if (choice == 0) break;

        switch (choice) {
        case 1:
            products = addProduct(products, size);
            break;
        case 2: {
            if (size == 0) { cout << "Список порожній!\n"; break; }
            cout << "Введіть індекс товару для видалення (0-" << size - 1 << "): ";
            int idx; cin >> idx;
            products = removeProduct(products, size, idx);
            break;
        }
        case 3: {
            if (size == 0) { cout << "Список порожній!\n"; break; }
            cout << "Введіть індекс товару для редагування (0-" << size - 1 << "): ";
            int idx; cin >> idx;
            if (idx >= 0 && idx < size) editProduct(products[idx]);
            else cout << "Неправильний індекс!\n";
            break;
        }
        case 4:
            sortByName(products, size);
            cout << "Товари відсортовані за назвою:\n";
            printAllProducts(products, size);
            break;
        case 5:
            sortByTotalCost(products, size);
            cout << "Сортування за загальною вартістю виконано.\n";
            break;
        case 6: {
            cin.ignore();
            cout << "Введіть назву товару: ";
            string name;
            getline(cin, name);
            int idx = findProductByName(products, size, name);
            if (idx != -1) printProduct(products[idx]);
            else cout << "Товар не знайдено.\n";
            break;
        }
        case 7: {
            double minPrice, maxPrice;
            cout << "Введіть мінімальну вартість: "; cin >> minPrice;
            cout << "Введіть максимальну вартість: "; cin >> maxPrice;
            printProductsByPriceRange(products, size, minPrice, maxPrice);
            break;
        }
        case 8: {
            string filename;
            cout << "Введіть ім'я файлу для збереження: ";
            cin >> filename;
            SaveToFile(products, size, filename.c_str());
            break;
        }
        case 9: {
            string filename;
            cout << "Введіть ім'я файлу для зчитування: ";
            cin >> filename;
            LoadFromFile(products, size, filename.c_str());
            cout << "Дані з файлу:\n";
            printAllProducts(products, size);
            break;
        }
        default:
            cout << "Невірний вибір!\n";
        }
    }

    // очищаємо пам’ять перед виходом
    delete[] products;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    menu();
    return 0;
}
