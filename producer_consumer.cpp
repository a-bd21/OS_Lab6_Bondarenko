#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cctype>
#include <pthread.h>
using namespace std;

vector<string> buffer;
bool producerDone = false;

pthread_mutex_t mtx = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t condVar = PTHREAD_COND_INITIALIZER;

int totalWords = 0;
int totalChars = 0;
int totalPunct = 0;

void* producer(void* arg) {
    const char* filename = (const char*)arg;
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Помилка: не вдалося відкрити файл '" << filename << "'." << endl;
        pthread_mutex_lock(&mtx);
        producerDone = true;
        pthread_cond_broadcast(&condVar);
        pthread_mutex_unlock(&mtx);
        return nullptr;
    }

    string line;
    while (getline(file, line)) {
        pthread_mutex_lock(&mtx);
        buffer.push_back(line);
        pthread_cond_broadcast(&condVar);
        pthread_mutex_unlock(&mtx);
    }
    file.close();

    pthread_mutex_lock(&mtx);
    producerDone = true;
    pthread_cond_broadcast(&condVar);
    pthread_mutex_unlock(&mtx);
    return nullptr;
}

void* consumerWords(void* arg) {
    size_t idx = 0;
    while (true) {
        pthread_mutex_lock(&mtx);
        while (idx == buffer.size() && !producerDone) {
            pthread_cond_wait(&condVar, &mtx);
        }
        if (idx < buffer.size()) {
            string line = buffer[idx++];
            pthread_mutex_unlock(&mtx);

            istringstream iss(line);
            string word;
            while (iss >> word) {
                totalWords++;
            }
        } else {
            pthread_mutex_unlock(&mtx);
            break;
        }
    }
    return nullptr;
}

void* consumerChars(void* arg) {
    size_t idx = 0;
    while (true) {
        pthread_mutex_lock(&mtx);
        while (idx == buffer.size() && !producerDone) {
            pthread_cond_wait(&condVar, &mtx);
        }
        if (idx < buffer.size()) {
            string line = buffer[idx++];
            pthread_mutex_unlock(&mtx);

            totalChars += (int)line.length();
        } else {
            pthread_mutex_unlock(&mtx);
            break;
        }
    }
    return nullptr;
}

void* consumerPunct(void* arg) {
    size_t idx = 0;
    while (true) {
        pthread_mutex_lock(&mtx);
        while (idx == buffer.size() && !producerDone) {
            pthread_cond_wait(&condVar, &mtx);
        }
        if (idx < buffer.size()) {
            string line = buffer[idx++];
            pthread_mutex_unlock(&mtx);

            for (unsigned char c : line) {
                if (ispunct(c)) {
                    totalPunct++;
                }
            }
        } else {
            pthread_mutex_unlock(&mtx);
            break;
        }
    }
    return nullptr;
}

int main(int argc, char* argv[]) {
    const char* filename = (argc > 1) ? argv[1] : "input.txt";

    pthread_t prodThread, cons1, cons2, cons3;

    pthread_create(&prodThread, nullptr, producer, (void*)filename);
    pthread_create(&cons1, nullptr, consumerWords, nullptr);
    pthread_create(&cons2, nullptr, consumerChars, nullptr);
    pthread_create(&cons3, nullptr, consumerPunct, nullptr);

    pthread_join(prodThread, nullptr);
    pthread_join(cons1, nullptr);
    pthread_join(cons2, nullptr);
    pthread_join(cons3, nullptr);

    cout << "Файл: " << filename << endl;
    cout << "Оброблено рядків: " << buffer.size() << endl;
    cout << "Консюмер 1 — Кількість слів: " << totalWords << endl;
    cout << "Консюмер 2 — Кількість символів: " << totalChars << endl;
    cout << "Консюмер 3 — Кількість знаків пунктуації: " << totalPunct << endl;

    return 0;
}
