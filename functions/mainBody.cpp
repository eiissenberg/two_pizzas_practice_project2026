#include <cmath>
#include <cctype>
#include <iostream>
#include <cstring>
#include <iomanip>
#include <limits>
#include <string>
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

void sellItem(Inventory& shop,saleNode*& history){
    int amount;
    string name;
    cout<<"Введіть назву товару: ";
    cin>>ws;
    getline(cin,name);
    int ind=-1;
    for(int i=0; i < shop.size; i++){
        if(shop.data[i].name == name){
            ind=i;
            break;
        }
    }
    if(ind==-1){
        cout<<"Товар не знайдено"<<endl;
        return;
    }
    item& product = shop.data[ind];
    cout<<"Введіть кількість товарів: ";
    bool ok = static_cast<bool>(cin >> amount);
    if (ok) {
        string rest;
        getline(cin, rest);
        ok = amount > 0 && rest.find_first_not_of(" \t\r") == string::npos;
    } else {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    if (!ok){
        cout << "\nПомилка вводу (кількість товарів - ціле число більше за 0)" << endl;
        return;
    }
    
    if (amount>product.quantity){
        cout<<"Недостатньо товарів, на складі "<<product.quantity<<endl;
        return;
     }
    product.quantity-=amount;
    double revenue=product.value*amount;
    item sold=product;
    sold.quantity=amount;
    pushSale(history,sold);
    cout<<fixed<<setprecision(2);
    cout<<"Виручка - "<<revenue
    <<"\nНа складі - "<<product.quantity<<
    "\nВартість всіх товарів - "<<calculateTotalValue(shop.data,shop.size)<<endl;
}
void quantityReport(const Inventory& shop){
    if(shop.size == 0){
        cout<<"Товарів немає"<<endl;
        return;
    }
    const int lowCheck = 5;
    int lowCount=0;
    cout<<fixed<<setprecision(2);
    cout<<"ЗВІТ"<<endl;
    cout<<"Вартість всіх товарів - "<<calculateTotalValue(shop.data,shop.size)<<endl;
    cout<<"Закінчується:"<<endl;
    for(int i=0;i<shop.size;i++){
        const item& p=shop.data[i];
        if(p.quantity<lowCheck){
            cout<< "\t- "<<p.name<< ": залишилось "<<p.quantity<<endl;
            lowCount++;
        }
    }
    if(lowCount==0) cout<<" Нічого не закінчується"<<endl;
}

const char* categoryName(CATEGORY category) {
    switch (category) {
        case PAPER: return "Папір";
        case WRITING: return "Письмо";
        case OTHER: return "Інше";
    }
    return "Невідома";
}

int textWidth(const string& text) {
    int width = 0;
    for (size_t i = 0; i < text.size(); ++i) {
        unsigned char byte = static_cast<unsigned char>(text[i]);
        if (byte < 128 || byte >= 192) {
            ++width;
        }
    }
    return width;
}

void printTextCell(const string& text, int width) {
    cout << text;
    for (int i = textWidth(text); i < width; ++i) {
        cout << ' ';
    }
}

void itemsTable(const Inventory& shop) {
    if (shop.size == 0) {
        cout << "У каталозі немає товарів.\n";
        return;
    }
    int nameWidth = 20;
    for (int i = 0; i < shop.size; ++i) {
        int width = textWidth(shop.data[i].name);
        if (width > nameWidth) {
            nameWidth = width;
        }
    }
    printTextCell("№", 4);
    cout << " | ";
    printTextCell("Назва", nameWidth);
    cout << " | ";
    printTextCell("Категорія", 10);
    cout << " | ";
    printTextCell("Ціна, грн", 12);
    cout << " | Кількість\n";
    cout << string(4 + nameWidth + 10 + 12 + 10 + 12, '-') << '\n';
    cout << right << fixed << setprecision(2);
    for (int i = 0; i < shop.size; ++i) {
        const item& product = shop.data[i];
        cout << setw(4) << i + 1 << " | ";
        printTextCell(product.name, nameWidth);
        cout << " | ";
        printTextCell(categoryName(product.category), 10);
        cout << " | " << setw(12) << product.value
             << " | " << setw(10) << product.quantity << '\n';
    }
    cout << defaultfloat << setprecision(6);
}


void deleteItem(Inventory& shop) {
    if (shop.size == 0) {
        cout << "У каталозі немає товарів для видалення.\n";
        return;
    }
    for (int i = 0; i < shop.size; ++i) {
        cout << i + 1 << ". " << shop.data[i].name << '\n';
    }
    cout << "Введіть номер товару (0 — скасувати): ";
    int number;
    if (!(cin >> number)) {
        if (!cin.eof()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Потрібно ввести ціле число.\n";
        }
        return;
    }
    if (number == 0) {
        return;
    }
    if (number < 1 || number > shop.size) {
        cout << "Товару з таким номером немає.\n";
        return;
    }
    const int index = number - 1;
    cout << "Видалено товар «" << shop.data[index].name << "».\n";
    for (int i = index; i < shop.size - 1; ++i) {
        shop.data[i] = shop.data[i + 1];
    }
    --shop.size;
}


string toLowerCase(string text) {
    for (char& c : text) {
        if (c >= 'A' && c <= 'Z') {
            c = c + ('a' - 'A');
        }
    }
    return text;
}

void findItemViaNameNR(const Inventory& shop) {
    if (shop.size == 0) {
        cout << "Товарів немає" << endl;
        return;
    }

    string part;
    cout << "Введіть назву або її частину: ";
    cin >> ws;
    getline(cin, part);

    for (char c : part) {
        if ((unsigned char)c > 127) {
            cout << "Назви товарів латиницею, перевірте розкладку" << endl;
            return;
        }
    }

    part = toLowerCase(part);
    int found = 0;
    cout << fixed << setprecision(2);

    for (int i = 0; i < shop.size; i++) {
        string name = toLowerCase(shop.data[i].name);
        if (name.find(part) != string::npos) {
            found++;
            cout << found << ". " << shop.data[i].name
                 << " | ціна: " << shop.data[i].value
                 << " | на складі: " << shop.data[i].quantity << endl;
        }
    }

    if (found == 0) {
        cout << "Товар не знайдено" << endl;
    }
}

void categoryDiscount(Inventory& shop) {
    if (shop.size == 0) {
        cout << "Товарів немає" << endl;
        return;
    }

    int categoryNumber;
    cout << "Категорія (1 - PAPER, 2 - WRITING, 3 - OTHER): ";
    if (!(cin >> categoryNumber) || categoryNumber < 1 || categoryNumber > 3) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Помилка: введіть число від 1 до 3" << endl;
        return;
    }
    CATEGORY category = (CATEGORY)(categoryNumber - 1);

    double percent;
    cout << "Знижка у відсотках (0-90): ";
    if (!(cin >> percent) || percent < 0 || percent > 90) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Помилка: знижка має бути від 0 до 90" << endl;
        return;
    }

    int changed = 0;
    cout << fixed << setprecision(2);

    for (int i = 0; i < shop.size; i++) {
        if (shop.data[i].category == category) {
            double newPrice = shop.data[i].value * (100 - percent) / 100;
            newPrice = round(newPrice * 100) / 100;   // округлюємо до копійок
            cout << shop.data[i].name << ": " << shop.data[i].value
                 << " -> " << newPrice << endl;
            shop.data[i].value = newPrice;
            changed++;
        }
    }

    if (changed == 0) {
        cout << "У цій категорії немає товарів" << endl;
    } else {
        cout << "Знижку застосовано до " << changed << " товарів" << endl;
    }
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

void restockItem(Inventory& shop) {
    itemsTable(shop);
    if (shop.size == 0) return;

    int number;
    cout << "Введіть номер товару з таблиці: ";
    if (!(cin >> number) || number < 1 || number > shop.size) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Некоректний номер товару.\n";
        return;
    }

    item* product = &shop.data[number - 1];

    int amount;
    cout << "На скільки одиниць поповнити запас? ";
    if (!(cin >> amount) || amount <= 0 ||
        amount > numeric_limits<int>::max() - product->quantity) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Некоректна кількість для поповнення.\n";
        return;
    }

    addQuantity(product, amount);
    cout << product->name << " — тепер на складі "
         << product->quantity << " шт.\n";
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

int main() {
    Inventory shop;
    saleNode* history = nullptr;
    printWelcome();
    while (true) {
        printMenu();
        int choice;
        if (!(cin >> choice)) {
            if (cin.eof() || cin.bad()) break;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        if (choice == 0) break;
        switch (choice) {
            case 1: addItem(shop); break;
            case 2: itemsTable(shop); break;
            case 3: findItemViaNameNR(shop); break;
            case 4: sellItem(shop, history); break;
            case 5:
                restockItem(shop);
                break;
            case 6: changeItemPrice(shop); break;
            case 7: deleteItem(shop); break;
            case 8: quantityReport(shop); break;
            case 9: categoryDiscount(shop); break;
            case 10:
                cancelLastSale(shop, history);
                break;
            default: cout << "Оберіть пункт від 0 до 10.\n";
        }
    }
    while (history != nullptr) {
        saleNode* next = history->next;
        delete history;
        history = next;
    }
    delete[] shop.data;
    return 0;
}
