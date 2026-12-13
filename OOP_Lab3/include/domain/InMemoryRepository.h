#pragma once
#include "domain/IRepository.h"
#include <map>

class InMemoryRepository : public IRepository {
private:
    std::map<int, Client> clients_;
    std::map<int, Parcel> parcels_;
    std::map<int, Order> orders_;

public:
    void addClient(const Client& client) override;
    void updateClient(const Client& client) override;
    void deleteClient(int id) override;
    std::optional<Client> getClient(int id) const override;
    std::vector<Client> getAllClients() const override;

    void addParcel(const Parcel& parcel) override;
    void updateParcel(const Parcel& parcel) override;
    void deleteParcel(int id) override;
    std::optional<Parcel> getParcel(int id) const override;
    std::vector<Parcel> getAllParcels() const override;

    void addOrder(const Order& order) override;
    void updateOrder(const Order& order) override;
    std::optional<Order> getOrder(int id) const override;
    std::vector<Order> getAllOrders() const override;

    void save() override {} 
};