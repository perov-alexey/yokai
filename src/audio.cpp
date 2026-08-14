#include <Arduino.h>
#include <algorithm>
#include "audio.h"
#include <driver/i2s.h>
#include "config.h"

constexpr uint32_t AUDIO_SAMPLE_RATE = 44100;
constexpr int AUDIO_INTR_ALLOC_FLAGS = 0;
constexpr int AUDIO_DMA_BUF_COUNT = 16;
constexpr int AUDIO_DMA_BUF_LEN = 128;

constexpr size_t BUFFER_SIZE = 512;

constexpr float AUDIO_VOLUME = 0.1f;

const int16_t* s_samples;
size_t s_sampleCount;
size_t s_processed = 0;

void audioInit() {
    i2s_config_t config = {};
    config.mode = static_cast<i2s_mode_t>(I2S_MODE_MASTER | I2S_MODE_TX);
    config.sample_rate = AUDIO_SAMPLE_RATE;
    config.bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT;
    config.channel_format = I2S_CHANNEL_FMT_ALL_LEFT;
    config.communication_format = I2S_COMM_FORMAT_STAND_I2S;
    config.intr_alloc_flags = AUDIO_INTR_ALLOC_FLAGS;
    config.dma_buf_count = AUDIO_DMA_BUF_COUNT;
    config.dma_buf_len = AUDIO_DMA_BUF_LEN;
    config.tx_desc_auto_clear = true;
    config.use_apll = false;

    esp_err_t driverInstallError = i2s_driver_install(I2S_NUM_0, &config, 0, nullptr);

    if (driverInstallError != ESP_OK) {
        Serial.printf("Install failed: %d\n", driverInstallError);
    }

    i2s_pin_config_t pins = {};
    pins.mck_io_num = AUDIO_MCK_PIN;
    pins.bck_io_num = AUDIO_BCK_PIN;
    pins.ws_io_num = AUDIO_WS_PIN;
    pins.data_out_num = AUDIO_DATA_PIN;
    pins.data_in_num = I2S_PIN_NO_CHANGE;

    esp_err_t pinSetupError = i2s_set_pin(I2S_NUM_0, &pins);

    if (pinSetupError != ESP_OK) {
        Serial.printf("Failed to configure I2S pins: %d\n", pinSetupError);
    }

    i2s_zero_dma_buffer(I2S_NUM_0);
}

void audioPlayTone(int frequency) {
    int16_t buffer[BUFFER_SIZE];
    
    while (true) {
        for (int i = 0; i < BUFFER_SIZE; i++) {
            if ((i % 100) < 50)
                buffer[i] = 500;
            else
                buffer[i] = -500;
        }

        size_t written;

        i2s_write(I2S_NUM_0, buffer, sizeof(buffer), &written, portMAX_DELAY);
    }
}

void audioPlayPCM(const int16_t* samples, size_t sampleCount) {
    s_processed = 0;
    s_samples = samples;
    s_sampleCount = sampleCount;
}


void audioUpdate() {
    int16_t buffer[BUFFER_SIZE];
    
    size_t count = std::min(BUFFER_SIZE, s_sampleCount - s_processed);

    for (size_t i = 0; i < count; i++) {
        buffer[i] = s_samples[s_processed + i] * AUDIO_VOLUME;
    }

    s_processed += count;
    
    size_t written;
    
    i2s_write(I2S_NUM_0, buffer, count * sizeof(int16_t), &written, portMAX_DELAY);

    // Serial.printf("[AUDIO] %i bytes written via I2S...\n", written);
}