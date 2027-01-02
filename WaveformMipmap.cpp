//
// Created by williamh on 12/23/26.
//

#include "WaveformMipmap.h"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <utility>

#include "RawAudioData.h"

WaveformMipmap::WaveformMipmap()
    : raw_data(nullptr),
    scale_factor(0),
    raw_num_frames(0),
    num_levels(0),
    num_channels(0),
    initialized(false),
    calculated(false) {}

uint64_t WaveformMipmap::get_raw_num_frames() const {
    return raw_num_frames;
}

unsigned int WaveformMipmap::get_scale_factor() const {
    return scale_factor;
}

unsigned int WaveformMipmap::get_num_levels() const {
    return num_levels;
}

unsigned int WaveformMipmap::get_num_channels() const {
    return num_channels;
}

bool WaveformMipmap::is_valid() const {
    return initialized;
}

unsigned int WaveformMipmap::get_sample_rate() const {
    return raw_data->sample_rate;
}

uint64_t WaveformMipmap::get_num_elements_per_bucket(int level) const {
    if (!initialized) {
        std::cerr << "WaveformMipmap::get_num_elements_per_bucket(int level) invoked in invalid state." << std::endl;
        return 0;
    }

    if (level >= num_levels) {
        std::cerr << "Invalid 'level' parameter in WaveformMipmap::get_num_elements_per_bucket(unsigned int level)" << std::endl;
        return 0;
    }

    if (level < 0) {
        return 1;
    }

    return level_info[level].num_elements_per_bucket;
}

uint64_t WaveformMipmap::get_num_buckets(int level) const {
    if (!initialized) {
        std::cerr << "WaveformMipmap::get_num_buckets(int level) invoked in invalid state." << std::endl;
        return 0;
    }

    if (level >= num_levels) {
        std::cerr << "Invalid 'level' parameter in WaveformMipmap::get_num_buckets(unsigned int level)" << std::endl;
        return 0;
    }

    if (level < 0) {
        return raw_num_frames;
    }

    return level_info[level].num_buckets;
}

MinMax<float> WaveformMipmap::get_bucket(int level, unsigned int channel, uint64_t bucket_index) const {
    if (!calculated) {
        std::cerr << "WaveformMipmap::get_bucket() invoked in invalid state.";
        return {};
    }

    // Parameter validation
    if (level >= num_levels) {
        std::cerr << "Invalid 'level' parameter in "
                     "WaveformMipmap::get_bucket(unsigned int level, unsigned int channel, uint64_t bucket_index)";
        return {};
    }

    if (channel >= num_channels) {
        std::cerr << "Invalid 'channel' parameter in "
                     "WaveformMipmap::get_bucket(unsigned int level, unsigned int channel, uint64_t bucket_index)";
        return {};
    }

    if (level < 0) {
        if (bucket_index >= raw_num_frames) {
            std::cerr << "Invalid 'bucket_index' parameter in "
                     "WaveformMipmap::get_bucket(unsigned int level, unsigned int channel, uint64_t bucket_index)";
            return {};
        }

        const float sample = raw_data->data[channel][bucket_index];
        return {sample, sample};
    }

    if (bucket_index >= level_info[level].num_buckets) {
        std::cerr << "Invalid 'bucket_index' parameter in "
                     "WaveformMipmap::get_bucket(unsigned int level, unsigned int channel, uint64_t bucket_index)";
        return {};
    }

    return mipmap[level][channel][bucket_index];
}

void WaveformMipmap::init(std::shared_ptr<RawAudioData> raw_data_shared_ptr, unsigned int scale_factor) {
    if (!raw_data_shared_ptr) {
        std::cerr << "raw_data_shared_ptr is null in WaveformMipmap::init(std::shared_ptr<RawAudioData> raw_data_shared_ptr, unsigned int scale_factor)" << std::endl;
        return;
    }

    raw_data = std::move(raw_data_shared_ptr);
    this->scale_factor = scale_factor;
    num_channels = raw_data->data.size();
    raw_num_frames = (num_channels > 0) ? raw_data->data[0].size() : 0;

    // Determine the number of mipmap levels required for this scale_factor and the given RawAudioData
    num_levels = 0;
    if (raw_num_frames >= scale_factor && scale_factor >= 2) {
        const double log_result = std::log(static_cast<double>(raw_num_frames)) / std::log(static_cast<double>(scale_factor));
        num_levels = static_cast<unsigned int>(std::floor(log_result));
    }

    // Reserve/resize the mipmap appropriately
    mipmap.resize(num_levels);
    uint64_t level_buckets = raw_num_frames;
    uint64_t elements_per_bucket = 1;
    for (unsigned int i = 0; i < num_levels; i++) {
        // Determine number of buckets on this mipmap level
        bool extraBucket = level_buckets % scale_factor != 0;
        level_buckets /= scale_factor;
        level_buckets += extraBucket ? 1 : 0;
        elements_per_bucket = elements_per_bucket * scale_factor;

        // Record information on this level for easier access later
        level_info[i].num_buckets = level_buckets;
        level_info[i].num_elements_per_bucket = elements_per_bucket;

        mipmap[i].resize(num_channels);
        for (unsigned int j = 0; j < num_channels; j++) {
            mipmap[i][j].resize(level_buckets);
        }
    }

    initialized = true;
}

void WaveformMipmap::calculate_mipmap() {
    if (!initialized) {
        std::cerr << "WaveformMipmap::calculate_mipmap() invoked in invalid state.";
        return;
    }

    for (unsigned int i = 0; i < num_levels; i++) {
        const auto& current_level_info = level_info[i];
        for (unsigned int j = 0; j < num_channels; j++) {
            for (unsigned int k = 0; k < current_level_info.num_buckets; k++) {
                const auto begin_it = raw_data->data[j].begin() + current_level_info.num_buckets * k;
                const auto end_it = begin_it + current_level_info.num_elements_per_bucket;
                const auto [min_it, max_it] = std::minmax_element(begin_it, end_it);

                mipmap[i][j].emplace_back( *min_it, *max_it);
            }
        }
    }

    calculated = true;
}