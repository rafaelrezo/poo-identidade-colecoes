# Previsões, evidências e decisões

Preencha antes e depois da execução. Explique com suas palavras; resultados de testes sozinhos não respondem às perguntas.

## Etapa 01 — reconhecer e cadastrar (até 300 palavras)

| Situação | Minha previsão antes de executar | Evidência observada e explicação |
|---|---|---|
| Duas instâncias com LT-101: identidade e igualdade | Objetos diferentes (identidade falsa), `alias` é o próprio `a`, e são iguais pela tag. | `Mesma instancia: false \| Alias: true \| Iguais: true`. `&a == &b` e `is` comparam o objeto; `==` compara a tag. |
| Inserir 12% e depois 99% com a mesma tag | Primeira `true`, segunda `false`; fica 12%. | `Primeira: true`, `Duplicada: false`, `Preservada: 12 %`. `emplace` e o teste `in` não sobrescrevem. |
| Buscar outra instância da mesma tag | Encontra, pois a chave é comparada pelo valor. | `buscar(b)` devolveu o item gravado com `a`. |
| Buscar chave ausente e consultar leitura zero | Ausente: `nullptr`/`None`; zero: item com valor 0. | Ausente devolveu `None` sem mudar a quantidade; LT-102 devolveu `Medicao(valor=0)`. Ausência é o ponteiro nulo/`None`, não o valor. |

1. O primeiro `second` é o `bool` do par que `emplace` devolve: indica se houve nova entrada. O segundo é `it->second`, o item guardado no par chave/valor do `map`. O `std::map` é uma árvore ordenada e trata duas chaves como a mesma quando nenhuma é menor que a outra (`operator<`). O `dict` é tabela hash: o hash escolhe a posição e `==` confirma a chave.
2. A segunda tentativa retornaria `true` e o catálogo passaria a guardar 99%, perdendo o cadastro original. Seria adequado se o requisito fosse manter só a leitura mais recente de cada sensor, como num painel ao vivo.
3. O conjunto só diz se a tag existe; não associa a medição. Hashes diferentes para objetos iguais não são aceitáveis: o `dict` procuraria em outra posição, não acharia a chave e aceitaria uma duplicata.

## Etapa 02 — remover, consultar e pensar na memória (até 350 palavras)

| Situação | Minha previsão | Evidência C++ e Python |
|---|---|---|
| Remover chave existente duas vezes | 1ª verdadeira, 2ª falsa; quantidade cai para 0. | C++ `true`/`false`, Python `True`/`False`, quantidade 0. |
| Consultar 0, 2 e 100 últimas leituras de [12, 12, 15] | `[]`, `[12, 15]`, `[12, 12, 15]`. | Igual nas duas linguagens. Com 100, o limite é cortado na quantidade. |
| Limpar a coleção devolvida e consultar novamente | Histórico continua com 3. | Após `clear()` na cópia: cópia 0, histórico 3, `ultimas(3)` = `[12, 12, 15]`. |
| Remover cadastro e consultar histórico independente | Remoção verdadeira; histórico mantém 3. | `Removida: true \| Historico preservado: 3`. São coleções separadas. |

1. Calculo `n = min(limite, quantidade)` e devolvo uma nova coleção do índice `quantidade - n` até o fim, preservando ordem e repetições. Com zero, o início é o próprio fim: coleção vazia. Em C++, `size_t` não aceita negativo, mas `std::min` impede recuar antes do início. Em Python, `lista[-0:]` devolve a lista inteira (testei e falhou em `ultimas(0) deve retornar valores []`), então calculo `inicio = max(len - limite, 0)`.
2. Não. A consulta só escolhe o que mostrar; a lista continua crescendo a cada `registrar`. Para exibir dez valores, a consulta basta enquanto guardar tudo couber na memória e o histórico completo for requisito. Com leituras indefinidas e memória limitada, `registrar` teria de descartar a mais antiga (ex.: `deque(maxlen=10)`), perdendo leituras antigas, a contagem total e consultas maiores que dez.
3. Em Python, não: o catálogo guarda só uma referência, e a `Medicao` continua viva enquanto o chamador a referenciar (a referência obtida por `buscar` continuou válida após `remover`). Em C++, o `map` é dono do item: `erase` destrói a entrada e o ponteiro de `buscar` fica pendente; usá-lo é comportamento indefinido.
4. Rejeitei retornar a coleção interna. Violaria "devolver coleção independente": um `clear()` no retorno apagaria o histórico. Seria útil para evitar cópias em históricos grandes quando o chamador só lê, por exemplo devolvendo `const std::vector<Medicao>&` em C++.

## Evidências da entrega

- Comando local, resultado e commit testado:
  - Etapa 01: `make test ETAPA=01` → `OK etapa 01 cumulativa (C++ e Python)`; commit `303c8f5` (integrado pela PR #1).
  - Etapa 02: `make test ETAPA=02` → `OK etapa 02 cumulativa (C++ e Python)`; `make run` → `Historico: 3 | Recentes: 2`, `Recente: 12 %`, `Recente: 15 %`, `Removida: true | Historico preservado: 3`; commit: preencher após o commit do 4.3.
- URL da execução de Actions desse commit:
  - Etapa 01 (`303c8f5`): preencher
  - Etapa 02: preencher após o push do 4.3
- Um diagnóstico de falha encontrado e como o corrigiu:
  - Etapa 01: na base, `make test ETAPA=01` falhava com `01: primeira insercao deve retornar true; complete inserir` (C++ e Python). Corrigi com `emplace(...).second` em C++ e teste `in` antes de gravar em Python; depois, `buscar` com `find`/`get`.
  - Etapa 02: na base (`275ee21`), `make test ETAPA=02` falhava com `02: remover chave existente deve retornar true; complete remover`. Corrigi com `erase(id) == 1` em C++ e `in` + `del` em Python. Em `ultimas`, a versão `self._leituras[-limite:]` falhou em `02: ultimas(0) deve retornar valores []`, por isso calculo o índice inicial.
- Limite observado dos testes: eles conferem comportamento, não a explicação deste arquivo. Não detectam o uso de um ponteiro C++ pendente após `remover` (comportamento indefinido não é testável de forma confiável), não medem o crescimento de memória do histórico e não verificam se a cópia devolvida em C++ tem custo aceitável.
