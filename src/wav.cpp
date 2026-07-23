#include <Arduino.h>
#include "wav.h"
#include "audio.h"

bool wavPlay(const uint8_t* wavData, size_t wavSize) {
    const WavHeader* header = reinterpret_cast<const WavHeader*>(wavData);

    Serial.printf("[WAV] Playing file:\n");
    Serial.printf("[WAV] Sample rate:\t%i\n", header->sampleRate);
    Serial.printf("[WAV] Channels:\t%i\n", header->channels);
    Serial.printf("[WAV] Bits per sample:\t%i\n", header->bitsPerSample);

    if (header->sampleRate != 44100) {
        Serial.println("[WAV] Unexpected sample rate (44100 is expected), cancelling playback");
        return false;
    }
    if (header->channels != 1) {
        Serial.println("[WAV] Unexpected channel rate (only MONO supported), cancelling playback");
        return false;
    }
    if (header->bitsPerSample != 16) {
        Serial.println("[WAV] Unexpected bits per sample value (16 bits is expected), cancelling playback");
        return false;
    }

    const uint8_t* chunkPtr = wavData + sizeof(WavHeader);
    
    while (chunkPtr < wavData + header->fileSize) {
        const WavChunk* chunk = reinterpret_cast<const WavChunk*>(chunkPtr);

        if (memcmp(chunk->id, "data", 4) == 0) {
            const int16_t* pcmData = reinterpret_cast<const int16_t*>(chunkPtr + sizeof(WavChunk));
            Serial.printf("[WAV] PCM size: %u\n", chunk->size);

            audioPlayPCM(pcmData, chunk->size / sizeof(int16_t));

            return true;
        } else {
            chunkPtr += sizeof(WavChunk) + chunk->size;
        }
    }

    Serial.println("After while");

    return true;
}