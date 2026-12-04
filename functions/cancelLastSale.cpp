//Андрій(додати предмет+змінити ціну)
#include <iostream>
#include <cctype>//для того щоб шукало товар при написані капсом,з великої,тд(в функції changeItemPrice)
#include <cstring>
#include <iomanip>
#include <limits>
using namespace std;



void printWelcome() {
    const int width = 40;
    const char oldFill = cout.fill();

    cout << setfill('=') << setw(width) << "" << '\n';
    cout << "  ZOSHYT  /  Mini Shop Manager 2.0\n\n";
    cout << "  Вітаємо в магазині канцтоварів!\n";
    cout << setfill('=') << setw(width) << "" << '\n';

    cout.fill(oldFill);
}

void printMenu(){
    cout << "\n  ГОЛОВНЕ МЕНЮ\n";

    cout << "\n  Каталог товарів\n";
    cout << setw(2) << 1 << ". Додати товар\n";
    cout << setw(2) << 2 << ". Показати всі товари\n";
    cout << setw(2) << 3 << ". Знайти товар за назвою\n";

    cout << "\n  Продажі та склад\n";
    cout << setw(2) << 4 << ". Продати товар\n";
    cout << setw(2) << 5 << ". Поповнити запас товару\n";
    cout << setw(2) << 6 << ". Змінити ціну товару\n";
    cout << setw(2) << 7 << ". Видалити товар\n";

    cout << "\n  Звіт, знижки та історія\n";
    cout << setw(2) << 8  << ". Показати звіт про склад\n";
    cout << setw(2) << 9  << ". Застосувати знижку до категорії\n";
    cout << setw(2) << 10 << ". Скасувати останній продаж\n";

    cout << '\n' << setw(2) << 0 << ". Вихід\n";
    cout << "\n  Оберіть пункт (0–10): ";
}


enum CATEGORY {PAPER, WRITING, OTHER};

struct item{
    string name;
    double value;
    CATEGORY category;
    int quantity;
};  

struct Inventory {
    item* data = nullptr;  // адреса масиву товарів
    int size = 0;          // скільки товарів уже записано
    int capacity = 0;      // на скільки товарів виділено місце
};

//це вручну написаний vector<>, але з акцентом на те шо нам треба
void push(Inventory& shop, item product) { 
    if (shop.size == shop.capacity) {
        int newCapacity = (shop.capacity == 0) ? 1 : shop.capacity * 2;
        item* bigger = new item[newCapacity];

        for (int i = 0; i < shop.size; i++) {
            bigger[i] = shop.data[i];
        }

        delete[] shop.data;
        shop.data = bigger;
        shop.capacity = newCapacity;
    }

    shop.data[shop.size] = product;
    shop.size++;
}

//це історія в вигляді стеку на функції
struct saleNode { 
    item product;
    saleNode* next;
};

void pushSale(saleNode*& top, item product){
    saleNode* node = new saleNode{product, top};
    top = node;
}

double calculateTotalValue(const item* data, int size){
    if (size == 0) {
        return 0.0;
    }

    return data[size - 1].value * data[size - 1].quantity + calculateTotalValue(data, size - 1);
}

void addQuantity(item*& product, int amount){
    product->quantity += amount;
}

void addItem(Inventory& shop) {
    item product;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Введіть назву товару: ";
    getline(cin, product.name);

    if (product.name.empty() || product.name.length() > 50) {
        cout << "Некоректна назва товару!" << endl;
        return;
    }

    for (int i = 0; i < shop.size; i++) {
        if (shop.data[i].name == product.name) {
            cout << "Такий товар вже існує!" << endl;
            return;
        }
    }

    cout << "Введіть ціну товару (0-100000, без валюти): ";

    if (!(cin >> product.value) || product.value < 0 || product.value > 100000) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Некоректна ціна!" << endl;
        return;
    }

    string extra;
    getline(cin, extra);

    for (int i = 0; i < extra.length(); i++) {
        if (extra[i] != ' ') {
            cout << "Вводьте лише числове значення ціни!" << endl;
            return;
        }
    }

    cout << "Введіть кількість товару (0-10000): ";

    if (!(cin >> product.quantity) || product.quantity < 0 || product.quantity > 10000) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Некоректна кількість!" << endl;
        return;
    }

    getline(cin, extra);

    for (int i = 0; i < extra.length(); i++) {
        if (extra[i] != ' ') {
            cout << "Кількість має бути цілим числом!" << endl;
            return;
        }
    }

    cout << "Оберіть категорію:" << endl;
    cout << "0 - PAPER" << endl;
    cout << "1 - WRITING" << endl;
    cout << "2 - OTHER" << endl;

    int category;

    if (!(cin >> category) || category < 0 || category > 2) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Некоректна категорія!" << endl;
        return;
    }

    getline(cin, extra);

    for (int i = 0; i < extra.length(); i++) {
        if (extra[i] != ' ') {
            cout << "Некоректна категорія!" << endl;
            return;
        }
    }

    product.category = static_cast<CATEGORY>(category);
    push(shop, product);
    cout << "Товар успішно додано!" << endl;
}

string toLower(string name) {
    for (int i = 0; i < name.length(); i++) {
        name[i] = tolower(static_cast<unsigned char>(name[i]));
    }
    return name;
}

void changeItemPrice(Inventory& shop) {
    string name;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Введіть назву товару: ";
    getline(cin, name);

    for (int i = 0; i < shop.size; i++) {
        if (toLower(shop.data[i].name) == toLower(name)) {

            cout << "Поточна ціна: " << shop.data[i].value << " грн" << endl;

            double newValue;

            cout << "Введіть нову ціну (0-100000, без валюти): ";

            if (!(cin >> newValue) || newValue < 0 || newValue > 100000) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Некоректна ціна!" << endl;
                return;
            }

            string extra;
            getline(cin, extra);

            for (int j = 0; j < extra.length(); j++) {
                if (extra[j] != ' ') {
                    cout << "Вводьте лише числове значення ціни!" << endl;
                    return;
                }
            }

            shop.data[i].value = newValue;

            cout << "Ціну успішно змінено!" << endl;
            return;
        }
    }

    cout << "Товар не знайдено!" << endl;
}


void cancelLastSale(Inventory& shop, saleNode*& top) {
    if (top == nullptr) {
        cout << "Історія продажів порожня, скасовувати нічого." << endl;
        return;
    }

    saleNode* last = top;          // останній продаж
    item sold = last->product;     // назва, ціна на момент продажу, категорія, проданa кількість

    bool found = false;
    for (int i = 0; i < shop.size; i++) {
        if (shop.data[i].name == sold.name) {
            item* p = &shop.data[i];
            addQuantity(p, sold.quantity);   // повертаємо кількість, ціну не чіпаємо
            found = true;
            break;
        }
    }

    if (!found) {
        // товар видалили вже після продажу, тому відновлюємо його
        push(shop, sold);
        cout << "Товар було видалено зі складу, тому його відновлено." << endl;
    }

    top = last->next;   // знімаємо вершину зі стеку
    delete last;        // звільняємо пам'ять 

    cout << "Продаж скасовано: " << sold.name << ", повернуто " << sold.quantity << " шт." << endl;
}

int main(){
    Inventory shop;
    saleNode* history = nullptr;   // стек історії продажів
    int choice;
    printWelcome();

    do{
    printMenu();
    if (!(cin >> choice));
    switch (choice){
        case 1:
            addItem(shop);
            break;
        case 2:
            //itemsTable();
            //-----
            break;
        case 3:
            //findItemViaNameNR();
            //-----
            break;
        case 4:
            //sellItem();
            //-----
            break;
        case 5:
            //addQuantity();
            //-----
            break;
        case 6:
            changeItemPrice(shop);
            //-----
            break;
        case 7:
            //deleteItem();
            //-----
            break;
        case 8:
            //quantityReport();
            //-----
            break;
        case 9:
            //categoryDiscount();
            //-----
            break;
        case 10:
            cancelLastSale(shop, history);
            break;
        case 0:
            return 0;
        }
    }while(choice > 0 && choice < 10);
}