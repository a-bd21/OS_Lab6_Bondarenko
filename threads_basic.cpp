#include <iostream>
#include <pthread.h>
using namespace std;

void* threadFunc1(void* arg) {
    cout << "Потік 1: Виконується перша потокова функція." << endl;
    return nullptr;
}

void* threadFunc2(void* arg) {
    cout << "Потік 2: Виконується друга потокова функція." << endl;
    return nullptr;
}

int main() {
    pthread_t t1, t2;
    pthread_create(&t1, nullptr, threadFunc1, nullptr);
    pthread_create(&t2, nullptr, threadFunc2, nullptr);

    pthread_join(t1, nullptr);
    pthread_join(t2, nullptr);
    return 0;
}
