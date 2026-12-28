//
// Created by williamh on 12/27/26.
//

#ifndef AUDIO_VIEWER_WAVEFORMVIEWADAPTER_H
#define AUDIO_VIEWER_WAVEFORMVIEWADAPTER_H
#include <cstdint>
#include <vector>

#include "MinMax.h"


class WaveformMipmap;

class WaveformViewAdapter {
private:
    WaveformMipmap* mipmap;
public:
    explicit WaveformViewAdapter(WaveformMipmap* mipmap);
    ~WaveformViewAdapter();

    bool get_view(unsigned int channel, uint64_t start_frame, uint64_t end_frame, uint64_t target_num_buckets,
        std::vector<MinMax<float>>* out_buckets);

};


#endif //AUDIO_VIEWER_WAVEFORMVIEWADAPTER_H