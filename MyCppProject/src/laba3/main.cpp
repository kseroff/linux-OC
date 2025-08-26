#include <iostream>
#include <csignal>
#include <unistd.h>
#include <signal.h>

void handle_sigusr1(int signum);
void handle_sigusr2(int signum);

int main() {
    struct sigaction sa;
    sa.sa_handler = handle_sigusr1;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGUSR1, &sa, nullptr);
    
    // Игнорируем SIGUSR2 на старте
    signal(SIGUSR2, SIG_IGN);
    
    std::cout << "Process ID: " << getpid() << "\n";
    
    while (true) {
        pause();
    }
    
    return 0;
}

// Функция для обработки SIGUSR1
void handle_sigusr1(int signum) {
    std::cout << "Received SIGUSR1\n";
    
    // Игнорируем SIGUSR1
    signal(SIGUSR1, SIG_IGN);
    
    // Устанавливаем обработчик для SIGUSR2
    struct sigaction sa;
    sa.sa_handler = handle_sigusr2;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGUSR2, &sa, nullptr);
    
    // Сигнал SIGUSR2 теперь обрабатывается
}

// Функция для обработки SIGUSR2
void handle_sigusr2(int signum) {
    std::cout << "Received SIGUSR2\n";

    signal(SIGUSR2, SIG_IGN);
    
    struct sigaction sa;
    sa.sa_handler = handle_sigusr1;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGUSR1, &sa, nullptr);
}
