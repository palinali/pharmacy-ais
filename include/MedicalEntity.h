#pragma once
#ifndef PHARMACY_MEDICAL_ENTITY_H
#define PHARMACY_MEDICAL_ENTITY_H

#include <iostream>
#include <string>

namespace PharmacySystem {
    // Абстрактный базовый класс для сущностей каталога (1 уровень иерархии)
    class MedicalEntity {
    protected:
        int id_;
        std::string name_;

        static int nextId_;
        static int activeObjectCount_;

    public:
        MedicalEntity(int id, std::string name);
        virtual ~MedicalEntity() noexcept;

        inline int getId() const noexcept { return id_; }
        inline const std::string& getName() const noexcept { return name_; }
        void setName(const std::string& name);

        static int generateNextId() noexcept;
        static void syncNextId(int maxExistingId) noexcept;
        static int getActiveObjectCount() noexcept;

        virtual std::string getCategoryName() const = 0;
        virtual std::string getDispenseRule() const = 0;
        virtual std::string serialize() const = 0;
        virtual void printDetails(std::ostream& os) const = 0;
        virtual void printTableRow(std::ostream& os) const = 0;
    };

}

#endif