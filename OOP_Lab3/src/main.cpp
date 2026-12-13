#include <iostream>
#include <string>
#include <thread>
#include <filesystem>
#include <boost/asio.hpp>
#include "common/Logger.h"
#include "domain/DeliveryService.h"
#include "domain/JsonFileRepository.h"
#include "http/HttpServer.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

void runAllTests();

int main(int argc, char* argv[]) {

    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    if (argc > 1 && std::string(argv[1]) == "--test") {
        runAllTests();
        return 0;
    }

    Logger::instance().init("server.log");
    Logger::instance().log("[START] Инициализация сервера...");

    std::filesystem::create_directories("data");

    auto repo = std::make_shared<JsonFileRepository>("data/state.json");
    DeliveryService service(repo);

    try {
        boost::asio::io_context ioc;
        HttpServer server(ioc, 8080, service);
        server.start();

        std::cout << "Сервер запущен на http://localhost:8080\n";
        std::cout << "Для остановки нажмите Ctrl+C\n";

        ioc.run();
    }
    catch (const std::exception& e) {
        Logger::instance().log("[FATAL] " + std::string(e.what()));
        std::cerr << "Ошибка: " << e.what() << "\n";
    }

    return 0;
}