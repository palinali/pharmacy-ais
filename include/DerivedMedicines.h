#pragma once
#ifndef PHARMACY_DERIVED_MEDICINES_H
#define PHARMACY_DERIVED_MEDICINES_H

#include "Medicine.h"
#include <string>

namespace PharmacySystem {
    // Класс безрецептурного лекарства (3 уровень иерархии)
    class OTCMedicine : public Medicine {
    private:
        std::string pharmacologicalGroup_;

    public:
        OTCMedicine(int id,
            std::string name,
            std::string activeIngredient,
            std::string manufacturer,
            double price,
            int stockQuantity,
            std::string expiryDate,
            std::string pharmacologicalGroup = "Общая терапия");

        ~OTCMedicine() noexcept override = default;

        inline const std::string& getPharmacologicalGroup() const noexcept { return pharmacologicalGroup_; }
        void setPharmacologicalGroup(const std::string& group);

        MedicineType getType() const noexcept override { return MedicineType::OTC; }
        bool requiresPrescription() const noexcept override { return false; }
        std::string getCategoryName() const override;
        std::string getDispenseRule() const override;
        std::string serialize() const override;
        void printDetails(std::ostream& os) const override;
    };

    // Класс рецептурного лекарства (3 уровень иерархии)
    class PrescriptionMedicine : public Medicine {
    private:
        std::string prescriptionFormType_;

    public:
        PrescriptionMedicine(int id,
            std::string name,
            std::string activeIngredient,
            std::string manufacturer,
            double price,
            int stockQuantity,
            std::string expiryDate,
            std::string prescriptionFormType = "Бланк формы 1 (РБ)");

        ~PrescriptionMedicine() noexcept override = default;

        inline const std::string& getPrescriptionFormType() const noexcept { return prescriptionFormType_; }
        void setPrescriptionFormType(const std::string& formType);

        MedicineType getType() const noexcept override { return MedicineType::PRESCRIPTION; }
        bool requiresPrescription() const noexcept override { return true; }
        std::string getCategoryName() const override;
        std::string getDispenseRule() const override;
        std::string serialize() const override;
        void printDetails(std::ostream& os) const override;
    };

    // Класс препарата ПКУ (3 уровень иерархии)
    class NarcoticControlMedicine : public Medicine {
    private:
        std::string registryLicenseCode_; 
        double specialHandlingFeePercent_; 

    public:
        NarcoticControlMedicine(int id,
            std::string name,
            std::string activeIngredient,
            std::string manufacturer,
            double price,
            int stockQuantity,
            std::string expiryDate,
            std::string registryLicenseCode = "Бланк формы 3 (ПКУ РБ)",
            double specialHandlingFeePercent = 5.0);

        ~NarcoticControlMedicine() noexcept override = default;

        inline const std::string& getRegistryLicenseCode() const noexcept { return registryLicenseCode_; }
        inline double getSpecialHandlingFeePercent() const noexcept { return specialHandlingFeePercent_; }
        void setRegistryLicenseCode(const std::string& code);
        void setSpecialHandlingFeePercent(double percent);

        double calculateFinalPrice(int quantity) const override;

        MedicineType getType() const noexcept override { return MedicineType::NARCOTIC_PKU; }
        bool requiresPrescription() const noexcept override { return true; }
        std::string getCategoryName() const override;
        std::string getDispenseRule() const override;
        std::string serialize() const override;
        void printDetails(std::ostream& os) const override;
    };

}

#endif