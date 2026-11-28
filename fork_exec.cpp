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
        cout << "Дочірній процес запускає утиліту ls -l:" << endl;
        char* args[] = {(char*)"/bin/ls", (char*)"-l", nullptr};
        char* env[] = {nullptr};
        execve("/bin/ls", args, env);
        cerr << "Помилка виконання execve()" << endl;
        return 1;
    } else {
        wait(nullptr);
        cout << "Батьківський процес: виконання команди ls завершено." << endl;
    }
    return 0;
}
