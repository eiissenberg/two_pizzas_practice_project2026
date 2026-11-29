#include <iostream>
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

int main(){
    int choice;
    printWelcome();

    do{
    printMenu();
    if (!(cin >> choice)){
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        continue;
    }
    switch (choice){
        case 1:
            //addItem();
            //-----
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
            //changeItemPrice();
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
            //cancelLastSale();
            //-----
            break;
        case 0:
            return 0;
        }
    }while(choice < 0 || choice > 10);

}