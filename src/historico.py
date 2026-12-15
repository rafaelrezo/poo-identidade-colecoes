from colecoes import Medicao


class Historico:
    """Histórico de um sensor; preserva cada ocorrência, inclusive repetida."""

    def __init__(self):
        self._leituras: list[Medicao] = []

    def registrar(self, leitura: Medicao):
        self._leituras.append(leitura)

    def quantidade(self):
        return len(self._leituras)

    def ultimas(self, limite: int) -> list[Medicao]:
        # Fornecido: C++ usa size_t; Python precisa rejeitar negativos.
        if limite < 0:
            raise ValueError("limite deve ser nao negativo")
        # Etapa 02: até limite leituras em nova lista, na ordem de chegada.
        # Não remover elementos do histórico original.
        # Fronteira: self._leituras[-0:] devolveria TUDO, então o início é
        # calculado; max(..., 0) cobre limite maior que a quantidade.
        inicio = max(len(self._leituras) - limite, 0)
        # O fatiamento cria outra lista que compartilha as Medicao imutáveis.
        return self._leituras[inicio:]
