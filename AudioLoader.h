//
// Created by williamh on 12/22/26.
//

#ifndef AUDIO_VIEWER_AUDIOLOADER_H
#define AUDIO_VIEWER_AUDIOLOADER_H
#include <cstdint>
#include <string>

#include "RawAudioData.h"

class AudioLoader final {
private:
    static void populateAudioDataStruct(RawAudioData* out_data, const float* raw_data, unsigned int num_channels,
        uint64_t num_frames, unsigned int sample_rate);
    static RawAudioData load_wav(const std::string& file_path);
    static RawAudioData load_FLAC(const std::string& file_path);
    static RawAudioData load_mp3(const std::string& file_path);

public:
    AudioLoader() = delete;
    AudioLoader(const AudioLoader&) = delete;

    AudioLoader& operator=(const AudioLoader&) = delete;

    static RawAudioData load(const std::string& file_path);
};


#endif //AUDIO_VIEWER_AUDIOLOADER_H