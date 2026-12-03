#include <iostream>
#include <windows.h>
#include <cstdlib> 
#include <ctime>   

using namespace std;

const int MAX_SIZE = 100; 

struct StaticList {
    int data[MAX_SIZE];
    int size;
};

void init(StaticList& list);
void fillRandom(StaticList& list, int count); 
void printList(const StaticList& list);
void clearList(StaticList& list);
int readInt(const char* prompt);

// Вспомогательные функции
bool insertAtPosition(StaticList& list, int pos, int value);
bool removeAtPosition(StaticList& list, int pos);

// Функции ДОБАВЛЕНИЯ
void insertBeforePosition(StaticList& list);
void insertAfterPosition(StaticList& list);
void insertByValue(StaticList& list); 
void insertAfterValue(StaticList& list);
void insertBeforeValue(StaticList& list);

// Функции УДАЛЕНИЯ
void removeBeforePosition(StaticList& list);
void removeAfterPosition(StaticList& list);
void removeByValue(StaticList& list);
void removeAfterValue(StaticList& list);
void removeBeforeValue(StaticList& list);

// Функции ПОИСКА И ОБРАБОТКИ
void searchByPosition(const StaticList& list);
void searchByPosition(const StaticList& list, int pos);
int searchByValue(const StaticList& list, int value);
void searchByValue(const StaticList& list);
void findMinimum(const StaticList& list);
void sortList(StaticList& list);

void exitProgram();
void showInvalidChoice();


int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    srand(time(NULL)); 

    StaticList myList;
    init(myList);
    fillRandom(myList, 10); 

    int choice = -1;
    while (choice != 0) {
        cout << "\n=========== ГЛАВНОЕ МЕНЮ ===========\n";
        cout << "--- Добавление ---\n";
        cout << " 1. ПЕРЕД указанной позицией\n";
        cout << " 2. ПОСЛЕ указанной позиции\n";
        cout << " 3. Просто добавить значение в конец\n";
        cout << " 4. ПЕРЕД заданным значением\n";
        cout << " 5. ПОСЛЕ заданного значения\n";
        cout << "--- Удаление ---\n";
        cout << " 6. ПЕРЕД указанной позицией\n";
        cout << " 7. ПОСЛЕ указанной позиции\n";
        cout << " 8. Удалить само значение\n";
        cout << " 9. ПЕРЕД заданным элементом\n";
        cout << "10. ПОСЛЕ заданного элемента\n";
        cout << "--- Поиск и операции ---\n";
        cout << "11. Найти значение по позиции\n";
        cout << "12. Найти позицию по значению\n";
        cout << "13. Найти позицию МИНИМАЛЬНОГО элемента\n";
        cout << "14. Упорядочить (отсортировать) список\n";
        cout << "15. Вывести все элементы списка\n";
        cout << "16. Очистить (удалить) весь список\n";
        cout << " 0. Выход\n";
        choice = readInt("Выберите действие: ");

        switch (choice) {
            case 1:
                insertBeforePosition(myList);
                break;
            case 2:
                insertAfterPosition(myList);
                break;
            case 3:
                insertByValue(myList);
                break;
            case 4:
                insertBeforeValue(myList);
                break;
            case 5:
                insertAfterValue(myList);
                break;
            case 6:
                removeBeforePosition(myList);
                break;
            case 7:
                removeAfterPosition(myList);
                break;
            case 8:
                removeByValue(myList);
                break;
            case 9:
                removeBeforeValue(myList);
                break;
            case 10:
                removeAfterValue(myList);
                break;
            case 11:
                searchByPosition(myList);
                break;
            case 12:
                searchByValue(myList);
                break;
            case 13:
                findMinimum(myList);
                break;
            case 14:
                sortList(myList);
                break;
            case 15:
                printList(myList);
                break;
            case 16:
                clearList(myList);
                break;
            case 0:
                exitProgram();
                break;
            default:
                showInvalidChoice();
        }
    }
    return 0;
}


// 1. Инициализация списка
void init(StaticList& list) {
    list.size = 0;
    cout << "Список создан. Сейчас он пуст.\n";
}

int readInt(const char* prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            return value;
        }

        cout << "Ошибка: введите целое число.\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

void exitProgram() {
    cout << "Программа завершена.\n";
}

void showInvalidChoice() {
    cout << "Ошибка: такого пункта меню нет. Выберите число от 0 до 16.\n";
}

// Заполнение случайными числами
void fillRandom(StaticList& list, int count) {
    if (count <= 0) {
        cout << "Случайные элементы не добавлены: количество должно быть положительным.\n";
        return;
    }
    if (list.size >= MAX_SIZE) {
        cout << "Случайные элементы не добавлены: список уже заполнен.\n";
        return;
    }

    int added = 0;
    while (added < count && list.size < MAX_SIZE) {
        list.data[list.size] = rand() % 100; // Случайное число от 0 до 99
        list.size++;
        added++;
    }
    cout << "В список добавлено случайных элементов: " << added << ".\n";
}

// 2. Вывод элементов
void printList(const StaticList& list) {
    if (list.size == 0) {
        cout << "Список пуст.\n";
        return;
    }
    cout << "Элементы списка: ";
    for (int i = 0; i < list.size; i++) {
        cout << "[" << i << "]=" << list.data[i] << "  ";
    }
    cout << "\n";
}

// 3. Очистка списка
void clearList(StaticList& list) {
    list.size = 0;
    cout << "Список полностью очищен.\n";
}

// --- Вспомогательные функции добавления и удаления по индексу ---
bool insertAtPosition(StaticList& list, int pos, int value) {
    if (list.size >= MAX_SIZE) {
        cout << "Ошибка: Список переполнен!\n";
        return false;
    }
    if (pos < 0 || pos > list.size) {
        cout << "Ошибка: Неверная позиция!\n";
        return false;
    }
    for (int i = list.size; i > pos; i--) {
        list.data[i] = list.data[i - 1];
    }
    list.data[pos] = value;
    list.size++;
    return true;
}

bool removeAtPosition(StaticList& list, int pos) {
    if (list.size == 0) {
        cout << "Ошибка: Список пуст!\n";
        return false;
    }
    if (pos < 0 || pos >= list.size) {
        cout << "Ошибка: Нет элемента на этой позиции!\n";
        return false;
    }
    for (int i = pos; i < list.size - 1; i++) {
        list.data[i] = list.data[i + 1];
    }
    list.size--;
    return true;
}

// --- ДОБАВЛЕНИЕ ---

void insertBeforePosition(StaticList& list) {
    int pos = readInt("Перед какой позицией добавить? (от 0): ");
    int value = readInt("Что добавить?: ");

    if (insertAtPosition(list, pos, value))
        cout << "Элемент " << value << " добавлен перед позицией " << pos << ".\n";
}

void insertAfterPosition(StaticList& list) {
    int pos = readInt("После какой позиции добавить? (от 0): ");
    int value = readInt("Что добавить?: ");

    if (insertAtPosition(list, pos + 1, value))
        cout << "Элемент " << value << " добавлен после позиции " << pos << ".\n";
}

void insertByValue(StaticList& list) {
    int value = readInt("Введите значение для добавления: ");

    if (insertAtPosition(list, list.size, value))
        cout << "Элемент " << value << " добавлен в конец списка.\n";
}

void insertBeforeValue(StaticList& list) {
    int targetValue = readInt("Перед каким значением добавить?: ");
    int newValue = readInt("Что добавить?: ");
    int pos = searchByValue(list, targetValue);
    if (pos != -1) {
        if (insertAtPosition(list, pos, newValue)) {
            cout << "Элемент " << newValue << " добавлен перед значением "
                 << targetValue << ".\n";
        }
    } else {
        cout << "Значение " << targetValue << " не найдено.\n";
    }
}

void insertAfterValue(StaticList& list) {
    int targetValue = readInt("После какого значения добавить?: ");
    int newValue = readInt("Что добавить?: ");
    int pos = searchByValue(list, targetValue);
    if (pos != -1) {
        if (insertAtPosition(list, pos + 1, newValue)) {
            cout << "Элемент " << newValue << " добавлен после значения "
                 << targetValue << ".\n";
        }
    } else {
        cout << "Значение " << targetValue << " не найдено.\n";
    }
}

// --- УДАЛЕНИЕ ---
void removeBeforePosition(StaticList& list) {
    int pos = readInt("Удалить элемент ПЕРЕД какой позицией? (от 0): ");

    if (pos <= 0 || pos >= list.size) {
        cout << "Ошибка: Перед этой позицией удалять нечего!\n";
        return;
    }
    if (removeAtPosition(list, pos - 1))
        cout << "Элемент перед позицией " << pos << " удален.\n";
}

void removeAfterPosition(StaticList& list) {
    int pos = readInt("Удалить элемент ПОСЛЕ какой позиции? (от 0): ");

    if (pos < 0 || pos >= list.size - 1) {
        cout << "Ошибка: После этой позиции удалять нечего!\n";
        return;
    }
    if (removeAtPosition(list, pos + 1))
        cout << "Элемент после позиции " << pos << " удален.\n";
}

void removeByValue(StaticList& list) {
    int value = readInt("Какое значение удалить?: ");

    int pos = searchByValue(list, value);
    if (pos != -1) {
        removeAtPosition(list, pos);
        cout << "Значение " << value << " удалено.\n";
    } else {
        cout << "Элемент " << value << " не найден.\n";
    }
}

void removeBeforeValue(StaticList& list) {
    int targetValue = readInt("Удалить элемент ПЕРЕД каким значением?: ");

    int pos = searchByValue(list, targetValue);
    if (pos == -1) {
        cout << "Элемент " << targetValue << " не найден.\n";
    } else if (pos == 0) {
        cout << "Ошибка: Элемент " << targetValue << " стоит первым, перед ним нет значений.\n";
    } else {
        removeAtPosition(list, pos - 1);
        cout << "Элемент перед значением " << targetValue << " удален.\n";
    }
}

void removeAfterValue(StaticList& list) {
    int targetValue = readInt("Удалить элемент ПОСЛЕ каким значением?: ");

    int pos = searchByValue(list, targetValue);
    if (pos == -1) {
        cout << "Элемент " << targetValue << " не найден.\n";
    } else if (pos == list.size - 1) {
        cout << "Ошибка: Элемент " << targetValue << " стоит последним, после него нет значений.\n";
    } else {
        removeAtPosition(list, pos + 1);
        cout << "Элемент после значения " << targetValue << " удален.\n";
    }
}

// --- ПОИСК И ОПЕРАЦИИ ---

void searchByPosition(const StaticList& list, int pos) {
    if (pos < 0 || pos >= list.size) {
        cout << "Ошибка: На этой позиции нет элементов.\n";
        return;
    }
    cout << "На позиции " << pos << " находится: " << list.data[pos] << "\n";
}

void searchByPosition(const StaticList& list) {
    int pos = readInt("Введите позицию (индекс): ");
    searchByPosition(list, pos);
}

int searchByValue(const StaticList& list, int value) {
    for (int i = 0; i < list.size; i++) {
        if (list.data[i] == value) {
            return i;
        }
    }
    return -1;
}

void searchByValue(const StaticList& list) {
    int value = readInt("Какое значение ищем?: ");
    int pos = searchByValue(list, value);

    if (pos != -1) {
        cout << "Значение найдено на позиции: " << pos << "\n";
    } else {
        cout << "Такого значения нет в списке.\n";
    }
}

void findMinimum(const StaticList& list) {
    if (list.size == 0) {
        cout << "Список пуст.\n";
        return;
    }
    int minPos = 0;
    for (int i = 1; i < list.size; i++) {
        if (list.data[i] < list.data[minPos]) {
            minPos = i;
        }
    }
    cout << "Минимальный элемент: " << list.data[minPos] << " (находится на позиции " << minPos << ").\n";
}

void sortList(StaticList& list) {
    if (list.size <= 1) {
        cout << "Слишком мало элементов для сортировки.\n";
        return;
    }
    for (int i = 0; i < list.size - 1; i++) {
        for (int j = 0; j < list.size - i - 1; j++) {
            if (list.data[j] > list.data[j + 1]) {
                int temp = list.data[j];
                list.data[j] = list.data[j + 1];
                list.data[j + 1] = temp;
            }
        }
    }
    cout << "Список успешно упорядочен (по возрастанию).\n";
}