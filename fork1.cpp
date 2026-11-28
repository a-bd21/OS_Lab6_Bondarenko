#include <iostream>
#include <unistd.h>
using namespace std;

int main() {
    cout << "Повідомлення перед викликом fork()" << endl;
    fork();
    cout << "Процес виконується, PID = " << getpid() << endl;
    sleep(30);
    return 0;
}
