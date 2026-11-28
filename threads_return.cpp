#include <iostream>
#include <pthread.h>
using namespace std;

struct Numbers {
    int a;
    int b;
};

void* threadSum(void* arg) {
    Numbers* nums = (Numbers*)arg;
    int* result = new int(nums->a + nums->b);
    pthread_exit((void*)result);
}

void* threadProd(void* arg) {
    Numbers* nums = (Numbers*)arg;
    int* result = new int(nums->a * nums->b);
    pthread_exit((void*)result);
}

int main() {
    Numbers data = {4, 6};
    pthread_t t1, t2;
    void* sumPtr = nullptr;
    void* prodPtr = nullptr;

    pthread_create(&t1, nullptr, threadSum, &data);
    pthread_create(&t2, nullptr, threadProd, &data);

    pthread_join(t1, &sumPtr);
    pthread_join(t2, &prodPtr);

    int sum = *(int*)sumPtr;
    int prod = *(int*)prodPtr;

    cout << "Отримано з потоку 1 (сума): " << sum << endl;
    cout << "Отримано з потоку 2 (добуток): " << prod << endl;

    if (sum > prod) {
        cout << "Порівняння: сума більша за добуток (" << sum << " > " << prod << ")." << endl;
    } else if (sum < prod) {
        cout << "Порівняння: добуток більший за суму (" << prod << " > " << sum << ")." << endl;
    } else {
        cout << "Порівняння: сума і добуток рівні (" << sum << " == " << prod << ")." << endl;
    }

    delete (int*)sumPtr;
    delete (int*)prodPtr;
    return 0;
}
