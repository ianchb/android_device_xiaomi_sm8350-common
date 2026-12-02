/*
 * Copyright (C) 2024 LibreMobileOS Foundation
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include "CameraProviderExtension.h"

#include <fstream>
#include <unistd.h>

static std::string getFlashLedDirectory() {
    const std::string bus = "/sys/devices/platform/soc/c440000.qcom,spmi/spmi-0/";
    const std::string leds = "/c440000.qcom,spmi:qcom,pm8350c@2:qcom,flash_led@ee00/leds/";
    const auto directory = bus + "0-02" + leds;
    if (access((directory + "led:torch_0/brightness").c_str(), F_OK) == 0)
        return directory;
    return bus + "spmi0-02" + leds;
}

/**
 * Write value to path and close file.
 */
template <typename T>
static void set(const std::string& path, const T& value) {
    std::ofstream file(path);
    file << value;
}

/**
 * Read value from the path and close file.
 */
template <typename T>
static T get(const std::string& path, const T& def) {
    std::ifstream file(path);
    T result;

    file >> result;
    return file.fail() ? def : result;
}

bool supportsTorchStrengthControlExt() {
    return true;
}

bool supportsSetTorchModeExt() {
    return false;
}

int32_t getTorchDefaultStrengthLevelExt() {
    return 50;
}

int32_t getTorchMaxStrengthLevelExt() {
    return 500;
}

int32_t getTorchStrengthLevelExt() {
    return get(getFlashLedDirectory() + "led:torch_0/brightness", 0);
}

void setTorchStrengthLevelExt(int32_t torchStrength, bool enabled) {
    const auto directory = getFlashLedDirectory();
    const auto toggle = directory + "led:switch_0/brightness";
    set(toggle, 0);
    set(directory + "led:torch_0/brightness", torchStrength);
    if (enabled)
        set(toggle, 255);
}

void setTorchModeExt(bool enabled) {
    int32_t strength = getTorchDefaultStrengthLevelExt();
    setTorchStrengthLevelExt(enabled ? strength : 0, enabled);
}
