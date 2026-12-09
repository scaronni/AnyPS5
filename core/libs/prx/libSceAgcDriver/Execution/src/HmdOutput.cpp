#include "prx/libSceAgcDriver/Execution/include/HmdOutput.hpp"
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

}

void SetMonoscopic(bool enabled) {
    monoscopic = enabled;
}

bool Monoscopic() {
    return monoscopic;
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

extern "C" void AgcDriverHmdSetMonoscopic_nid_no_patch(bool enabled) {
    AgcDriver::Hmd::SetMonoscopic(enabled);
}
