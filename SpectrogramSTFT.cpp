//
// Created by williamh on 12/31/26.
//

#include "SpectrogramSTFT.h"

#include <iostream>

#include "external/pocketfft_hdronly.h"

SpectrogramSTFT::SpectrogramSTFT(std::shared_ptr<RawAudioData> raw_data_shared_ptr, unsigned int fft_size, unsigned int hop_size)
    : raw_data(std::move(raw_data_shared_ptr)),
    fft_size(fft_size),
    hop_size(hop_size),
    raw_num_frames(0),
    num_channels(0),
    initialized(false),
    calculated(true),
    num_bins(0),
    num_stft_frames(0) {}

void SpectrogramSTFT::init() {
    // TODO: Implement this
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

        for (uint64_t current_stft_frame = 0; current_stft_frame < num_stft_frames; current_stft_frame++) {
            const uint64_t start_sample = current_stft_frame * hop_size;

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

            // TODO: Store results of pcoketfft::r2c() in private vector here
        }
    }

    calculated = true;
}