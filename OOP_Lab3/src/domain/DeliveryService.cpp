#include "domain/DeliveryService.h"
#include <cmath>
#include <algorithm>

DeliveryService::DeliveryService(std::shared_ptr<IRepository> repo) : repo_(repo) {
    updateNextIds();
}

void DeliveryService::updateNextIds() {
    for (const auto& c : repo_->getAllClients()) nextClientId_ = std::max(nextClientId_, c.id + 1);
    for (const auto& p : repo_->getAllParcels()) nextParcelId_ = std::max(nextParcelId_, p.id + 1);
    for (const auto& o : repo_->getAllOrders()) nextOrderId_ = std::max(nextOrderId_, o.id + 1);
}

Client DeliveryService::createClient(const std::string& firstName, const std::string& lastName) {
    if (firstName.empty() || lastName.empty()) {
        throw BadRequestException("Имя и отчество не могут быть пустыми");
    }
    Client c(nextClientId_++, firstName, lastName);
    repo_->addClient(c);
    repo_->save();
    return c;
}

Client DeliveryService::updateClient(int id, const std::string& firstName, const std::string& lastName) {
    auto opt = repo_->getClient(id);
    if (!opt) throw NotFoundException("Клиент не найден");
    if (firstName.empty() || lastName.empty()) {
        throw BadRequestException("Имя и отчество не могут быть пустыми");
    }
    Client c = *opt;
    c.firstName = firstName;
    c.lastName = lastName;
    repo_->updateClient(c);
    repo_->save();
    return c;
}

void DeliveryService::deleteClient(int id) {
    auto opt = repo_->getClient(id);
    if (!opt) throw NotFoundException("Клиент не найден");

    for (const auto& p : repo_->getAllParcels()) {
        if (p.clientId == id) {
            throw ConflictException("Нельзя удалить клиента, у которого есть посылки");
        }
    }
    repo_->deleteClient(id);
    repo_->save();
}

std::optional<Client> DeliveryService::getClient(int id) const {
    return repo_->getClient(id);
}

std::vector<Client> DeliveryService::getAllClients() const {
    return repo_->getAllClients();
}


Parcel DeliveryService::createParcel(int clientId, double weightGrams, double declaredValue) {
    if (!repo_->getClient(clientId)) throw NotFoundException("Клиент не найден");
    if (weightGrams <= 0.0) throw BadRequestException("Масса должна быть больше нуля");
    if (declaredValue < 0.0) throw BadRequestException("Объявленная стоимость не может быть отрицательной");

    Parcel p(nextParcelId_++, clientId, weightGrams, declaredValue);
    repo_->addParcel(p);
    repo_->save();
    return p;
}

Parcel DeliveryService::updateParcel(int id, double weightGrams, double declaredValue) {
    auto opt = repo_->getParcel(id);
    if (!opt) throw NotFoundException("Посылка не найдена");

    bool hasOrders = false;
    for (const auto& o : repo_->getAllOrders()) {
        if (o.parcelId == id) { hasOrders = true; break; }
    }
    if (hasOrders) {
        throw ConflictException("Нельзя изменить массу или стоимость посылки после оформления заказа");
    }

    if (weightGrams <= 0.0) throw BadRequestException("Масса должна быть больше нуля");
    if (declaredValue < 0.0) throw BadRequestException("Объявленная стоимость не может быть отрицательной");

    Parcel p = *opt;
    p.weightGrams = weightGrams;
    p.declaredValue = declaredValue;
    repo_->updateParcel(p);
    repo_->save();
    return p;
}

void DeliveryService::deleteParcel(int id) {
    auto opt = repo_->getParcel(id);
    if (!opt) throw NotFoundException("Посылка не найдена");

    for (const auto& o : repo_->getAllOrders()) {
        if (o.parcelId == id) {
            throw ConflictException("Нельзя удалить посылку, на которую есть заказы");
        }
    }
    repo_->deleteParcel(id);
    repo_->save();
}

std::optional<Parcel> DeliveryService::getParcel(int id) const {
    return repo_->getParcel(id);
}

std::vector<Parcel> DeliveryService::getAllParcels() const {
    return repo_->getAllParcels();
}


int DeliveryService::calculateCost(double weightGrams) const {
    // C1 = 3, C2 = 3
    double kg = weightGrams / 1000.0;
    int startedKg = static_cast<int>(std::ceil(kg));
    return 3 + 3 * startedKg;
}

Order DeliveryService::createOrder(int parcelId, const std::string& address) {
    auto parcelOpt = repo_->getParcel(parcelId);
    if (!parcelOpt) throw NotFoundException("Посылка не найдена");
    if (address.empty()) throw BadRequestException("Адрес не может быть пустым");

    for (const auto& o : repo_->getAllOrders()) {
        if (o.parcelId == parcelId && !o.isCancelled()) {
            throw ConflictException("На эту посылку уже есть действующий заказ");
        }
    }

    int cost = calculateCost(parcelOpt->weightGrams);
    Order order(nextOrderId_++, parcelId, address, cost);

    repo_->addOrder(order);
    repo_->save();
    return order;
}

void DeliveryService::cancelOrder(int id) {
    auto opt = repo_->getOrder(id);
    if (!opt) throw NotFoundException("Заказ не найден");

    if (opt->isCancelled()) {
        throw ConflictException("Заказ уже был отменен ранее");
    }

    Order o = *opt;
    o.cancel();
    repo_->updateOrder(o);
    repo_->save();
}

std::optional<Order> DeliveryService::getOrder(int id) const {
    return repo_->getOrder(id);
}

std::vector<Order> DeliveryService::getAllOrders() const {
    return repo_->getAllOrders();
}