#pragma once
#ifndef PHARMACY_MENU_H
#define PHARMACY_MENU_H

#include "Medicine.h"
#include "Order.h"
#include "Repository.h"
#include "User.h"
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace PharmacySystem {

    // Главный контроллер интерфейса и логики аптеки
    class Menu {
    private:
        Storage::Repository<std::shared_ptr<Medicine>> catalog_;
        Storage::Repository<User> users_;
        Storage::Repository<Order> orders_;
        std::optional<User> currentUser_;

        void seedDefaultUsersIfEmpty();
        void seedDefaultCatalogIfEmpty();
        void persistAllData();

        void requireAdminAccess() const;

        void runAdminMenu();
        void runPharmacistMenu();

        void printMedicinesTable(const std::vector<std::shared_ptr<Medicine>>& list,
            const std::string& tableTitle) const;
        void viewAllMedicines() const;

        void addMedicineInteractive();
        void editMedicineInteractive();
        void deleteMedicineInteractive();
        void restockMedicineInteractive();

        std::vector<std::shared_ptr<Medicine>> searchMedicines(const std::string& query) const;
        std::vector<std::shared_ptr<Medicine>> searchMedicines(double minPrice, double maxPrice) const;
        void handleSearchMenu() const;
        void handleSortMenu();
        void handleFilterMenu() const;

        void createOrderInteractive();
        void viewOrderHistory() const;

        void manageUsersMenu();
        void viewUsersList() const;
        void registerNewUserInteractive();
        void changeUserPasswordInteractive();
        void deleteUserInteractive();

        void generateSummaryReportInteractive() const;
        void manageBackupMenu();

    public:
        Menu();
        ~Menu() = default;

        void initialize();

        void run();
    };

}

#endif