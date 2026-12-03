#include <iostream>
#include <cstdlib>
#include <ctime>
#include <windows.h>

using namespace std;

const int MAX_SIZE = 10;

struct StaticList {
    int data[MAX_SIZE];
    int size;
};

void init(StaticList& list);
void clr(StaticList& list);
void fill(StaticList& list, int count);
void printList(const StaticList& list);
void findMin(const StaticList& list);
void sortList(StaticList& list);
int readInt(const char* prompt);

void insertByPos(StaticList& list);
void insertByVal(StaticList& list);
void searchByPos(const StaticList& list);
void searchByVal(const StaticList& list);
void delByPos(StaticList& list);
void delByVal(StaticList& list);

void insertAfterPos(StaticList& list);
void insertAfterVal(StaticList& list);
void delBeforePos(StaticList& list);
void delAfterPos(StaticList& list);
void delBeforeVal(StaticList& list);
void delAfterVal(StaticList& list);

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    srand(static_cast<unsigned int>(time(0)));

    StaticList list;
    init(list);
    fill(list, 5);

    int choice;
    do {
        cout << "\n========== ОПЕРАЦИИ СО СПИСКОМ ==========\n";
        cout << "1. Вставить перед указанной позицией\n";
        cout << "2. Вставить после указанной позиции\n";
        cout << "3. Вставить перед заданным значением\n";
        cout << "4. Вставить после заданного значения\n";
        cout << "5. Найти элемент по позиции\n";
        cout << "6. Найти элемент по значению\n";
        cout << "7. Удалить элемент по позиции\n";
        cout << "8. Удалить перед указанной позицией\n";
        cout << "9. Удалить после указанной позиции\n";
        cout << "10. Удалить элемент по значению\n";
        cout << "11. Удалить перед заданным значением\n";
        cout << "12. Удалить после заданного значения\n";
        cout << "13. Вывести список\n";
        cout << "14. Найти позицию минимального элемента\n";
        cout << "15. Упорядочить список\n";
        cout << "16. Очистить список\n";
        cout << "0. Выход\n";

        choice = readInt("Выберите действие: ");

        switch (choice) {
            case 1:
                insertByPos(list);
                break;
            case 2:
                insertAfterPos(list);
                break;
            case 3:
                insertByVal(list);
                break;
            case 4:
                insertAfterVal(list);
                break;
            case 5:
                searchByPos(list);
                break;
            case 6:
                searchByVal(list);
                break;
            case 7:
                delByPos(list);
                break;
            case 8:
                delBeforePos(list);
                break;
            case 9:
                delAfterPos(list);
                break;
            case 10:
                delByVal(list);
                break;
            case 11:
                delBeforeVal(list);
                break;
            case 12:
                delAfterVal(list);
                break;
            case 13:
                printList(list);
                break;
            case 14:
                findMin(list);
                break;
            case 15:
                sortList(list);
                break;
            case 16:
                clr(list);
                break;
            case 0:
                cout << "Программа завершена.\n";
                break;
            default:
                cout << "Ошибка: выберите пункт от 0 до 16.\n";
        }
    } while (choice != 0);

    return 0;
}

void init(StaticList& list) {
    list.size = 0;
    cout << "Список создан. Сейчас он пуст.\n";
}

void clr(StaticList& list) {
    list.size = 0;
    cout << "Список очищен.\n";
}

void fill(StaticList& list, int count) {
    int added = 0;

    while (added < count && list.size < MAX_SIZE) {
        list.data[list.size] = rand() % 100;
        list.size++;
        added++;
    }

    cout << "В список добавлено случайных элементов: "
         << added << ".\n";
}

void printList(const StaticList& list) {
    if (list.size == 0) {
        cout << "Список пуст.\n";
        return;
    }

    cout << "Список: ";
    for (int i = 0; i < list.size; i++) {
        cout << "[" << i << "]=" << list.data[i] << "  ";
    }
    cout << "\n";
}


void findMin(const StaticList& list) {
    if (list.size == 0) {
        cout << "Невозможно найти минимум: список пуст.\n";
        return;
    }

    int minimumPosition = 0;

    for (int i = 1; i < list.size; i++) {
        if (list.data[i] < list.data[minimumPosition]) {
            minimumPosition = i;
        }
    }

    cout << "Минимальный элемент: " << list.data[minimumPosition]
         << ". Его позиция: " << minimumPosition << ".\n";
}

void sortList(StaticList& list) {
    if (list.size < 2) {
        cout << "Сортировка не требуется: в списке меньше двух элементов.\n";
        return;
    }

    for (int i = 0; i < list.size - 1; i++) {
        for (int j = 0; j < list.size - i - 1; j++) {
            if (list.data[j] > list.data[j + 1]) {
                int temporary = list.data[j];
                list.data[j] = list.data[j + 1];
                list.data[j + 1] = temporary;
            }
        }
    }

    cout << "Список отсортирован по возрастанию.\n";
}

int readInt(const char* prompt) {
    int value;

    while (true) {
        cout << prompt;
        if (cin >> value) {
            return value;
        }

        cout << "Ошибка: необходимо ввести целое число.\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

void insertByPos(StaticList& list) {
    int position = readInt("Введите позицию для вставки: ");
    int value = readInt("Введите значение: ");

    if (list.size >= MAX_SIZE) {
        cout << "Ошибка: список заполнен.\n";
        return;
    }
    if (position < 0 || position > list.size) {
        cout << "Ошибка: позиция должна быть от 0 до "
             << list.size << ".\n";
        return;
    }
    for (int i = list.size; i > position; i--) {
        list.data[i] = list.data[i - 1];
    }
    list.data[position] = value;
    list.size++;
    cout << "Элемент " << value << " вставлен на позицию "
         << position << ".\n";
}

void insertByVal(StaticList& list) {
    int targetValue = readInt("Перед каким значением вставить элемент? ");
    int newValue = readInt("Введите новое значение: ");
    int position = -1;
    for (int i = 0; i < list.size; i++) {
        if (list.data[i] == targetValue) {
            position = i;
            break;
        }
    }

    if (position == -1) {
        cout << "Значение " << targetValue << " не найдено.\n";
        return;
    }

    if (list.size >= MAX_SIZE) {
        cout << "Ошибка: список заполнен.\n";
        return;
    }
    for (int i = list.size; i > position; i--) {
        list.data[i] = list.data[i - 1];
    }
    list.data[position] = newValue;
    list.size++;
    cout << "Элемент " << newValue << " вставлен перед значением "
         << targetValue << ".\n";
}

void insertAfterPos(StaticList& list) {
    int position = readInt("После какой позиции вставить элемент? ");
    int value = readInt("Введите значение: ");

    if (position < 0 || position >= list.size) {
        cout << "Ошибка: такой позиции нет в списке.\n";
        return;
    }

    if (list.size >= MAX_SIZE) {
        cout << "Ошибка: список заполнен.\n";
        return;
    }
    for (int i = list.size; i > position + 1; i--) {
        list.data[i] = list.data[i - 1];
    }
    list.data[position + 1] = value;
    list.size++;
    cout << "Элемент " << value << " вставлен после позиции "
         << position << ".\n";
}

void insertAfterVal(StaticList& list) {
    int targetValue = readInt("После какого значения вставить элемент? ");
    int newValue = readInt("Введите новое значение: ");
    int position = -1;
    for (int i = 0; i < list.size; i++) {
        if (list.data[i] == targetValue) {
            position = i;
            break;
        }
    }

    if (position == -1) {
        cout << "Значение " << targetValue << " не найдено.\n";
        return;
    }

    if (list.size >= MAX_SIZE) {
        cout << "Ошибка: список заполнен.\n";
        return;
    }
    for (int i = list.size; i > position + 1; i--) {
        list.data[i] = list.data[i - 1];
    }
    list.data[position + 1] = newValue;
    list.size++;
    cout << "Элемент " << newValue << " вставлен после значения "
         << targetValue << ".\n";
}

void searchByPos(const StaticList& list) {
    int position = readInt("Введите позицию для поиска: ");

    if (position < 0 || position >= list.size) {
        cout << "Ошибка: такой позиции нет в списке.\n";
        return;
    }

    cout << "На позиции " << position << " находится значение "
         << list.data[position] << ".\n";
}

void searchByVal(const StaticList& list) {
    int value = readInt("Введите значение для поиска: ");
    int position = -1;
    for (int i = 0; i < list.size; i++) {
        if (list.data[i] == value) {
            position = i;
            break;
        }
    }

    if (position == -1) {
        cout << "Значение " << value << " не найдено.\n";
    } else {
        cout << "Значение " << value << " найдено на позиции "
             << position << ".\n";
    }
}

void delByPos(StaticList& list) {
    int position = readInt("Введите позицию для удаления: ");

    if (list.size == 0) {
        cout << "Ошибка: список пуст.\n";
        return;
    }
    if (position < 0 || position >= list.size) {
        cout << "Ошибка: позиции от 0 до " << list.size - 1
             << " доступны для удаления.\n";
        return;
    }
    for (int i = position; i < list.size - 1; i++) {
        list.data[i] = list.data[i + 1];
    }
    list.size--;
    cout << "Элемент с позиции " << position << " удалён.\n";
}

void delByVal(StaticList& list) {
    int value = readInt("Введите значение для удаления: ");
    int position = -1;
    for (int i = 0; i < list.size; i++) {
        if (list.data[i] == value) {
            position = i;
            break;
        }
    }

    if (position == -1) {
        cout << "Значение " << value << " не найдено.\n";
        return;
    }

    for (int i = position; i < list.size - 1; i++) {
        list.data[i] = list.data[i + 1];
    }
    list.size--;
    cout << "Первое найденное значение " << value << " удалено.\n";
}

void delBeforePos(StaticList& list) {
    int position = readInt("Перед какой позицией удалить элемент? ");

    if (position <= 0 || position >= list.size) {
        cout << "Ошибка: перед этой позицией удалить элемент нельзя.\n";
        return;
    }

    for (int i = position - 1; i < list.size - 1; i++) {
        list.data[i] = list.data[i + 1];
    }
    list.size--;
    cout << "Элемент перед позицией " << position << " удалён.\n";
}

void delAfterPos(StaticList& list) {
    int position = readInt("После какой позиции удалить элемент? ");

    if (position < 0 || position >= list.size - 1) {
        cout << "Ошибка: после этой позиции удалить элемент нельзя.\n";
        return;
    }

    for (int i = position + 1; i < list.size - 1; i++) {
        list.data[i] = list.data[i + 1];
    }
    list.size--;
    cout << "Элемент после позиции " << position << " удалён.\n";
}

void delBeforeVal(StaticList& list) {
    int targetValue = readInt("Перед каким значением удалить элемент? ");
    int position = -1;
    for (int i = 0; i < list.size; i++) {
        if (list.data[i] == targetValue) {
            position = i;
            break;
        }
    }

    if (position == -1) {
        cout << "Значение " << targetValue << " не найдено.\n";
        return;
    }

    if (position == 0) {
        cout << "Ошибка: перед первым элементом удалить нечего.\n";
        return;
    }

    for (int i = position - 1; i < list.size - 1; i++) {
        list.data[i] = list.data[i + 1];
    }
    list.size--;
    cout << "Элемент перед значением " << targetValue
         << " удалён.\n";
}

void delAfterVal(StaticList& list) {
    int targetValue = readInt("После какого значения удалить элемент? ");
    int position = -1;
    for (int i = 0; i < list.size; i++) {
        if (list.data[i] == targetValue) {
            position = i;
            break;
        }
    }

    if (position == -1) {
        cout << "Значение " << targetValue << " не найдено.\n";
        return;
    }

    if (position == list.size - 1) {
        cout << "Ошибка: после последнего элемента удалить нечего.\n";
        return;
    }

    for (int i = position + 1; i < list.size - 1; i++) {
        list.data[i] = list.data[i + 1];
    }
    list.size--;
    cout << "Элемент после значения " << targetValue
         << " удалён.\n";
}
