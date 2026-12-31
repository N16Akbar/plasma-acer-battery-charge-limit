#include "wmisysfs.h"

#include <cerrno>
#include <charconv>
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <fcntl.h>
#include <unistd.h>

namespace
{
    ssize_t readSysfs(const char *path, char *buffer, std::size_t size)
    {
        const int fd = ::open(path, O_RDONLY | O_CLOEXEC);
        if (fd < 0)
        {
            return -1;
        }

        const ssize_t length = ::read(fd, buffer, size);
        ::close(fd);
        return length;
    }

    QString ioError(const char *path, int error)
    {
        return QStringLiteral("%1: %2")
            .arg(QString::fromLocal8Bit(path),
                 QString::fromLocal8Bit(std::strerror(error)));
    }
}

WmiMode readWmiMode(const char *path)
{
    WmiMode mode;

    char buffer[8];
    const ssize_t length = readSysfs(path, buffer, sizeof(buffer));
    if ((length == 1 || (length == 2 && buffer[1] == '\n')) &&
        (buffer[0] == '0' || buffer[0] == '1'))
    {
        mode.available = true;
        mode.enabled = buffer[0] == '1';
    }

    return mode;
}

WmiTemperature readWmiTemperature()
{
    WmiTemperature temperature;

    char buffer[32];
    const ssize_t length = readSysfs(temperaturePath, buffer, sizeof(buffer));
    if (length <= 0)
    {
        return temperature;
    }

    std::int64_t millidegrees = 0;
    const auto parsed = std::from_chars(buffer, buffer + length, millidegrees);
    if (parsed.ec != std::errc())
    {
        return temperature;
    }

    temperature.available = true;
    temperature.celsius = static_cast<double>(millidegrees) / 1000.0;
    return temperature;
}

bool writeWmiMode(const char *path, bool enabled, QString *error)
{
    const char value = enabled ? '1' : '0';

    const int fd = ::open(path, O_WRONLY | O_CLOEXEC);
    if (fd < 0)
    {
        if (error != nullptr)
        {
            *error = ioError(path, errno);
        }
        return false;
    }

    const ssize_t written = ::write(fd, &value, 1);
    const int writeError = errno;
    ::close(fd);

    if (written != 1)
    {
        if (error != nullptr)
        {
            *error = ioError(path, writeError);
        }
        return false;
    }

    return true;
}
