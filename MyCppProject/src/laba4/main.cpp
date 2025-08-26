#include <iostream>
#include <fstream>
#include <csignal>
#include <ctime>
#include <cstring>
#include <unistd.h>
#include <sys/time.h>

volatile sig_atomic_t stop = 0;

// Обработчик сигнала для прерывания
void handle_signal(int signal) {
    stop = 1;
}

// Функция для чтения содержимого файла
void read_file(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) {
        std::cerr << "Не удалось открыть файл: " << filename << std::endl;
        return;
    }
    
    std::string line;
    while (std::getline(file, line)) {
    }
}

void setup_timer() {
    struct itimerval timer;
    timer.it_value.tv_sec = 1;  // Первоначальное значение таймера
    timer.it_value.tv_usec = 0;
    timer.it_interval.tv_sec = 1;  // Интервал таймера
    timer.it_interval.tv_usec = 0;
    setitimer(ITIMER_REAL, &timer, nullptr);
}

int main() {
    std::signal(SIGINT, handle_signal);

    setup_timer();

    clock_t start_task, end_task;
    clock_t start_kernel, end_kernel;

    start_task = clock();
    read_file("test_file.txt"); 
    end_task = clock();

    double task_time = double(end_task - start_task) / CLOCKS_PER_SEC;

    start_kernel = clock();
    while (!stop) {
        usleep(100000);
    }
    end_kernel = clock();

    double kernel_time = double(end_kernel - start_kernel) / CLOCKS_PER_SEC;

    double total_time = task_time + kernel_time;
    double task_percentage = (task_time / total_time) * 100;
    double kernel_percentage = (kernel_time / total_time) * 100;

    std::cout << "Время выполнения задачи: " << task_time << " секунд" << std::endl;
    std::cout << "Время выполнения ядра: " << kernel_time << " секунд" << std::endl;
    std::cout << "Процент времени задачи: " << task_percentage << "%" << std::endl;
    std::cout << "Процент времени ядра: " << kernel_percentage << "%" << std::endl;

    return 0;
}
