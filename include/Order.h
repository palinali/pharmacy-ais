#pragma once
#ifndef PHARMACY_ORDER_H
#define PHARMACY_ORDER_H

#include "Medicine.h"
#include <iostream>
#include <memory>
#include <string>
#include <vector>

namespace PharmacySystem {

    // Позиция в чеке / заказе покупателя
    struct OrderItem {
        int medicineId;
        std::string medicineName;
        std::string categoryName;
        int quantity;
        double unitBasePrice;
        double lineTotalPrice;
        bool requiresRx;
    };

    // Класс заказа на отпуск лекарств
    class Order {
    private:
        int orderId_;
        std::string timestamp_;
        std::string pharmacistUsername_;
        std::string prescriptionDetails_; 
        std::vector<OrderItem> items_;
        double totalAmount_;
        bool isFinalized_;

        static int nextOrderId_;
        static double totalAccumulatedRevenue_;

    public:
        explicit Order(std::string pharmacistUsername = "system");

        Order(int orderId,
            std::string timestamp,
            std::string pharmacistUsername,
            std::string prescriptionDetails,
            double totalAmount,
            std::vector<OrderItem> items);

        void addMedicineItem(const std::shared_ptr<Medicine>& medicine, int quantity);

        Order& operator+=(const OrderItem& item);

        bool hasPrescriptionItems() const noexcept;

        void setPrescriptionDetails(const std::string& details);

        void finalizeOrder(std::vector<std::shared_ptr<Medicine>>& catalog);

        std::string generateReceiptText() const;

        bool exportReceiptToTxt(const std::string& filePath) const;

        inline int getOrderId() const noexcept { return orderId_; }
        inline const std::string& getTimestamp() const noexcept { return timestamp_; }
        inline const std::string& getPharmacistUsername() const noexcept { return pharmacistUsername_; }
        inline const std::string& getPrescriptionDetails() const noexcept { return prescriptionDetails_; }
        inline const std::vector<OrderItem>& getItems() const noexcept { return items_; }
        inline double getTotalAmount() const noexcept { return totalAmount_; }
        inline bool isFinalized() const noexcept { return isFinalized_; }
        inline bool isEmpty() const noexcept { return items_.empty(); }

        static void syncNextOrderId(int maxExistingId) noexcept;
        static void addToTotalRevenue(double amount) noexcept;
        static void resetTotalRevenue() noexcept;
        static double getTotalAccumulatedRevenue() noexcept;

        std::string serialize() const;
        static Order deserialize(const std::string& line);

        friend std::ostream& operator<<(std::ostream& os, const Order& order);
    };

}

#endif