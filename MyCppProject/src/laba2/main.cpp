#include <iostream>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/prctl.h>
#include <cstdlib>

void countInstances() {
    std::string command = "ps h -o cmd | grep './laba2' | wc -l";
    // Вызов команды через system()
    system(command.c_str());
}

void onExit() {
    std::cout << "Программа завершена.\n";
}

int main() {
    // Регистрация функции для вызова при завершении программы
    atexit(onExit);

    std::cout << "Текущий процесс PID: " << getpid() << ", родительский процесс PID: " << getppid() << "\n";

    pid_t pid = fork();

    if (pid == -1) {
        std::cerr << "Ошибка при вызове fork().\n";
        exit(EXIT_FAILURE);
    } else if (pid == 0) {
        // Это дочерний процесс
        std::cout << "Это дочерний процесс с PID: " << getpid() << "\n";
        raise(SIGTRAP);
        prctl(PR_SET_PDEATHSIG, SIGKILL);
        execl("/bin/sleep", "sleep", "5", nullptr);

        // Если execl() завершился неудачей
        std::cerr << "Ошибка при вызове execl().\n";
        exit(EXIT_FAILURE);
    } else {
        // Это родительский процесс

        wait(nullptr);
        std::cout << "Дочерний процесс завершен.\n";

        std::cout << "Количество запущенных экземпляров программы: ";
        countInstances();
    }

    return 0;
}
