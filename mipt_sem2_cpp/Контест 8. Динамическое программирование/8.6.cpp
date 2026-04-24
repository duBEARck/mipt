#include <iostream>
using std::cout;
using std::cin;
using std::endl;
struct Record {
    unsigned long int id_record; // уникальный номер записи
    unsigned long int id_user;   // уникальный номер работника
    unsigned long int timestamp; // время поставки
    int load;                    // объем поставки
                                 // (положительное число - добыча, отрицательное - отправка)
};


void lame_audit(Record* log, unsigned int n, int lithium_initial) {
    // Сортировка массива по полю timestamp (пузырьковая сортировка)
    for (unsigned int i = 0; i < n - 1; ++i) {
        for (unsigned int j = 0; j < n - i - 1; ++j) {
            if (log[j].timestamp > log[j + 1].timestamp) {
                // Обмен местами
                Record temp = log[j];
                log[j] = log[j + 1];
                log[j + 1] = temp;
            }
        }
    }

    int current_lithium = lithium_initial;

    // Проход по отсортированному массиву и проверка баланса
    for (unsigned int i = 0; i < n; ++i) {
        current_lithium += log[i].load;

        if (current_lithium < 0) {
            std::cout << "NEGATIVE AMOUNT OF LITHIUM" << std::endl;
        }
    }
}

int main()
{
    unsigned int n;
    cin >> n;
    Record* log = new Record[n];
    for (unsigned int i = 0; i < n; i++)
        cin >> log[i].id_record >> log[i].id_user >> log[i].timestamp >> log[i].load;
    int lithium;
    cin >> lithium;
    lame_audit(log, n, lithium);
    for (unsigned int i = 0; i < n; i++)
        cout << log[i].id_record << " " << log[i].id_user << " " << log[i].timestamp << " " << log[i].load << endl;
    delete[] log;
    return 0;
}