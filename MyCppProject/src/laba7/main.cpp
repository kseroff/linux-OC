#include <fstream>
#include <iostream>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/types.h>
#include <unistd.h>
#include <cstdlib>
#include <ctime>
#include <wait.h>

const int NUM_PROCESSES = 5;
const int NUM_ITERATIONS = 30;

// Структура для управления семафорами
union semun {
    int val;               // для SETVAL
    struct semid_ds *buf;  // для IPC_STAT, IPC_SET
    unsigned short *array; // для GETALL, SETALL
};

void initialize_semaphores(int sem_id) {
    semun sem_union;
    sem_union.val = 0;
    for (int i = 0; i < NUM_PROCESSES; ++i) {
        semctl(sem_id, i, SETVAL, sem_union);
    }
    // Запускаем первый процесс
    sem_union.val = 1;
    semctl(sem_id, 0, SETVAL, sem_union);
}

void wait_on_semaphore(int sem_id, int sem_num) {
    struct sembuf sb;
    sb.sem_num = sem_num;
    sb.sem_op = -1; // Ждем, пока семафор станет доступен
    sb.sem_flg = 0;
    semop(sem_id, &sb, 1);
}

void signal_semaphore(int sem_id, int sem_num) {
    struct sembuf sb;
    sb.sem_num = sem_num;
    sb.sem_op = 1; // Освобождаем семафор
    sb.sem_flg = 0;
    semop(sem_id, &sb, 1);
}

void process_work(int process_num, int sem_id) {
    srand(time(nullptr) ^ (getpid() << 0));

    for (int i = 1; i <= NUM_ITERATIONS; ++i) {
        wait_on_semaphore(sem_id, process_num);

        int delay = (rand() % 500 + 100) * 1000; // ot 100 do 600
        usleep(delay);

        std::cout << "Process " << process_num + 1 << " iteration " << i 
                  << " with delay " << delay << " ms\n" << std::flush;

        // Передаем управление следующему процессу
        signal_semaphore(sem_id, (process_num + 1) % NUM_PROCESSES);
    }
}

int main() {

    std::ofstream ofs("/tmp/shmfile");
    ofs.close();

    key_t key = ftok("/tmp/shmfile", 65);
    if (key == -1) {
        perror("ftok");
        return 1;
    }

    // Создаем массив семафоров
    int sem_id = semget(key, NUM_PROCESSES, 0666 | IPC_CREAT);
    if (sem_id == -1) {
        perror("semget");
        return 1;
    }
    initialize_semaphores(sem_id);

    pid_t pids[NUM_PROCESSES];
    for (int i = 0; i < NUM_PROCESSES; ++i) {
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            return 1;
        } else if (pid == 0) {
            // Дочерний процесс
            process_work(i, sem_id);
            return 0;
        } else {
            // Родительский процесс (сохраняет PID дочернего процесса)
            pids[i] = pid;
        }
    }

    // Ожидаем завершения всех дочерних процессов
    for (int i = 0; i < NUM_PROCESSES; ++i) {
        waitpid(pids[i], nullptr, 0);
    }

    std::cout << "All processes finished simultaneously.\n";

    // удаляем симофоры
    semctl(sem_id, 0, IPC_RMID);

    return 0;
}
