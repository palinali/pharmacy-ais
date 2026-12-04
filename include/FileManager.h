#pragma once
#ifndef PHARMACY_FILE_MANAGER_H
#define PHARMACY_FILE_MANAGER_H

#include "Medicine.h"
#include "Order.h"
#include "User.h"
#include <fstream>
#include <memory>
#include <string>
#include <vector>

namespace PharmacySystem {

    // Уровни логирования системных событий
    enum class LogLevel {
        INFO,
        WARNING,
        ERROR_LEVEL,
        AUDIT
    };

    // Паттерн Singleton (файловая БД, бэкапы, отчёты и аудит)
    class FileManager {
    private:
        std::string dataDirectory_;
        std::string medicinesFilePath_;
        std::string usersFilePath_;
        std::string ordersFilePath_;
        std::string logFilePath_;
        std::string binaryBackupPath_;

        FileManager();
        ~FileManager() = default;

        FileManager(const FileManager&) = delete;
        FileManager& operator=(const FileManager&) = delete;
        FileManager(FileManager&&) = delete;
        FileManager& operator=(FileManager&&) = delete;

        void ensureDirectoryExists() const;

    public:
        static FileManager& getInstance();

        void logEvent(LogLevel level, const std::string& message);

        std::vector<User> loadUsers();
        void saveUsers(const std::vector<User>& users);

        std::vector<std::shared_ptr<Medicine>> loadMedicines();
        void saveMedicines(const std::vector<std::shared_ptr<Medicine>>& medicines);

        std::vector<Order> loadOrders();
        void saveOrders(const std::vector<Order>& orders);

        void saveCatalogBinaryBackup(const std::vector<std::shared_ptr<Medicine>>& medicines);
        std::vector<std::shared_ptr<Medicine>> loadCatalogBinaryBackup();

        void saveTextReport(const std::string& fileName, const std::string& reportContent);

        inline const std::string& getDataDirectory() const noexcept { return dataDirectory_; }
    };

}

#endif