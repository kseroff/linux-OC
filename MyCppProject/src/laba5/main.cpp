#include <iostream>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <signal.h>

const char* fifoPath = "/tmp/my_named_pipe";
volatile bool running = true;

void handleSignal(int sig) {
    running = false;
}

int main() {
    signal(SIGINT, handleSignal);

    if (mkfifo(fifoPath, 0666) == -1) {
        if (errno != EEXIST) {
            std::cerr << "Ошибка создания FIFO: " << strerror(errno) << std::endl;
            return 1;
        }
    }

    std::cout << "Ожидание подключения к каналу..." << std::endl;

    while (running) {
        // Открываем FIFO для записи (блокируется, пока читающая сторона не подключится)
        int fifoFd = open(fifoPath, O_WRONLY);
        if (fifoFd == -1) {
            std::cerr << "Ошибка открытия FIFO: " << strerror(errno) << std::endl;
            break;
        }

        std::cout << "Читающая сторона подключена. Генерация сообщений..." << std::endl;

        int counter = 0;
        while (running) {
            std::string message = "Сообщение #" + std::to_string(counter) + "\n";

            // Пишем сообщение в FIFO
            if (write(fifoFd, message.c_str(), message.size()) == -1) {
                std::cerr << "Ошибка записи в FIFO: " << strerror(errno) << std::endl;
                break;
            }

            counter++;
            sleep(1);

            // Проверяем, осталась ли читающая сторона подключенной
            if (fcntl(fifoFd, F_GETPIPE_SZ) == -1 && errno == EPIPE) {
                std::cout << "Читающая сторона отключена. Ожидание нового подключения..." << std::endl;
                break;
            }
        }

        close(fifoFd);
    }

    unlink(fifoPath);
    std::cout << "Программа завершена." << std::endl;
    return 0;
}