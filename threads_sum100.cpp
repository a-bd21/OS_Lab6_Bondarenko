#include <iostream>
#include <pthread.h>
using namespace std;

void* sumFirst100(void* arg) {
    int* sum = new int(0);
    for (int i = 1; i <= 100; i++) {
        *sum += i;
    }
    pthread_exit((void*)sum);
}

int main() {
    pthread_t t1;
    void* resPtr = nullptr;

    pthread_create(&t1, nullptr, sumFirst100, nullptr);

    if (pthread_equal(pthread_self(), t1)) {
        cerr << "Помилка: спроба синхронізації потоку із самим собою!" << endl;
        return 1;
    } else {
        cout << "Перевірка пройдена: потік не синхронізується сам із собою." << endl;
        pthread_join(t1, &resPtr);
    }

    int total = *(int*)resPtr;
    cout << "Сума перших 100 натуральних чисел = " << total << endl;

    delete (int*)resPtr;
    return 0;
}
