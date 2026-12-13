#include "domain/InMemoryRepository.h"

void InMemoryRepository::addClient(const Client& client) { clients_[client.id] = client; }
void InMemoryRepository::updateClient(const Client& client) { clients_[client.id] = client; }
void InMemoryRepository::deleteClient(int id) { clients_.erase(id); }
std::optional<Client> InMemoryRepository::getClient(int id) const {
    auto it = clients_.find(id);
    if (it != clients_.end()) return it->second;
    return std::nullopt;
}
std::vector<Client> InMemoryRepository::getAllClients() const {
    std::vector<Client> res;
    for (const auto& [id, c] : clients_) res.push_back(c);
    return res;
}

void InMemoryRepository::addParcel(const Parcel& parcel) { parcels_[parcel.id] = parcel; }
void InMemoryRepository::updateParcel(const Parcel& parcel) { parcels_[parcel.id] = parcel; }
void InMemoryRepository::deleteParcel(int id) { parcels_.erase(id); }
std::optional<Parcel> InMemoryRepository::getParcel(int id) const {
    auto it = parcels_.find(id);
    if (it != parcels_.end()) return it->second;
    return std::nullopt;
}
std::vector<Parcel> InMemoryRepository::getAllParcels() const {
    std::vector<Parcel> res;
    for (const auto& [id, p] : parcels_) res.push_back(p);
    return res;
}

void InMemoryRepository::addOrder(const Order& order) { orders_[order.id] = order; }
void InMemoryRepository::updateOrder(const Order& order) { orders_[order.id] = order; }
std::optional<Order> InMemoryRepository::getOrder(int id) const {
    auto it = orders_.find(id);
    if (it != orders_.end()) return it->second;
    return std::nullopt;
}
std::vector<Order> InMemoryRepository::getAllOrders() const {
    std::vector<Order> res;
    for (const auto& [id, o] : orders_) res.push_back(o);
    return res;
}