#ifndef MESSAGE_QUEUE_H
#define MESSAGE_QUEUE_H

#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>
#include <cstdlib>
#include <cstring>
#include <iostream>

struct Message {
    long mtype;
    pid_t pid;
    int process_num;
};

void send_message(int msgid, long type, int process_num) {
    Message msg;
    msg.mtype = type;
    msg.pid = getpid();
    msg.process_num = process_num;

    if (msgsnd(msgid, &msg, sizeof(Message) - sizeof(long), 0) == -1) {
        std::cerr << "Ошибка при отправке сообщения.\n";
        exit(1);
    }
}

void receive_message(int msgid, long type, Message &msg) {
    if (msgrcv(msgid, &msg, sizeof(Message) - sizeof(long), type, 0) == -1) {
        std::cerr << "Ошибка при получении сообщения.\n";
        exit(1);
    }
}

#endif
