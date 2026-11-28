#include <iostream>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
using namespace std;

int main() {
    pid_t pid = fork();
    if (pid < 0) {
        cerr << "Помилка виклику fork()" << endl;
        return 1;
    } else if (pid == 0) {
        cout << "  [Дочірній процес] Початок роботи (PID = " << getpid() << ")" << endl;
        sleep(1);
        cout << "  [Дочірній процес] Виконання завдання..." << endl;
        sleep(1);
        cout << "  [Дочірній процес] Роботу завершено." << endl;
    } else {
        cout << "[Батьківський процес] Почав виконуватися, очікую завершення дочірнього процесу..." << endl;
        wait(nullptr);
        cout << "[Батьківський процес] Дочірній процес завершився." << endl;
    }
    return 0;
}
