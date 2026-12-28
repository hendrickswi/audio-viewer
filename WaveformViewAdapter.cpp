//
// Created by williamh on 12/27/26.
//

#include "WaveformViewAdapter.h"

#include <iostream>

#include "WaveformMipmap.h"

WaveformViewAdapter::WaveformViewAdapter(WaveformMipmap* mipmap) {
    this->mipmap = mipmap;
}

WaveformViewAdapter::~WaveformViewAdapter() {
    delete mipmap; // Allocated by loader thread which has already join()'ed
}

bool WaveformViewAdapter::get_view(unsigned int channel, uint64_t start_frame,
    uint64_t end_frame, uint64_t target_num_buckets, std::vector<MinMax<float>>* out_buckets) {

    if (!mipmap) {
        std::cout << "Internal 'mipmap' variable is nullptr during WaveformViewAdapter::get_view(). "
                     "Was nullptr passed during instantiation?" << std::endl;
        return false;
    }

    // Parameter validation
    if (!mipmap->is_valid()) {
        std::cout << "Internal 'mipmap' is not in valid state during WaveformViewAdapter::get_view()." << std::endl;
        return false;
    }

    if (channel >= mipmap->get_num_channels()) {
        std::cout << "Invalid 'channel' parameter in WaveformViewAdapter::get_view(unsigned int channel, uint64_t start_frame, "
                     "uint64_t end_frame, uint64_t target_num_buckets, std::vector<MinMax<float>>* out_buckets)" << std::endl;
        return false;
    }

    if (start_frame >= mipmap->get_raw_num_frames() || start_frame >= end_frame) {
        std::cout << "Invalid 'start_frame' parameter in WaveformViewAdapter::get_view(unsigned int channel, uint64_t start_frame, "
                     "uint64_t end_frame, uint64_t target_num_buckets, std::vector<MinMax<float>>* out_buckets)" << std::endl;
        return false;
    }

    if (end_frame >= mipmap->get_raw_num_frames()) {
        std::cout << "'end_frame' parameter in WaveformViewAdapter::get_view(unsigned int channel, uint64_t start_frame, "
                     "uint64_t end_frame, uint64_t target_num_buckets, std::vector<MinMax<float>>* out_buckets) is greater than"
                     "total number of frames for this WaveformMipmap. Will run with clamped end_frame value." << std::endl;
        end_frame = std::min(end_frame, mipmap->get_raw_num_frames());
    }

    if (!out_buckets) {
        std::cout << "'out_buckets' parameter is nullptr in WaveformViewAdapter::get_view(unsigned int channel, uint64_t start_frame, "
                     "uint64_t end_frame, uint64_t target_num_buckets, std::vector<MinMax<float>>* out_buckets)" << std::endl;
        return false;
    }

    const uint64_t frames = end_frame - start_frame;
    const long double target_frames_per_bucket = static_cast<long double>(frames) / static_cast<long double>(target_num_buckets);

    // Determine the mipmap level to be used
    int level = -1;
    for (unsigned int i = 0; i < mipmap->get_num_levels(); i++) {
        if (mipmap->get_num_elements_per_bucket(i) <= target_frames_per_bucket) {
            level = i;
        } else {
            break; // This is safe because get_num_elements_per_bucket(i) will only increase as i increases.
        }
    }

    const uint64_t actual_frames_per_bucket = mipmap->get_num_elements_per_bucket(level);
    const uint64_t start_bucket = start_frame / actual_frames_per_bucket;
    const uint64_t raw_end_bucket = (end_frame + actual_frames_per_bucket - 1) / actual_frames_per_bucket;
    const uint64_t end_bucket = std::min(raw_end_bucket, mipmap->get_num_buckets(level));

    const uint64_t num_buckets = (end_bucket > start_bucket) ? (end_bucket - start_bucket) : 0;
    out_buckets->resize(num_buckets);

    // Fill buffer with the mipmap data
    for (uint64_t i = 0; i < num_buckets; ++i) {
        (*out_buckets)[i] = mipmap->get_bucket(level, channel, start_bucket + i);
    }

    return true;
}