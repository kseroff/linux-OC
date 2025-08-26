#ifndef DAEMON_LIB_H
#define DAEMON_LIB_H

#include <string>

// Запуск демона
void start_daemon(const std::string& file_path);

#endif // DAEMON_LIB_H

//goto: сделать iso/dll из этой библиотеки. узнать зачем нужен флаг -fPIC
//разобраться с ключами.
//разобраться с сегментами хранения памяти в С++ (stack, data, static, text, utext ....)