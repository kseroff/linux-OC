#include "message_queue.h"
#include <iostream>
#include <csignal>
#include <vector>

// ID очереди сообщенияя
int msgid;

void cleanup(int signum) {
    std::cout << "\nЗавершение работы. Удаление очереди сообщений...\n";
    msgctl(msgid, IPC_RMID, nullptr);
    exit(0);
}

int main(int argc, char* argv[]) {

    int process_num = std::atoi(argv[1]);

    // Создание уникального ключа для очереди сообщений
    key_t key = ftok("./queuefile", 65);
    if (key == -1) {
        std::cerr << "Ошибка при создании ключа.\n";
        return 1;
    }

    // Получение или создание очереди сообщений
    msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid == -1) {
        std::cerr << "Ошибка при создании/получении очереди сообщений.\n";
        return 1;
    }

    // Если это первый процесс, устанавливаем обработчик сигнала
    if (process_num == 1) {
        std::cout << "Основной процесс ждет подключения...\n";
        std::signal(SIGINT, cleanup);

        std::vector<Message> connected_processes;

        while (true) {
            Message msg;
            receive_message(msgid, 1, msg); // Чтение сообщения от процессов
            std::cout << "Подключился процесс " << msg.process_num << " с PID: " << msg.pid << "\n";
            connected_processes.push_back(msg);
        }
    } else {
        // Отправка информации о процессе в очередь сообщений
        send_message(msgid, 1, process_num);
        std::cout << "Процесс " << process_num << " отправил данные о себе.\n";

        pause();
    }

    return 0;
}
