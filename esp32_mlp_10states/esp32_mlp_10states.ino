#define _1_OPTIMIZE 0B10000000
#define _2_OPTIMIZE 0B00100000

#include <NeuralNetwork.h>

constexpr uint8_t kNumFeatures = 40;
constexpr uint8_t kNumStates = 10;
constexpr uint8_t kNumLayers = 3;
constexpr uint8_t kHiddenUnits = 10;

const unsigned int kTopology[kNumLayers] = {kNumFeatures, kHiddenUnits, kNumStates};

// Handcrafted baseline MLP:
// - Hidden layer: one neuron per state, each neuron emphasizes a window of 4 features.
// - Output layer: reinforces the matching hidden neuron and suppresses the others.
// Replace these arrays with trained weights/biases from your own dataset for production use.
float gWeights[(kNumFeatures * kHiddenUnits) + (kHiddenUnits * kNumStates)];
float gBiases[kHiddenUnits + kNumStates];

NeuralNetwork *gClassifier = nullptr;
float gInput[kNumFeatures];

void initializeHandcraftedWeights() {
  for (uint16_t i = 0; i < (kNumFeatures * kHiddenUnits); ++i) {
    gWeights[i] = 0.0f;
  }

  for (uint8_t state = 0; state < kNumStates; ++state) {
    const uint8_t featureBase = state * 4;
    const uint16_t rowOffset = state * kNumFeatures;

    for (uint8_t localFeature = 0; localFeature < 4; ++localFeature) {
      gWeights[rowOffset + featureBase + localFeature] = 1.6f;
    }

    // Negative bias keeps the sigmoid low unless the corresponding 4-feature block is active.
    gBiases[state] = -3.2f;
  }

  const uint16_t outputOffset = kNumFeatures * kHiddenUnits;
  for (uint8_t output = 0; output < kNumStates; ++output) {
    const uint16_t rowOffset = outputOffset + (output * kHiddenUnits);

    for (uint8_t hidden = 0; hidden < kHiddenUnits; ++hidden) {
      gWeights[rowOffset + hidden] = (hidden == output) ? 7.5f : -2.0f;
    }

    gBiases[kHiddenUnits + output] = -2.5f;
  }
}

void normalizeAndCopyFeatures(const float *rawFeatures) {
  for (uint8_t i = 0; i < kNumFeatures; ++i) {
    float value = rawFeatures[i];

    if (value < 0.0f) {
      value = 0.0f;
    } else if (value > 1.0f) {
      value = 1.0f;
    }

    gInput[i] = value;
  }
}

uint8_t predictState(const float *rawFeatures, float *scoresOut = nullptr) {
  normalizeAndCopyFeatures(rawFeatures);

  float *scores = gClassifier->FeedForward(gInput);
  uint8_t predictedState = 0;
  float bestScore = scores[0];

  if (scoresOut != nullptr) {
    for (uint8_t i = 0; i < kNumStates; ++i) {
      scoresOut[i] = scores[i];
    }
  }

  for (uint8_t i = 1; i < kNumStates; ++i) {
    if (scores[i] > bestScore) {
      bestScore = scores[i];
      predictedState = i;
    }
  }

  return predictedState;
}

void printScores(const float *scores) {
  Serial.println(F("Saidas do MLP:"));
  for (uint8_t i = 0; i < kNumStates; ++i) {
    Serial.print(F("  Estado "));
    Serial.print(i);
    Serial.print(F(": "));
    Serial.println(scores[i], 5);
  }
}

void loadExampleFeatures(float *features, uint8_t activeState) {
  for (uint8_t i = 0; i < kNumFeatures; ++i) {
    features[i] = 0.05f;
  }

  const uint8_t featureBase = (activeState % kNumStates) * 4;
  for (uint8_t i = 0; i < 4; ++i) {
    features[featureBase + i] = 0.95f;
  }
}

void setup() {
  Serial.begin(115200);
  delay(1500);

  initializeHandcraftedWeights();
  gClassifier = new NeuralNetwork(kTopology, gWeights, gBiases, kNumLayers);

  float features[kNumFeatures];
  float scores[kNumStates];

  loadExampleFeatures(features, 7);
  const uint8_t predictedState = predictState(features, scores);

  Serial.println(F("\nClassificador MLP de 10 estados para ESP32"));
  Serial.println(F("Entrada: vetor com 40 features normalizadas entre 0 e 1."));
  Serial.println(F("Exemplo atual: bloco do estado 7 ativado para validar o pipeline."));

  printScores(scores);

  Serial.print(F("Estado previsto: "));
  Serial.println(predictedState);
  Serial.print(F("Confianca aproximada: "));
  Serial.println(scores[predictedState], 5);
}

void loop() {
  static uint32_t lastRun = 0;

  if (millis() - lastRun >= 3000) {
    lastRun = millis();

    float liveFeatures[kNumFeatures] = {
      0.05f, 0.04f, 0.06f, 0.03f, 0.02f, 0.05f, 0.03f, 0.04f,
      0.04f, 0.02f, 0.05f, 0.05f, 0.03f, 0.06f, 0.04f, 0.05f,
      0.08f, 0.06f, 0.07f, 0.05f, 0.05f, 0.07f, 0.06f, 0.04f,
      0.04f, 0.05f, 0.03f, 0.05f, 0.92f, 0.96f, 0.94f, 0.91f,
      0.05f, 0.05f, 0.04f, 0.03f, 0.04f, 0.05f, 0.03f, 0.04f
    };

    float scores[kNumStates];
    const uint8_t predictedState = predictState(liveFeatures, scores);

    Serial.println(F("\nNova inferencia:"));
    printScores(scores);
    Serial.print(F("Estado previsto: "));
    Serial.println(predictedState);
  }
}
