#pragma once
#include <memory>
#include <utility>
#include <vector>
// Colecao dona dos itens: feita com um vector, mas nao e um vector.
template <typename T>
class Colecao : private std::vector<std::unique_ptr<T>> {
    using Base = std::vector<std::unique_ptr<T>>;
public:
    using Base::begin;
    using Base::end;
    using Base::size;
    Colecao& operator+=(std::unique_ptr<T> item) {
        this->push_back(std::move(item));
        return *this;
    }
};
