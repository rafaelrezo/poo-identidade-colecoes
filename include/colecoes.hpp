#pragma once
#include "identidade.hpp"
#include <map>
#include <set>

struct Medicao {
    double valor;
    std::string unidade;
};

// Fornecido: T varia o item, preservando a chave e o contrato do catálogo.
template<typename T>
class Catalogo {
    std::map<IdSensor, T> itens_;
public:
    bool inserir(const IdSensor& id, const T& item) {
        // Etapa 01: inserir somente quando a chave ainda não existir.
        // emplace não sobrescreve; o second do par indica se houve nova entrada.
        return itens_.emplace(id, item).second;
    }
    const T* buscar(const IdSensor& id) const {
        // Etapa 01: localizar sem criar entrada; nullptr indica ausência.
        // find não cria chave (ao contrário de operator[]); it->second é o item.
        auto it = itens_.find(id);
        if (it == itens_.end()) return nullptr;
        return &it->second;
    }
    bool remover(const IdSensor& id) {
        // Etapa 02: true somente quando uma entrada for removida.
        // erase(chave) devolve quantas entradas apagou: 0 (ausente) ou 1 no map.
        return itens_.erase(id) == 1;
    }
    std::size_t quantidade() const { return itens_.size(); }
    std::set<IdSensor> ids() const {
        std::set<IdSensor> resultado;
        for (const auto& entrada : itens_) resultado.insert(entrada.first);
        return resultado;
    }
};
