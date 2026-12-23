//
// Created by williamh on 12/22/26.
//

#ifndef AUDIO_VIEWER_RAWAUDIODATA_H
#define AUDIO_VIEWER_RAWAUDIODATA_H
#include <vector>

struct RawAudioData {
    std::vector<std::vector<float>> data;
    float sample_rate;

    RawAudioData() {
        sample_rate = 0;
    }
};

#endif //AUDIO_VIEWER_RAWAUDIODATA_H