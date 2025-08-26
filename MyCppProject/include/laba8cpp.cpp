#include "laba8h.h"
#include <iostream>
#include <fstream>
#include <string>
#include <csignal>
#include <ctime>
#include <unistd.h>
#include <sys/stat.h>

std::ofstream file;
bool run = true;

// Обработчик сигнала SIGHUP
void handle_sighup(int signum) {
    run = false;
    if (file.is_open()) {
        file.close();
    }
}

// Запись текущего времени в файл
void write_current_time(std::ofstream& file) {
    auto now = std::time(nullptr);
    auto local_time = std::localtime(&now);
    char buffer[100];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", local_time);
    file << buffer << std::endl;
    file.flush();
}

// Функция запуска демона
void start_daemon(const std::string& file_path) {
    const char* pid_file = "/tmp/daemon_process.pid";

    pid_t pid = fork();
    if (pid < 0) {
        std::cerr << "Fork failed!" << std::endl;
        return;
    }
    if (pid > 0) {
        return;  // Родительский процесс завершает работу
    }

    if (setsid() < 0) {
        std::cerr << "Failed to create a new session!" << std::endl;
        return;
    }

    std::signal(SIGHUP, handle_sighup);
    umask(0);

    std::ofstream pidFile(pid_file);
    if (!pidFile.is_open()) {
        std::cerr << "Failed to open PID file!" << std::endl;
        return;
    }
    pidFile << getpid() << std::endl;
    pidFile.close();

    file.open(file_path, std::ios::app);
    if (!file.is_open()) {
        std::cerr << "Failed to open the file!" << std::endl;
        return;
    }

    while (run) {
        write_current_time(file);
        sleep(10);
    }

    file.close();
}
