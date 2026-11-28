#include <iostream>
#include <pthread.h>
using namespace std;

struct Numbers {
    int a;
    int b;
};

void* calcSum(void* arg) {
    Numbers* nums = (Numbers*)arg;
    cout << "Потік 1 — Сума чисел (" << nums->a << " + " << nums->b << ") = " << (nums->a + nums->b) << endl;
    return nullptr;
}

void* calcProd(void* arg) {
    Numbers* nums = (Numbers*)arg;
    cout << "Потік 2 — Добуток чисел (" << nums->a << " * " << nums->b << ") = " << (nums->a * nums->b) << endl;
    return nullptr;
}

int main() {
    Numbers data = {8, 5};
    pthread_t t1, t2;

    pthread_create(&t1, nullptr, calcSum, &data);
    pthread_create(&t2, nullptr, calcProd, &data);

    pthread_join(t1, nullptr);
    pthread_join(t2, nullptr);
    return 0;
}
