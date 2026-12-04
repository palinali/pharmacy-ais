#pragma once
#ifndef PHARMACY_USER_H
#define PHARMACY_USER_H

#include <iostream>
#include <string>

namespace PharmacySystem {

    //Роли пользователей в системе
    enum class UserRole {
        ADMIN = 1, 
        PHARMACIST = 2
    };

    // Класс пользователя (логин, соль, хеш пароля и роль)
    class User {
    private:
        std::string username_;
        std::string passwordHash_;
        std::string salt_;
        UserRole role_;

    public:
        User();
        User(std::string username, std::string passwordHash, std::string salt, UserRole role);

        // Метод создания нового пользователя с автоматической генерацией соли и хешированием
        static User createWithPlainPassword(const std::string& username,
            const std::string& plainPassword,
            UserRole role);

        bool verifyPassword(const std::string& plainPassword) const;
        void changePassword(const std::string& newPlainPassword);

        inline const std::string& getUsername() const noexcept { return username_; }
        inline const std::string& getPasswordHash() const noexcept { return passwordHash_; }
        inline const std::string& getSalt() const noexcept { return salt_; }
        inline UserRole getRole() const noexcept { return role_; }
        inline void setRole(UserRole newRole) noexcept { role_ = newRole; }

        std::string getRoleDisplayName() const;
        static std::string roleToString(UserRole role);
        static UserRole stringToRole(const std::string& str);

        bool operator==(const User& other) const;

        friend std::ostream& operator<<(std::ostream& os, const User& user);
        friend std::istream& operator>>(std::istream& is, User& user);
    };

}

#endif