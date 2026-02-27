#pragma once

#include <exception>

class FileLoadException : public std::exception
{
private:
    std::string msg;

public:
    FileLoadException(const std::string& message = "") : msg(message)
    {
    }

    const char * what() const throw()
    {
        return msg.c_str();
    }
};

class InvalidDataException : public std::exception
{
private:
    std::string msg;

public:
    InvalidDataException(const std::string& message = "") : msg(message)
    {
    }

    const char * what() const throw()
    {
        return msg.c_str();
    }
};

class ApplicationException : public std::exception
{
private:
    std::string msg;

public:
    ApplicationException(const std::string& message = "") : msg(message)
    {
    }

    const char * what() const throw()
    {
        return msg.c_str();
    }
};

class InvalidOperationException : public std::exception
{
private:
    std::string msg;

public:
    InvalidOperationException(const std::string& message = "") : msg(message)
    {
    }

    const char * what() const throw()
    {
        return msg.c_str();
    }
};

class ObjectDisposedException : public std::exception
{
private:
    std::string msg;

public:
    ObjectDisposedException(const std::string& message = "") : msg(message)
    {
    }

    const char * what() const throw()
    {
        return msg.c_str();
    }
};

class OperationCanceledException : public std::exception
{
private:
    std::string msg;

public:
    OperationCanceledException(const std::string& message = "") : msg(message)
    {
    }

    const char * what() const throw()
    {
        return msg.c_str();
    }
};

class FormatException : public std::exception
{
private:
    std::string msg;

public:
    FormatException(const std::string& message = "") : msg(message)
    {
    }

    const char * what() const throw()
    {
        return msg.c_str();
    }
};

class NotImplementedException : public std::exception
{
private:
    std::string msg;

public:
    NotImplementedException(const std::string& message = "") : msg(message)
    {
    }

    const char * what() const throw()
    {
        return msg.c_str();
    }
};

class SocketException : public std::exception
{
private:
    std::string msg;

public:
    SocketException(const std::string& message = "") : msg(message)
    {
    }

    const char * what() const throw()
    {
        return msg.c_str();
    }
};

class InvalidCastException : public std::exception
{
private:
    std::string msg;

public:
    InvalidCastException(const std::string& message = "") : msg(message)
    {
    }

    const char * what() const throw()
    {
        return msg.c_str();
    }
};

class IOException : public std::exception
{
private:
    std::string msg;

public:
    IOException(const std::string& message = "") : msg(message)
    {
    }

    const char * what() const throw()
    {
        return msg.c_str();
    }
};

class NotSupportedException : public std::exception
{
private:
    std::string msg;

public:
    NotSupportedException(const std::string& message = "") : msg(message)
    {
    }

    const char * what() const throw()
    {
        return msg.c_str();
    }
};
