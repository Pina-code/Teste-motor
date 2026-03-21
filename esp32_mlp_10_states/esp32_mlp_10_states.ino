#define ACTIVATION__PER_LAYER
#define ReLU
#define Softmax

#include <Arduino.h>
#include <NeuralNetwork.h>

// ============================================================
// Exemplo de classificador MLP com 10 estados para ESP32
// Baseado na biblioteca:
// https://github.com/GiorgosXou/NeuralNetworks
//
// Arquitetura:
//   40 entradas  -> 24 neurônios -> 16 neurônios -> 10 saídas
//   features em [0.0, 1.0]
//
// IMPORTANTE:
//   1) Este sketch já está pronto para inferência no ESP32.
//   2) Substitua os arrays `mlpWeights` e `mlpBiases` pelos pesos
//      reais do seu modelo treinado.
//   3) O formato esperado dos pesos segue a documentação da biblioteca:
//      para cada camada Dense, os pesos são serializados por neurônio
//      de saída (outputs * inputs).
// ============================================================

namespace ModelConfig {
  constexpr uint16_t kInputSize = 40;
  constexpr uint16_t kHidden1Size = 24;
  constexpr uint16_t kHidden2Size = 16;
  constexpr uint16_t kOutputSize = 10;

  constexpr uint8_t kNumLayers = 4;
  constexpr uint16_t kTotalBiases = kHidden1Size + kHidden2Size + kOutputSize;
  constexpr uint16_t kTotalWeights =
      (kInputSize * kHidden1Size) +
      (kHidden1Size * kHidden2Size) +
      (kHidden2Size * kOutputSize);
}

const unsigned int layers[ModelConfig::kNumLayers] = {
  ModelConfig::kInputSize,
  ModelConfig::kHidden1Size,
  ModelConfig::kHidden2Size,
  ModelConfig::kOutputSize
};

LayerType layerActivations[ModelConfig::kNumLayers - 1] = {
  ReLU,
  ReLU,
  Softmax
};

// -----------------------------------------------------------------
// TROQUE ESTES ARRAYS PELOS PESOS/BIASES GERADOS NO TREINAMENTO.
// -----------------------------------------------------------------
const float mlpWeights[ModelConfig::kTotalWeights] = {0.0f};
const float mlpBiases[ModelConfig::kTotalBiases] = {0.0f};

NeuralNetwork mlp(layers, mlpWeights, mlpBiases, ModelConfig::kNumLayers, layerActivations);

float currentFeatures[ModelConfig::kInputSize];
float currentProbabilities[ModelConfig::kOutputSize];

uint8_t argmax(const float *values, const size_t length) {
  uint8_t bestIndex = 0;
  float bestValue = values[0];

  for (size_t i = 1; i < length; ++i) {
    if (values[i] > bestValue) {
      bestValue = values[i];
      bestIndex = static_cast<uint8_t>(i);
    }
  }

  return bestIndex;
}

float clamp01(float value) {
  if (value < 0.0f) return 0.0f;
  if (value > 1.0f) return 1.0f;
  return value;
}

void normalizeInput(const float *src, float *dst, const size_t length) {
  for (size_t i = 0; i < length; ++i) {
    dst[i] = clamp01(src[i]);
  }
}

uint8_t predictState(const float *features40, float *probabilities10) {
  normalizeInput(features40, currentFeatures, ModelConfig::kInputSize);

  float *networkOutput = mlp.FeedForward(currentFeatures);
  for (size_t i = 0; i < ModelConfig::kOutputSize; ++i) {
    probabilities10[i] = networkOutput[i];
  }

  return argmax(probabilities10, ModelConfig::kOutputSize);
}

void printVector(const char *label, const float *values, const size_t length) {
  Serial.print(label);
  Serial.print(": [");
  for (size_t i = 0; i < length; ++i) {
    Serial.print(values[i], 6);
    if (i + 1 < length) Serial.print(", ");
  }
  Serial.println("]");
}

void printPrediction(uint8_t state, const float *probabilities10) {
  Serial.println();
  Serial.println(F("===== Resultado do classificador ====="));
  Serial.print(F("Estado previsto: "));
  Serial.println(state);

  for (size_t i = 0; i < ModelConfig::kOutputSize; ++i) {
    Serial.print(F("Classe "));
    Serial.print(static_cast<unsigned int>(i));
    Serial.print(F(": "));
    Serial.println(probabilities10[i], 6);
  }
  Serial.println(F("======================================"));
}

// Lê uma linha com 40 números separados por vírgula, espaço ou ponto-e-vírgula.
bool readFeatureVectorFromSerial(float *features40) {
  if (!Serial.available()) {
    return false;
  }

  String line = Serial.readStringUntil('\n');
  line.trim();
  if (line.length() == 0) {
    return false;
  }

  line.replace(';', ',');
  line.replace(' ', ',');

  size_t start = 0;
  size_t index = 0;

  while (start < static_cast<size_t>(line.length()) && index < ModelConfig::kInputSize) {
    while (start < static_cast<size_t>(line.length()) && line[start] == ',') {
      ++start;
    }

    if (start >= static_cast<size_t>(line.length())) {
      break;
    }

    size_t end = start;
    while (end < static_cast<size_t>(line.length()) && line[end] != ',') {
      ++end;
    }

    features40[index++] = clamp01(line.substring(start, end).toFloat());
    start = end + 1;
  }

  return index == ModelConfig::kInputSize;
}

void loadDemoFeatures(float *features40) {
  const float sample[ModelConfig::kInputSize] = {
    0.12f, 0.35f, 0.90f, 0.10f, 0.40f, 0.62f, 0.71f, 0.22f, 0.15f, 0.81f,
    0.56f, 0.33f, 0.24f, 0.05f, 0.19f, 0.88f, 0.43f, 0.67f, 0.91f, 0.28f,
    0.37f, 0.49f, 0.52f, 0.13f, 0.26f, 0.74f, 0.85f, 0.60f, 0.31f, 0.08f,
    0.95f, 0.58f, 0.47f, 0.21f, 0.14f, 0.69f, 0.76f, 0.17f, 0.54f, 0.39f
  };

  memcpy(features40, sample, sizeof(sample));
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println(F("ESP32 - Classificador MLP de 10 estados"));
  Serial.println(F("Envie 40 features em [0,1] separadas por vírgula."));
  Serial.println(F("Se nada for enviado, um vetor de demonstração será usado a cada 2 segundos."));
}

void loop() {
  bool hasSerialVector = readFeatureVectorFromSerial(currentFeatures);

  if (!hasSerialVector) {
    loadDemoFeatures(currentFeatures);
    delay(2000);
  }

  printVector("Features", currentFeatures, ModelConfig::kInputSize);

  const uint8_t predictedState = predictState(currentFeatures, currentProbabilities);
  printPrediction(predictedState, currentProbabilities);

  if (hasSerialVector) {
    Serial.println(F("Envie outro vetor de 40 valores para nova inferência."));
  }
}
