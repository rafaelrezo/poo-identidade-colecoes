#pragma once
#include "colecoes.hpp"
#include <algorithm>
#include <cstddef>
#include <vector>

// Histórico de UM sensor. Repetições são ocorrências, não duplicatas de cadastro.
class Historico {
    std::vector<Medicao> leituras_;
public:
    void registrar(const Medicao& leitura) { leituras_.push_back(leitura); }
    std::size_t quantidade() const { return leituras_.size(); }
    std::vector<Medicao> ultimas(std::size_t limite) const {
        // Etapa 02: devolver até limite leituras, na ordem de chegada.
        // Consulta sem remoção: o histórico original deve permanecer intacto.
        // min evita passar do início quando limite > quantidade; limite 0 dá n = 0.
        const std::size_t n = std::min(limite, leituras_.size());
        const auto inicio = leituras_.end() - static_cast<std::ptrdiff_t>(n);
        // O construtor copia os registros: alterar o retorno não afeta leituras_.
        return std::vector<Medicao>(inicio, leituras_.end());
    }
};
