#pragma once
#include "domain/IRepository.h"
#include <memory>
#include <stdexcept>

class NotFoundException : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class ConflictException : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class BadRequestException : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};


class DeliveryService {
private:
    std::shared_ptr<IRepository> repo_;
    int nextClientId_ = 1;
    int nextParcelId_ = 1;
    int nextOrderId_ = 1;

    void updateNextIds();

public:
    explicit DeliveryService(std::shared_ptr<IRepository> repo);

    Client createClient(const std::string& firstName, const std::string& lastName);
    Client updateClient(int id, const std::string& firstName, const std::string& lastName);
    void deleteClient(int id);
    std::optional<Client> getClient(int id) const;
    std::vector<Client> getAllClients() const;

    Parcel createParcel(int clientId, double weightGrams, double declaredValue);
    Parcel updateParcel(int id, double weightGrams, double declaredValue);
    void deleteParcel(int id);
    std::optional<Parcel> getParcel(int id) const;
    std::vector<Parcel> getAllParcels() const;

    Order createOrder(int parcelId, const std::string& address);
    void cancelOrder(int id);
    std::optional<Order> getOrder(int id) const;
    std::vector<Order> getAllOrders() const;

    int calculateCost(double weightGrams) const;
};