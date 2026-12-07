/*
  fix_fft_peak - find the strongest frequency in a signal with fix_fft.

  By default the sketch builds a test sine wave in software, so it runs
  on a bare board. Set USE_ANALOG_INPUT to 1 to sample ANALOG_PIN instead.

  fix_fft() works in place on two int8_t arrays (real and imaginary parts)
  of 2^m samples, with m <= 8 (256 samples at most). The forward transform
  scales the result by 1/N, so a sine of amplitude A shows up as two bins
  of magnitude A/2: bin k and its mirror image, bin N - k. For a real
  input signal only bins 0 to N/2 - 1 are useful.
*/

#include <fix_fft.h>

#define USE_ANALOG_INPUT 0  // 0: synthetic sine, 1: read ANALOG_PIN
#define ANALOG_PIN A0

#define LOG2_SAMPLES 7                // m, as passed to fix_fft()
#define SAMPLES (1 << LOG2_SAMPLES)   // 128 samples

#define TEST_BIN 10         // frequency of the synthetic sine, in bins
#define TEST_AMPLITUDE 100  // must fit in an int8_t (-128 to 127)

int8_t re[SAMPLES];
int8_t im[SAMPLES];

void setup() {
  Serial.begin(115200);
}

void loop() {
#if USE_ANALOG_INPUT
  unsigned long start = micros();
#endif
  for (int i = 0; i < SAMPLES; i++) {
#if USE_ANALOG_INPUT
    // 10-bit reading (0 to 1023) -> signed 8-bit sample (-128 to 127)
    re[i] = (analogRead(ANALOG_PIN) >> 2) - 128;
#else
    re[i] = TEST_AMPLITUDE * sin(2.0 * PI * TEST_BIN * i / SAMPLES);
#endif
    im[i] = 0;  // real input: clear the imaginary part on every pass
  }
#if USE_ANALOG_INPUT
  unsigned long samplingTime = micros() - start;
#endif

  fix_fft(re, im, LOG2_SAMPLES, 0);  // 0 = forward transform

  // Bin 0 holds the DC offset of the signal, so start at bin 1
  int peakBin = 1;
  int peakMagnitude = 0;
  for (int i = 1; i < SAMPLES / 2; i++) {
    int magnitude = sqrt((long)re[i] * re[i] + (long)im[i] * im[i]);
    if (magnitude > peakMagnitude) {
      peakMagnitude = magnitude;
      peakBin = i;
    }
  }

  Serial.print("Peak bin: ");
  Serial.print(peakBin);
  Serial.print(", magnitude: ");
  Serial.println(peakMagnitude);
#if USE_ANALOG_INPUT
  // Each bin is (sample rate / SAMPLES) Hz wide
  float sampleRate = SAMPLES * 1000000.0 / samplingTime;
  Serial.print("Sample rate: ");
  Serial.print(sampleRate);
  Serial.print(" Hz, peak frequency: ");
  Serial.print(peakBin * sampleRate / SAMPLES);
  Serial.println(" Hz");
#endif

  delay(1000);
}
