//
// Created by williamh on 12/23/26.
//

#include "WaveformMipmap.h"

#include <algorithm>
#include <cmath>

#include "RawAudioData.h"

WaveformMipmap::WaveformMipmap() : scale_factor(1), raw_num_frames(0), num_levels(1), num_channels(1) {}

void WaveformMipmap::init(const RawAudioData& samples, unsigned int scale_factor) {
    this->scale_factor = scale_factor;

    num_channels = samples.data.size();
    raw_num_frames = (num_channels > 0) ? samples.data[0].size() : 0;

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

    // Deep copy the given sample data (avoids dereferencing an invalid pointer to the raw sample data if the
    // loader thread that originally loaded the RawAudioData struct joins)
    raw_data.data.resize(num_channels);
    for (unsigned int i = 0; i < num_channels; i++) {
        raw_data.data[i].resize(raw_num_frames);
        for (uint64_t j = 0; j < raw_num_frames; j++) {
            raw_data.data[i][j] = samples.data[i][j];
        }
    }
    raw_data.sample_rate = samples.sample_rate;
}

void WaveformMipmap::calculate_mipmap() {
    for (unsigned int i = 0; i < num_levels; i++) {
        const auto& current_level_info = level_info[i];
        for (unsigned int j = 0; j < num_channels; j++) {
            for (unsigned int k = 0; k < current_level_info.num_buckets; k++) {
                const auto begin_it = raw_data.data[j].begin() + current_level_info.num_buckets * k;
                const auto end_it = begin_it + current_level_info.num_elements_per_bucket;
                const auto [min_it, max_it] = std::minmax_element(begin_it, end_it);

                mipmap[i][j].emplace_back( *min_it, *max_it);
            }
        }
    }
}