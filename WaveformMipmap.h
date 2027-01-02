//
// Created by williamh on 12/23/26.
//

#ifndef AUDIO_VIEWER_WAVEFORMMIPMAP_H
#define AUDIO_VIEWER_WAVEFORMMIPMAP_H
#include <cstdint>
#include <memory>
#include <vector>

#include "MinMax.h"
#include "RawAudioData.h"

struct MipMapLevelInfo {
    uint64_t num_buckets;
    uint64_t num_elements_per_bucket;

    MipMapLevelInfo() {
        num_buckets = 0;
        num_elements_per_bucket = 0;
    }
};

class WaveformMipmap {
private:
    std::shared_ptr<RawAudioData> raw_data;
    uint64_t raw_num_frames;
    std::vector<std::vector<std::vector<MinMax<float>>>> mipmap;
    std::vector<MipMapLevelInfo> level_info;
    unsigned int scale_factor;
    unsigned int num_levels;
    unsigned int num_channels;
    bool initialized;
    bool calculated;

public:
    WaveformMipmap();

    // Public accessor methods
    [[nodiscard]] uint64_t get_raw_num_frames() const;
    [[nodiscard]] unsigned int get_scale_factor() const;
    [[nodiscard]] unsigned int get_num_levels() const;
    [[nodiscard]] unsigned int get_num_channels() const;
    [[nodiscard]] bool is_valid() const;
    [[nodiscard]] unsigned int get_sample_rate() const;
    [[nodiscard]] uint64_t get_num_elements_per_bucket(int level) const;
    [[nodiscard]] uint64_t get_num_buckets(int level) const;
    [[nodiscard]] MinMax<float> get_bucket(int level, unsigned int channel, uint64_t bucket_index) const;

    // Public mutator methods
    void init(std::shared_ptr<RawAudioData> raw_data_shared_ptr, unsigned int scale_factor = 2);
    void calculate_mipmap();
};


#endif //AUDIO_VIEWER_WAVEFORMMIPMAP_H