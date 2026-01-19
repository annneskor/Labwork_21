#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

#define SIZE 10

typedef struct Flight {
    char number[10];
    int dep_h, dep_m;
    int arr_h, arr_m;
    char dest[30];
    char plane[20];
    double distance;
} flight_t;

flight_t flights[SIZE] = {
        {"1", 10, 30, 12, 15, "Москва-Сочи", "Boeing", 1500},
        {"2", 14, 0, 16, 30, "Москва-Казань", "Airbus", 800},
        {"3", 18, 0, 19, 45, "Москва-Питер", "Boeing", 650},
        {"4", 22, 0, 6, 30, "Москва-Сочи", "IL-96", 6400},
        {"5", 8, 0, 10, 20, "Москва-Казань", "Airbus", 1200}
};

int count = 5;

int compareByDistance(const void* a, const void* b);
void print_ticket(flight_t f);
void print_array(flight_t* arr, int size);
void fill_array(flight_t* arr, int size);
void loadFromFile();
void printAll();
void editRecord();
void searchByNumber();
void sortByDistance();
void saveToFile();
void addRecord();

int main() {
    setlocale(LC_ALL, "");
    int choice;
    do {
        printf("\n=== МЕНЮ ===\n");
        printf("1. Показать все билеты\n");
        printf("2. Добавить билет\n");
        printf("3. Изменить билет\n");
        printf("4. Поиск по номеру рейса\n");
        printf("5. Сортировка по расстоянию\n");
        printf("6. Сохранить в файл\n");
        printf("7. Загрузить из файла\n");
        printf("0. Выход\n");
        printf("Выбор: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1: printAll(); break;
        case 2: addRecord(); break;
        case 3: editRecord(); break;
        case 4: searchByNumber(); break;
        case 5: sortByDistance(); break;
        case 6: saveToFile(); break;
        case 7: loadFromFile(); break;
        case 0: printf("Выход\n"); break;
        default: printf("Неверный выбор\n");
        }
    } while (choice != 0);

    return 0;
}

int compareByDistance(const void* a, const void* b) {
    const flight_t* flightA = (const flight_t*)a;
    const flight_t* flightB = (const flight_t*)b;

    double distanceA = flightA->distance;
    double distanceB = flightB->distance;

    if (distanceA < distanceB) {
        return -1;
    }
    else if (distanceA > distanceB) {
        return 1;
    }

    return 0;
}

void print_ticket(flight_t f) {
    printf("| %s | %02d:%02d | %02d:%02d | %s | %s | %.0f |\n",
        f.number, f.dep_h, f.dep_m, f.arr_h, f.arr_m,
        f.dest, f.plane, f.distance);
}

void print_array(flight_t* arr, int size) {
    for (int i = 0; i < size; i++) {
        print_ticket(arr[i]);
    }
}

void fill_array(flight_t* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("Билет %d:\n", i + 1);
        printf("Номер рейса: ");
        scanf("%s", arr[i].number);
        printf("Вылет (ч м): ");
        scanf("%d %d", &arr[i].dep_h, &arr[i].dep_m);
        printf("Прилет (ч м): ");
        scanf("%d %d", &arr[i].arr_h, &arr[i].arr_m);
        printf("Направление: ");
        scanf("%s", arr[i].dest);
        printf("Самолет: ");
        scanf("%s", arr[i].plane);
        printf("Расстояние: ");
        scanf("%lf", &arr[i].distance);
    }
}

void loadFromFile() {
    FILE* file = fopen("flights.txt", "r");
    if (!file) {
        printf("Файл не найден. Создан пустой массив.\n");
        return;
    }

    for (count = 0; count < SIZE; count++) {
        if (fscanf(file, "%s %d %d %d %d %s %s %lf",
            flights[count].number,
            &flights[count].dep_h, &flights[count].dep_m,
            &flights[count].arr_h, &flights[count].arr_m,
            flights[count].dest,
            flights[count].plane,
            &flights[count].distance) != 8) {
            break;
        }
    }

    fclose(file);
    printf("Загружено %d записей\n", count);
}

void printAll() {
    printf("\nВсе билеты:\n");
    printf("| Рейс | Вылет | Прилет | Направление | Самолет | Расстояние |\n");
    print_array(flights, count);
}

void editRecord() {
    int index;
    printf("Номер билета для изменения (1-%d): ", count);
    scanf("%d", &index);

    if (index < 1 || index > count) {
        printf("Неверный номер\n");
        return;
    }

    index--;
    printf("Номер рейса: ");
    scanf("%s", flights[index].number);
    printf("Вылет (ч м): ");
    scanf("%d %d", &flights[index].dep_h, &flights[index].dep_m);
    printf("Прилет (ч м): ");
    scanf("%d %d", &flights[index].arr_h, &flights[index].arr_m);
    printf("Направление: ");
    scanf("%s", flights[index].dest);
    printf("Самолет: ");
    scanf("%s", flights[index].plane);
    printf("Расстояние: ");
    scanf("%lf", &flights[index].distance);

    printf("Билет изменен\n");
}

void searchByNumber() {
    char number[10];
    printf("Введите номер рейса для поиска: ");
    scanf("%s", number);

    printf("Результаты поиска:\n");
    for (int i = 0; i < count; i++) {
        if (strcmp(flights[i].number, number) == 0) {
            print_ticket(flights[i]);
        }
    }
}

void sortByDistance() {
    qsort(flights, count, sizeof(flight_t), compareByDistance);
    printf("Отсортировано по расстоянию\n");
}

void saveToFile() {
    FILE* file = fopen("new_flights.txt", "w");
    if (!file) {
        printf("Ошибка создания файла\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s %d %d %d %d %s %s %.0f\n",
            flights[i].number,
            flights[i].dep_h, flights[i].dep_m,
            flights[i].arr_h, flights[i].arr_m,
            flights[i].dest,
            flights[i].plane,
            flights[i].distance);
    }

    fclose(file);
    printf("Сохранено в new_flights.txt\n");
}

void addRecord() {
    if (count >= SIZE) {
        printf("Массив полон\n");
        return;
    }

    printf("Добавление нового билета\n");
    printf("Номер рейса: ");
    scanf("%s", flights[count].number);
    printf("Вылет (ч м): ");
    scanf("%d %d", &flights[count].dep_h, &flights[count].dep_m);
    printf("Прилет (ч м): ");
    scanf("%d %d", &flights[count].arr_h, &flights[count].arr_m);
    printf("Направление: ");
    scanf("%s", flights[count].dest);
    printf("Самолет: ");
    scanf("%s", flights[count].plane);
    printf("Расстояние: ");
    scanf("%lf", &flights[count].distance);

    count++;
    printf("Билет добавлен\n");
}