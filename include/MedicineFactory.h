#pragma once
#ifndef PHARMACY_MEDICINE_FACTORY_H
#define PHARMACY_MEDICINE_FACTORY_H

#include "DerivedMedicines.h"
#include <memory>
#include <string>

namespace PharmacySystem {

    // Паттерн Factory Method для создания объектов лекарств разных категорий (OTC, Rx, ПКУ)
    class MedicineFactory {
    public:
        // Создание объекта лекарства нужного подкласса по типу
        static std::shared_ptr<Medicine> createMedicine(MedicineType type,
            int id,
            const std::string& name,
            const std::string& activeIngredient,
            const std::string& manufacturer,
            double price,
            int stockQuantity,
            const std::string& expiryDate,
            const std::string& extraParam1 = "",
            double extraParam2 = 5.0);

        // Восстанавливает объект препарата из строки текстовой БД
        static std::shared_ptr<Medicine> createFromSerializedString(const std::string& serializedLine);
    };

}

#endif