//
// Created by williamh on 12/23/26.
//

#ifndef AUDIO_VIEWER_WAVEFORMMIPMAP_H
#define AUDIO_VIEWER_WAVEFORMMIPMAP_H
#include <cstdint>
#include <vector>

#include "MinMax.h"
#include "RawAudioData.h"

struct MipMapLevelInfo {
    unsigned int num_buckets;
    unsigned int num_elements_per_bucket;

    MipMapLevelInfo() {
        num_buckets = 0;
        num_elements_per_bucket = 0;
    }
};

class WaveformMipmap {
private:
    unsigned int scale_factor;
    RawAudioData raw_data;
    uint64_t raw_num_frames;
    std::vector<std::vector<std::vector<MinMax<float>>>> mipmap;
    std::vector<MipMapLevelInfo> level_info;
    unsigned int num_levels;
    unsigned int num_channels;

public:
    WaveformMipmap();

    void init(const RawAudioData& samples, unsigned int scale_factor);
    void calculate_mipmap();

};


#endif //AUDIO_VIEWER_WAVEFORMMIPMAP_H