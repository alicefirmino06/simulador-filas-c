
# Quantos caixas a loja precisa? Simulador de filas em C

Simulador de eventos que une **Estrutura de Dados** e **Estatística** para responder a uma pergunta prática: qual é o menor número de caixas para que 90% dos clientes esperem no máximo X minutos?

## Como funciona

### Estrutura de Dados e Linguagem C

Quando um cliente chega e não encontra caixa livre, ele entra em uma fila FIFO (o primeiro a chegar é o primeiro a ser atendido), implementada como uma lista encadeada simples, com alocação e liberação dinâmica de memória por meio de `malloc` e `free`. Para calcular o percentil 95 das esperas diárias, que representa um "dia ruim", o projeto usa um QuickSort implementado do zero. O código é modularizado, com os arquivos de cabeçalho em `include/` e as implementações em `src/`.

### Estatística e Simulação

As chegadas dos clientes seguem um processo de Poisson, com intervalos exponenciais entre uma chegada e outra, e a duração dos atendimentos também é exponencial, com os valores sorteados pelo método da transformada inversa. Cada cenário é repetido por muitos dias (simulação de Monte Carlo), e a espera média é apresentada com um intervalo de confiança de 95%. Para que a comparação seja mais justa, todas as quantidades de caixas são testadas com os mesmos clientes, técnica conhecida como números aleatórios comuns. Por fim, os resultados são comparados com a fórmula teórica da fila M/M/c (Erlang C).
## Como compilar e rodar

```Windows/PowerShell:
gcc src/*.c -Iinclude -o simulador -lm
.\simulador.exe
```

## Como testar

Compile, rode o programa e siga os testes na ordem. No **Mudar cenário** (opção 1), o programa pede, nesta ordem: clientes por hora, minutos por atendimento, horas de loja aberta, espera aceitável e dias. Os valores mudam um pouco a cada execução, porque o sorteio é diferente.

### 1. Quantos caixas abrir?

**Faça:** digite `2`, sem mudar o cenário inicial.

**Observe:**
- A recomendação deve ser de **5 caixas**.
- Com 1 a 3 caixas, a coluna de teoria mostra `---`: chegam mais clientes do que os caixas conseguem atender, e a fila só cresce.
- A partir de 4 caixas, a espera simulada fica próxima da teórica.
- Mais caixas reduzem a espera, mas a ocupação cai (mais tempo ocioso).

### 2. Histograma de espera

**Faça:** digite `3` e escolha `4` caixas. Depois repita com `5`.

**Observe:** a parcela "Sem espera" sobe de cerca de 37% para 68%, e "Mais de 10 min" cai de cerca de 11% para menos de 1%.

### 3. Loja mais movimentada

**Faça:** opção `1` com `100`, `4`, `8`, `5`, `1000`. Depois, opção `2`.

**Observe:**
- O movimento dobrou, mas a recomendação vai de 5 para **8 caixas**, menos que o dobro. Filas maiores aproveitam melhor os caixas.
- Com 7 caixas, a teoria (cerca de 10 min) fica bem acima da simulação (cerca de 6 min). Perto do limite, um dia de 8 horas não é longo o bastante para chegar ao comportamento de longo prazo.

### 4. Efeito do número de dias

**Faça:** opção `1` com `50`, `4`, `8`, `5`, `30` e depois opção `2`. Repita trocando `30` por `5000`.

**Observe:** o número depois do `+/-` (margem do intervalo de confiança) fica muito menor com 5000 dias. Na linha de 4 caixas, vai de cerca de 1,2 para 0,06.

### 5. Um caixa só

**Faça:** opção `1` com `10`, `4`, `8`, `5`, `5000` e depois opção `2`. Repita trocando `8` horas por `24`.

**Observe:** na linha de 1 caixa, a teoria é 8 min. A simulação dá cerca de 7,1 com 8 horas e 7,8 com 24 horas: quanto mais longo o dia, menos pesa o começo com a loja vazia.

### 6. Entrada inválida

**Faça:** no menu, digite `abc` e depois `9`.

**Observe:** o programa avisa que o valor é inválido e pergunta de novo, sem travar.

## Exemplo

Com 50 clientes por hora, 4 minutos por atendimento, 8 horas e 1000 dias (os valores variam um pouco a cada execução):

| Caixas | Espera média simulada | Teoria | Clientes esperando mais de 5 min |
| :---: | :---: | :---: | :---: |
| 4 | 3,6 min | 3,95 min | 27% |
| 5 | 0,8 min | 0,78 min | 4% |
| 6 | 0,2 min | 0,22 min | 0,5% |

Passar de 4 para 5 caixas reduz a espera média em quase 80%, mesmo com o quinto caixa deixando todos mais ociosos.

## Simulação x teoria

A fórmula vale para o longo prazo. A simulação representa um dia que começa com a loja vazia, por isso tende a dar esperas um pouco menores, principalmente quando os caixas estão quase no limite. Na coluna de teoria, `---` indica que chegam mais clientes do que os caixas conseguem atender.

## Limitações

A taxa de chegada é constante ao longo do dia (sem horário de pico) e há uma única fila para todos os caixas.

## Arquivos

| Arquivo | Conteúdo |
| :--- | :--- |
| `main.c` | Menu e relatórios |
| `simulacao.c` | Simulação dos dias |
| `fila.c` | Fila encadeada |
| `estatistica.c` | Sorteio, QuickSort, medidas e Erlang C |

## Autoria

Desenvolvido por Alice Firmino.
