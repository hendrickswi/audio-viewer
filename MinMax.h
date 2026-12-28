//
// Created by williamh on 12/27/26.
//

#ifndef AUDIO_VIEWER_MINMAX_H
#define AUDIO_VIEWER_MINMAX_H
#include <iostream>

template <typename T>
class MinMax {
private:
    T min;
    T max;
    bool initialized;

public:
    MinMax() : min{}, max{}, initialized(false) {}
    MinMax(T min, T max) : min(min), max(max), initialized(true) {}

    void update(const T& val) {
        if (!initialized) {
            min = val;
            max = val;
            initialized = true;
        } else {
            if (val < min) min = val;
            if (val > max) max = val;
        }
    }

    void reset() {
        initialized = false;
    }

    T get_min() const {
        if (!initialized) {
            std::cerr << "WaveformMipmap::get_min() called before this object has seen any values";
        }

        return min;
    }

    T get_max() const {
        if (!initialized) {
            std::cerr << "WaveformMipmap::get_max() called before this object has seen any values";
        }

        return max;
    }
};


#endif //AUDIO_VIEWER_MINMAX_H