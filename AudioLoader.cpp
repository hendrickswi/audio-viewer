//
// Created by williamh on 12/22/26.
//

#include "AudioLoader.h"
#include <iostream>

extern "C" {
#define DR_WAV_IMPLEMENTATION
#include "external/dr_wav.h"
#define DR_FLAC_IMPLEMENTATION
#include "external/dr_flac.h"
#define DR_MP3_IMPLEMENTATION
#include "external/dr_mp3.h"
}

void AudioLoader::populateAudioDataStruct(RawAudioData* out_data, const float* raw_data, const unsigned int num_channels,
    const uint64_t num_frames, const unsigned int sample_rate) {

    out_data->data.resize(num_channels);
    for (int i = 0; i < num_channels; i++) {
        out_data->data[i].clear();
        out_data->data[i].reserve(num_frames);
    }

    int prev_channel = -1;
    for (unsigned int i = 0; i < num_frames * num_channels; i++) {
        const int current_channel = prev_channel + 1;
        out_data->data[current_channel].push_back(raw_data[i]);
        prev_channel = (current_channel + 1 >= num_channels) ? 0 : current_channel;
    }
    out_data->sample_rate = sample_rate;
}

AudioLoader::AudioLoader() = default;

RawAudioData AudioLoader::load_wav(const std::string& file_path) {
    RawAudioData ret;

    unsigned int channels = 0;
    unsigned int sample_rate = 0;
    drwav_uint64 total_pcm_frame_count = 0;

    float* data = drwav_open_file_and_read_pcm_frames_f32(file_path.c_str(), &channels,
        &sample_rate, &total_pcm_frame_count, nullptr);

    if (data == nullptr) {
        std::cerr << "Could not open file " << file_path << std::endl;
        return ret;
    }

    populateAudioDataStruct(&ret, data, channels, static_cast<uint64_t>(total_pcm_frame_count), sample_rate);
    drwav_free(data, nullptr);
    return ret;
}

RawAudioData AudioLoader::load_FLAC(const std::string& file_path) {
    RawAudioData ret;

    unsigned int channels = 0;
    unsigned int sample_rate = 0;
    drflac_uint64 total_pcm_frame_count = 0;

    float* data = drflac_open_file_and_read_pcm_frames_f32(file_path.c_str(), &channels,
        &sample_rate, &total_pcm_frame_count, nullptr);

    if (data == nullptr) {
        std::cerr << "Could not open file " << file_path << std::endl;
        return ret;
    }

    populateAudioDataStruct(&ret, data, channels, static_cast<uint64_t>(total_pcm_frame_count), sample_rate);
    drflac_free(data, nullptr);
    return ret;
}

RawAudioData AudioLoader::load_mp3(const std::string& file_path) {
    RawAudioData ret;

    drmp3_config config;
    drmp3_uint64 total_pcm_frame_count = 0;

    float* data = drmp3_open_file_and_read_pcm_frames_f32(file_path.c_str(), &config,
        &total_pcm_frame_count, nullptr);

    if (data == nullptr) {
        std::cerr << "Could not open file " << file_path << std::endl;
        return ret;
    }

    populateAudioDataStruct(&ret, data, config.channels, static_cast<uint64_t>(total_pcm_frame_count), config.sampleRate);
    drmp3_free(data, nullptr);
    return ret;
}