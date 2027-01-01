//
// Created by williamh on 12/31/26.
//

#ifndef AUDIO_VIEWER_SPECTROGRAMSTFT_H
#define AUDIO_VIEWER_SPECTROGRAMSTFT_H
#include <cstdint>
#include <memory>

#include "RawAudioData.h"

class SpectrogramSTFT {
private:
    std::shared_ptr<RawAudioData> raw_data;
    std::uint64_t raw_num_frames;
    unsigned int num_channels;
    bool initialized;
    bool calculated;

    uint64_t fft_size;
    uint64_t hop_size;
    uint64_t num_bins;
    uint64_t num_stft_frames;

    // TODO: Add vector for storage of the results of pocketfft::r2c() here


public:
    SpectrogramSTFT(std::shared_ptr<RawAudioData> raw_data_shared_ptr, unsigned int fft_size = 2048, unsigned int hop_size = 512);

    // Public accessor methods

    // Public mutator methods
    void init();
    void calculate_stft();
};


#endif //AUDIO_VIEWER_SPECTROGRAMSTFT_H