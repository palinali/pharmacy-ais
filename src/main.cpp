#include "ConsoleUtils.h"
#include "Exceptions.h"
#include "FileManager.h"
#include "Menu.h"
#include <iostream>

int main() {
    Utils::ConsoleUtils::initConsoleUTF8();

    try {
        PharmacySystem::FileManager::getInstance().logEvent(
            PharmacySystem::LogLevel::INFO, "=== Запуск приложения АИС Аптеки ===");

        PharmacySystem::Menu appMenu;
        appMenu.initialize();

        appMenu.run();

        PharmacySystem::FileManager::getInstance().logEvent(
            PharmacySystem::LogLevel::INFO, "=== Штатное завершение приложения АИС Аптеки ===");
        return 0;

    }
    catch (const Exceptions::PharmacyException& ex) {
        std::cerr << "\n[КРИТИЧЕСКАЯ ОШИБКА ПРИКЛАДНОГО УРОВНЯ]\n"
            << ex.what() << "\n";
        PharmacySystem::FileManager::getInstance().logEvent(
            PharmacySystem::LogLevel::ERROR_LEVEL, std::string("Критическое исключение: ") + ex.what());
        return 1;

    }
    catch (const std::exception& ex) {
        std::cerr << "\n[НЕПРЕДВИДЕННАЯ СИСТЕМНАЯ ОШИБКА]\n"
            << ex.what() << "\n";
        PharmacySystem::FileManager::getInstance().logEvent(
            PharmacySystem::LogLevel::ERROR_LEVEL, std::string("Системное исключение std::exception: ") + ex.what());
        return 2;

    }
    catch (...) {
        std::cerr << "\n[ФАТАЛЬНАЯ ОШИБКА] Произошло неизвестное исключение.\n";
        PharmacySystem::FileManager::getInstance().logEvent(
            PharmacySystem::LogLevel::ERROR_LEVEL, "Неизвестное исключение (...) в main().");
        return 3;
    }
}