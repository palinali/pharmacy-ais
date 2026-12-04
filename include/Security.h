#pragma once
#ifndef PHARMACY_SECURITY_H
#define PHARMACY_SECURITY_H

#include <cstddef>
#include <cstdint>
#include <string>

namespace Security {

    // Дин. буфер с ручным управлением памятью
    class CryptoBuffer {
    private:
        uint8_t* data_;
        size_t size_;

    public:
        explicit CryptoBuffer(size_t size = 0);
        explicit CryptoBuffer(const std::string& text);

        ~CryptoBuffer();

        CryptoBuffer(const CryptoBuffer& other);

        CryptoBuffer& operator=(const CryptoBuffer& other);

        CryptoBuffer(CryptoBuffer&& other) noexcept;

        CryptoBuffer& operator=(CryptoBuffer&& other) noexcept;

        void applyXorWithRotation(uint8_t baseKey);
        std::string toHexString() const;

        inline size_t size() const noexcept { return size_; }
        inline const uint8_t* rawData() const noexcept { return data_; }
    };

    // Сервис хеширования паролей и генерации соли
    class PasswordHasher {
    public:
        static std::string generateSalt(size_t length = 16);
        static std::string hashPassword(const std::string& password, const std::string& salt);
        static bool verifyPassword(const std::string& password,
            const std::string& salt,
            const std::string& expectedHash);
    };

} 

#endif