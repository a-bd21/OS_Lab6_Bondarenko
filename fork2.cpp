#include <iostream>
#include <unistd.h>
#include <sys/types.h>
using namespace std;

int main() {
    pid_t pid = fork();
    if (pid < 0) {
        cerr << "Помилка виклику fork()" << endl;
        return 1;
    } else if (pid == 0) {
        cout << "[Дочірній процес] Мій PID = " << getpid() << ", PID батька = " << getppid() << endl;
    } else {
        cout << "[Батьківський процес] Мій PID = " << getpid() << ", PID дочірнього процесу = " << pid << endl;
    }
    return 0;
}
