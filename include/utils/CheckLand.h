//
// Created by lenovo on 7/25/26.
//

#pragma once
#include <vector>

namespace stonelocker::utils {
    bool checkland(std::vector<int> location) {
        const int leftLandX = -5; // LEFT-X: This variable must always get lower value than RIGHT-X
        const int rightLandX = 5; // RIGHT-X: This variable must always get higher value than LEFT-X
        const int leftLandZ = -5; // LEFT-Z: This variable must always get lower value than RIGHT-Z
        const int rightLandZ = 5; // RIGHT-Z: This variable must always get higher value than LEFT-Z


        if (location.at(0) >= leftLandX && location.at(0) <= rightLandX
        && location.at(1) >= leftLandZ && location.at(1) <= rightLandZ) {
            return true;
        }
        return false;
    }
}