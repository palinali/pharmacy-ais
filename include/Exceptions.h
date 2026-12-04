#pragma once
#ifndef PHARMACY_EXCEPTIONS_H
#define PHARMACY_EXCEPTIONS_H

#include <exception>
#include <string>

namespace Exceptions {

    // Базовый класс исключений системы аптеки
    class PharmacyException : public std::exception {
    protected:
        std::string message_;

    public:
        explicit PharmacyException(std::string message);
        virtual ~PharmacyException() noexcept override = default;

        const char* what() const noexcept override;
    };

    // Исключение при ошибках работы с файлами БД и отчётов
    class FileAccessException : public PharmacyException {
    public:
        explicit FileAccessException(const std::string& filePath, const std::string& details = "");
    };

    // Исключение при ошибке валидации данных (цена, дата и т.д.)
    class ValidationException : public PharmacyException {
    public:
        explicit ValidationException(const std::string& fieldOrContext, const std::string& details);
    };

    // Исключение при нехватке лекарства на складе или просрочке
    class OutOfStockException : public PharmacyException {
    public:
        OutOfStockException(const std::string& medicineName, int requested, int available);
        explicit OutOfStockException(const std::string& details);
    };

    // Исключение при ошибке входа или нехватке прав доступа
    class AuthException : public PharmacyException {
    public:
        explicit AuthException(const std::string& details);
    };

}

#endif