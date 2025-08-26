#include <iostream>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <dirent.h>
#include <pwd.h>
#include <grp.h>
#include <fcntl.h>
#include <cstring>
#include <vector>
#include <string>
#include <errno.h>

bool check_write_permission(const struct stat &fileStat, uid_t uid)
{
    
    if (fileStat.st_uid == uid)
    { 
        return (fileStat.st_mode & S_IWUSR) != 0; // prava dostupa
    }
    return false;
}

void write_to_file(int fd, const std::string &data)
{
    write(fd, data.c_str(), data.length());
}

int main()
{
    const char *dir_path = "./";
    DIR *dir = opendir(dir_path);

    if (!dir)
    {
        std::cerr << "Ошибка открытия каталога: " << strerror(errno) << std::endl;
        return 1;
    }

    struct dirent *entry;
    struct stat fileStat;
    uid_t uid = getuid();
    std::vector<std::string> writable_files; // Список файлов с правами на запись

    int output_fd = creat("writable_files.txt", 0644);
    if (output_fd == -1)
    {
        std::cerr << "Ошибка создания файла: " << strerror(errno) << std::endl;
        closedir(dir);
        return 1;
    }

    while ((entry = readdir(dir)) != nullptr)
    {
        std::string file_path = std::string(dir_path) + "/" + entry->d_name;

        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
        {
            continue;
        }

        if (stat(file_path.c_str(), &fileStat) == -1)
        {
            std::cerr << "Ошибка получения информации о файле: " << strerror(errno) << std::endl;
            continue;
        }

        if (check_write_permission(fileStat, uid))
        {
            writable_files.push_back(file_path);
        }
    }

    for (const auto &file : writable_files)
    {
        std::cout << file << std::endl;
        write_to_file(output_fd, file + "\n");
    }

    close(output_fd);
    closedir(dir);

    return 0;
}
