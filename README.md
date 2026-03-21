# ESP32 MLP de 10 estados com a biblioteca NeuralNetworks

Este repositório agora contém um sketch Arduino IDE para ESP32 usando a biblioteca [`GiorgosXou/NeuralNetworks`](https://github.com/GiorgosXou/NeuralNetworks).

## Arquitetura sugerida

- Entrada: 40 features normalizadas entre `0.0` e `1.0`
- MLP: `40 -> 24 -> 16 -> 10`
- Ativações: `ReLU`, `ReLU`, `Softmax`
- Saída: 10 probabilidades, uma por estado

## Arquivo principal

- `esp32_mlp_10_states/esp32_mlp_10_states.ino`

## Como usar na Arduino IDE

1. Instale a biblioteca **NeuralNetworks** pelo ZIP/clonando o projeto de origem.
2. Abra `esp32_mlp_10_states/esp32_mlp_10_states.ino`.
3. Substitua os arrays:
   - `mlpWeights`
   - `mlpBiases`
4. Compile para o ESP32.
5. Abra o Serial Monitor em `115200 baud`.
6. Envie uma linha com **40 números** separados por vírgula para rodar a inferência.

Exemplo de entrada:

```text
0.1,0.2,0.3,0.4,0.5,0.6,0.7,0.8,0.9,0.1,0.2,0.3,0.4,0.5,0.6,0.7,0.8,0.9,0.1,0.2,0.3,0.4,0.5,0.6,0.7,0.8,0.9,0.1,0.2,0.3,0.4,0.5,0.6,0.7,0.8,0.9,0.1,0.2,0.3,0.4
```

## Observação importante sobre os pesos

Os pesos incluídos no sketch são placeholders em zero apenas para deixar a estrutura pronta.
Para o classificador funcionar de verdade, você precisa treinar o MLP fora do ESP32 e exportar os pesos no formato esperado pela biblioteca.

Pela documentação da biblioteca, a serialização dos pesos para cada camada Dense deve ser feita por neurônio de saída (`outputs * inputs`).
