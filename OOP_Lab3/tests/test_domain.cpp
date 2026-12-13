#include "TestFramework.h"
#include "domain/DeliveryService.h"
#include "domain/InMemoryRepository.h"
#include <memory>

void runAllTests() {
    std::cout << "ЗАПУСК ТЕСТОВ\n";

    TestRunner::run("Create Client Success", []() {
        auto repo = std::make_shared<InMemoryRepository>();
        DeliveryService service(repo);

        Client c = service.createClient("Иван", "Иванович");
        ASSERT_EQ(c.id, 1);
        ASSERT_EQ(c.firstName, "Иван");
        ASSERT_EQ(service.getAllClients().size(), 1);
        });

    TestRunner::run("Cannot delete client with parcels", []() {
        auto repo = std::make_shared<InMemoryRepository>();
        DeliveryService service(repo);

        Client c = service.createClient("Петр", "Петрович");
        service.createParcel(c.id, 1000.0, 500.0);

        ASSERT_THROW(service.deleteClient(c.id), ConflictException);
        });

    TestRunner::run("Cannot update parcel weight after order", []() {
        auto repo = std::make_shared<InMemoryRepository>();
        DeliveryService service(repo);

        Client c = service.createClient("Анна", "Сергеевна");
        Parcel p = service.createParcel(c.id, 1000.0, 1000.0);
        service.createOrder(p.id, "ул. Ленина, д. 1");

        ASSERT_THROW(service.updateParcel(p.id, 2000.0, 1000.0), ConflictException);
        });

    TestRunner::run("Calculate delivery cost correctly", []() {
        auto repo = std::make_shared<InMemoryRepository>();
        DeliveryService service(repo);

        ASSERT_EQ(service.calculateCost(500.0), 6);   // 1 кг:3+3*1 =6
        ASSERT_EQ(service.calculateCost(1200.0), 9);  // 2 кг:3+3*2=9
        ASSERT_EQ(service.calculateCost(2000.0), 9);  // ровно2 кг:3+3*2=9
        ASSERT_EQ(service.calculateCost(2001.0), 12); // 3 кг:3+3*3=12
        });

    TestRunner::run("Cannot create two active orders for one parcel", []() {
        auto repo = std::make_shared<InMemoryRepository>();
        DeliveryService service(repo);

        Client c = service.createClient("Мария", "Ивановна");
        Parcel p = service.createParcel(c.id, 500.0, 500.0);

        service.createOrder(p.id, "ул. Пушкина, д. 2");

        ASSERT_THROW(service.createOrder(p.id, "ул. Гоголя, д. 3"), ConflictException);
        });

    TestRunner::run("Cancel order and create new one", []() {
        auto repo = std::make_shared<InMemoryRepository>();
        DeliveryService service(repo);

        Client c = service.createClient("Олег", "Олегович");
        Parcel p = service.createParcel(c.id, 1000.0, 1000.0);

        Order o1 = service.createOrder(p.id, "ул. Мира, д. 4");
        service.cancelOrder(o1.id);

        ASSERT_THROW(service.cancelOrder(o1.id), ConflictException);

        Order o2 = service.createOrder(p.id, "ул. Мира, д. 4");
        ASSERT_EQ(o2.status, OrderStatus::Created);
        });

    std::cout << "ТЕСТЫ ЗАВЕРШЕНЫ\n";
}