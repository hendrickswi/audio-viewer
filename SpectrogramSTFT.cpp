//
// Created by williamh on 12/31/26.
//

#include "SpectrogramSTFT.h"

#include <iostream>

#include "external/pocketfft_hdronly.h"

void SpectrogramSTFT::calculate_window_function_coeffs(WindowType window_type) {
    // TODO: Implement this
    window_function_coeffs.resize(fft_size);
    switch (window_type) {
        case WindowType::Hann: {
            break;
        }
        case WindowType::Hamming: {
            break;
        }
        case WindowType::BlackmanHarris: {
            break;
        }
        default : {
            break;
        }
    }

    // TODO: Don't forget to set window_gain_adjustment based on WindowType
}

SpectrogramSTFT::SpectrogramSTFT()
    : raw_data(nullptr),
    fft_size(0),
    hop_size(0),
    raw_num_frames(0),
    num_channels(0),
    initialized(false),
    calculated(false),
    num_bins(0),
    num_stft_frames(0),
    window_gain_adjustment(0.0f) {}

void SpectrogramSTFT::init(std::shared_ptr<RawAudioData> raw_data_shared_ptr, uint64_t fft_size, uint64_t hop_size, WindowType window_type) {
    if (!raw_data_shared_ptr) {
        std::cerr << "'raw_data_shared_ptr' is null in SpectrogramSTFT::init(std::shared_ptr<RawAudioData> "
                     "raw_data_shared_ptr, uint64_t fft_size, uint64_t hop_size, WindowType window_type). " << std::endl;
        return;
    }

    raw_data = std::move(raw_data_shared_ptr);
    this->fft_size = fft_size;
    this->hop_size = hop_size;
    num_channels = raw_data->data.size();
    raw_num_frames = (num_channels > 0) ? raw_data->data[0].size() : 0;
    calculated = false;
    num_bins = fft_size / 2 + 1; // Nyquist frequency

    if (raw_num_frames >= fft_size) {
        num_stft_frames = 1;
    } else {
        num_stft_frames = static_cast<uint64_t>((raw_num_frames - fft_size + hop_size - 1) / hop_size) + 1;
    }

    calculate_window_function_coeffs(window_type);

    stft_result_buffer_db.resize(num_channels);
    for (unsigned int channel = 0; channel < num_channels; channel++) {
        stft_result_buffer_db[channel].resize(num_stft_frames);
        for (uint64_t fft_frame = 0; fft_frame < num_stft_frames; fft_frame++) {
            stft_result_buffer_db[channel][fft_frame].resize(num_bins);
        }
    }

    initialized = true;
}

void SpectrogramSTFT::calculate_stft() {
    if (!initialized) {
        std::cerr << "SpectrogramSTFT::calculate_stft() invoked in invalid state." << std::endl;
        return;
    }

    std::vector<float> input_buffer(fft_size);
    std::vector<std::complex<float>> output_buffer(num_bins);

    const pocketfft::shape_t shape = {fft_size};
    const pocketfft::stride_t stride_in = {sizeof(float)};
    const pocketfft::stride_t stride_out = {sizeof(std::complex<float>)};
    const pocketfft::shape_t axis = {0};
    const float no_scale = 1.0f;

    for (unsigned int channel = 0; channel < num_channels; channel++) {
        const auto& samples = raw_data->data[channel];

        for (uint64_t current_fft_frame = 0; current_fft_frame < num_stft_frames; current_fft_frame++) {
            const uint64_t start_sample = current_fft_frame * hop_size;

            for (uint64_t i = 0; i < fft_size; i++) {
                const uint64_t sample_index = start_sample + i;
                const float sample = (sample_index >= raw_num_frames) ? 0.0f : samples[sample_index];
                input_buffer[i] = sample; // TODO: Add windowing here
            }

            pocketfft::r2c(
                shape,
                stride_in,
                stride_out,
                axis,
                pocketfft::FORWARD,
                input_buffer.data(),
                output_buffer.data(),
                no_scale
            );

            auto& result_frame = stft_result_buffer_db[channel][current_fft_frame];
            for (uint64_t i = 0; i < result_frame.size(); i++) {
                const float magnitude = std::abs(output_buffer[i]); // TODO: Apply window adjustment gain here
                const float db = 20.0f * std::log10(std::max(magnitude, EPSILON));
                result_frame[i] = std::max(db, MIN_DB);
            }
        }
    }

    calculated = true;
}