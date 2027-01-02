//
// Created by williamh on 12/31/26.
//

#ifndef AUDIO_VIEWER_SPECTROGRAMSTFT_H
#define AUDIO_VIEWER_SPECTROGRAMSTFT_H
#include <cstdint>
#include <memory>

#include "RawAudioData.h"

static constexpr float EPSILON = 1e-6f;
static constexpr float MIN_DB = -120.0f;

class SpectrogramSTFT {
public:
    enum class WindowType {
        Hann,
        Hamming,
        BlackmanHarris
    };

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
    std::vector<float> window_function_coeffs;
    float window_gain_adjustment;

    std::vector<std::vector<std::vector<float>>> stft_result_buffer_db;

    void calculate_window_function_coeffs(WindowType window_type);

public:
    SpectrogramSTFT();

    // Public accessor methods
    // TODO: Add the accessors

    // Public mutator methods
    void init(std::shared_ptr<RawAudioData> raw_data_shared_ptr, uint64_t fft_size = 2048, uint64_t hop_size = 512, WindowType window_type = WindowType::Hann);
    void calculate_stft();
};


#endif //AUDIO_VIEWER_SPECTROGRAMSTFT_H