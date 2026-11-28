#include <iostream>
#include <pthread.h>
using namespace std;

void* showThreadId(void* arg) {
    int num = *(int*)arg;
    cout << "Потік " << num << ": ідентифікатор pthread_self() = " << pthread_self() << endl;
    return nullptr;
}

int main() {
    pthread_t t1, t2;
    int id1 = 1, id2 = 2;

    pthread_create(&t1, nullptr, showThreadId, &id1);
    pthread_create(&t2, nullptr, showThreadId, &id2);

    pthread_join(t1, nullptr);
    pthread_join(t2, nullptr);

    if (pthread_equal(t1, t2)) {
        cout << "Результат pthread_equal(): потоки мають однакові ідентифікатори." << endl;
    } else {
        cout << "Результат pthread_equal(): потоки мають різні ідентифікатори." << endl;
    }
    return 0;
}
