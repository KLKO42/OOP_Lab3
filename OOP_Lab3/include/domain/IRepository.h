#pragma once
#include "domain/Client.h"
#include "domain/Parcel.h"
#include "domain/Order.h"
#include <vector>
#include <optional>

class IRepository {
public:
    virtual ~IRepository() = default;

    virtual void addClient(const Client& client) = 0;
    virtual void updateClient(const Client& client) = 0;
    virtual void deleteClient(int id) = 0;
    virtual std::optional<Client> getClient(int id) const = 0;
    virtual std::vector<Client> getAllClients() const = 0;

    virtual void addParcel(const Parcel& parcel) = 0;
    virtual void updateParcel(const Parcel& parcel) = 0;
    virtual void deleteParcel(int id) = 0;
    virtual std::optional<Parcel> getParcel(int id) const = 0;
    virtual std::vector<Parcel> getAllParcels() const = 0;

    virtual void addOrder(const Order& order) = 0;
    virtual void updateOrder(const Order& order) = 0;
    virtual std::optional<Order> getOrder(int id) const = 0;
    virtual std::vector<Order> getAllOrders() const = 0;

    virtual void save() = 0;
};