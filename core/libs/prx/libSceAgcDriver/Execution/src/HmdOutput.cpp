#include "prx/libSceAgcDriver/Execution/include/HmdOutput.hpp"
#include <algorithm>
#include <atomic>
#include <array>
#include <mutex>
#include <optional>

namespace AgcDriver::Hmd {

namespace {

std::mutex mutex;
std::atomic<bool> monoscopic{false};
std::array<std::optional<DisplayBuffer>, MaxBuffers> buffers;
std::optional<std::uint32_t> latest;
std::optional<HeadPoses> headPoses;
std::array<std::optional<AgcDriverHmdController>, 2> controllers;
std::array<std::atomic<float>, 2> haptics{};
std::atomic<bool> recenter{false};
std::atomic<bool> headTracked{false};
std::optional<std::array<float, 3>> gaze;

}

void SetMonoscopic(bool enabled) {
    monoscopic = enabled;
}

bool Monoscopic() {
    return monoscopic;
}

void SetHeadPoses(const HeadPoses& poses) {
    std::lock_guard lock(mutex);
    headPoses = poses;
}

bool GetHeadPoses(HeadPoses& poses) {
    std::lock_guard lock(mutex);
    if (!headPoses) return false;
    poses = *headPoses;
    return true;
}

void SetController(std::uint32_t hand, const AgcDriverHmdController& state) {
    if (hand >= controllers.size()) return;
    std::lock_guard lock(mutex);
    controllers[hand] = state;
}

void SetGaze(const float* direction) {
    std::lock_guard lock(mutex);
    if (direction == nullptr) gaze.reset();
    else gaze = std::array<float, 3>{direction[0], direction[1], direction[2]};
}

bool TakeRecenter() {
    return recenter.exchange(false);
}

bool HeadTracked() {
    return headTracked.load();
}

float TakeHaptic(std::uint32_t hand) {
    return hand < haptics.size() ? haptics[hand].exchange(-1.0f) : -1.0f;
}

void RegisterBuffer(std::uint32_t index, const DisplayBuffer& buffer) {
    if (index >= MaxBuffers) return;
    std::lock_guard lock(mutex);
    buffers[index] = buffer;
}

void Submit(std::uint32_t index) {
    if (index >= MaxBuffers) return;
    std::lock_guard lock(mutex);
    if (buffers[index]) latest = index;
}

bool Latest(DisplayBuffer& buffer) {
    std::lock_guard lock(mutex);
    if (!latest) return false;
    buffer = *buffers[*latest];
    return true;
}

}

extern "C" void AgcDriverHmdRegisterBuffer_nid_no_patch(std::uint32_t index, const AgcDriver::DisplayBuffer* buffer) {
    if (buffer != nullptr) AgcDriver::Hmd::RegisterBuffer(index, *buffer);
}

extern "C" void AgcDriverHmdSubmit_nid_no_patch(std::uint32_t index) {
    AgcDriver::Hmd::Submit(index);
}

extern "C" bool AgcDriverHmdHeadPoses_nid_no_patch(float* out) {
    AgcDriver::Hmd::HeadPoses poses;
    if (out == nullptr || !AgcDriver::Hmd::GetHeadPoses(poses)) return false;
    const AgcDriver::Hmd::Pose* all[3] = {&poses.head, &poses.eyes[0], &poses.eyes[1]};
    for (int i = 0; i < 3; ++i) {
        std::copy_n(all[i]->position, 3, out + i * 7);
        std::copy_n(all[i]->orientation, 4, out + i * 7 + 3);
    }
    return true;
}

extern "C" void AgcDriverHmdSetMonoscopic_nid_no_patch(bool enabled) {
    AgcDriver::Hmd::SetMonoscopic(enabled);
}

extern "C" bool AgcDriverHmdController_nid_no_patch(std::uint32_t hand, AgcDriverHmdController* out) {
    if (out == nullptr || hand >= AgcDriver::Hmd::controllers.size()) return false;
    std::lock_guard lock(AgcDriver::Hmd::mutex);
    if (!AgcDriver::Hmd::controllers[hand]) return false;
    *out = *AgcDriver::Hmd::controllers[hand];
    return true;
}

extern "C" void AgcDriverHmdHaptic_nid_no_patch(std::uint32_t hand, float amplitude) {
    if (hand < AgcDriver::Hmd::haptics.size()) AgcDriver::Hmd::haptics[hand] = amplitude;
}

extern "C" bool AgcDriverHmdGaze_nid_no_patch(float* direction) {
    std::lock_guard lock(AgcDriver::Hmd::mutex);
    if (direction == nullptr || !AgcDriver::Hmd::gaze) return false;
    std::copy_n(AgcDriver::Hmd::gaze->begin(), 3, direction);
    return true;
}

extern "C" void AgcDriverHmdRecenter_nid_no_patch() {
    AgcDriver::Hmd::recenter.store(true);
}

extern "C" void AgcDriverHmdTrackHead_nid_no_patch(bool tracked) {
    AgcDriver::Hmd::headTracked.store(tracked);
}
