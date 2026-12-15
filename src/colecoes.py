from dataclasses import dataclass
from typing import Generic, TypeVar
from identidade import IdSensor


@dataclass(frozen=True)
class Medicao:
    valor: float
    unidade: str


T = TypeVar("T")


class Catalogo(Generic[T]):
    def __init__(self):
        self._itens: dict[IdSensor, T] = {}

    def inserir(self, id: IdSensor, item: T) -> bool:
        # Etapa 01: recusar duplicata e preservar o primeiro item.
        if id in self._itens:
            return False
        self._itens[id] = item
        return True

    def buscar(self, id: IdSensor) -> T | None:
        # Etapa 01: consultar sem criar entrada; None indica ausência.
        return self._itens.get(id)

    def remover(self, id: IdSensor) -> bool:
        # Etapa 02: True somente quando uma entrada for removida.
        # del numa chave ausente lançaria KeyError; ausência vira False.
        if id not in self._itens:
            return False
        del self._itens[id]
        return True

    def quantidade(self):
        return len(self._itens)

    def ids(self):
        return set(self._itens)
