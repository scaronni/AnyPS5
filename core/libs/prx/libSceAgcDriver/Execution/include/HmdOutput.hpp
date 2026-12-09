#ifndef CORE_LIBS_PRX_LIBSCEAGCDRIVER_EXECUTION_INCLUDE_HMDOUTPUT_HPP
#define CORE_LIBS_PRX_LIBSCEAGCDRIVER_EXECUTION_INCLUDE_HMDOUTPUT_HPP

#include "prx/libSceAgcDriver/Execution/include/DisplayBuffer.hpp"
#include <cstdint>

struct AgcDriverHmdController {
    std::uint32_t tracked;
    std::uint32_t buttons;
    float grip[7];
    float aim[7];
    float trigger;
    float squeeze;
    float stick[2];
};

namespace AgcDriver::Hmd {

inline constexpr std::uint32_t MaxBuffers = 8;

inline constexpr float TanOut = 1.84177089f;
inline constexpr float TanIn = 0.947190642f;
inline constexpr float TanTop = 1.32898104f;
inline constexpr float TanBottom = 1.32898104f;

struct Pose {
    float position[3];
    float orientation[4];
};

struct HeadPoses {
    Pose head;
    Pose eyes[2];
};

void SetMonoscopic(bool enabled);
bool Monoscopic();

inline constexpr std::uint32_t ControllerPrimary = 1;
inline constexpr std::uint32_t ControllerSecondary = 2;
inline constexpr std::uint32_t ControllerStickClick = 4;
inline constexpr std::uint32_t ControllerMenu = 8;
inline constexpr std::uint32_t ControllerBumper = 16;
inline constexpr std::uint32_t ControllerFaceUp = 32;
inline constexpr std::uint32_t ControllerFaceDown = 64;

void SetHeadPoses(const HeadPoses& poses);
bool GetHeadPoses(HeadPoses& poses);
void SetController(std::uint32_t hand, const ::AgcDriverHmdController& state);
void SetGaze(const float* direction);
float TakeHaptic(std::uint32_t hand);
bool TakeRecenter();
bool HeadTracked();

void RegisterBuffer(std::uint32_t index, const DisplayBuffer& buffer);
void Submit(std::uint32_t index);
bool Latest(DisplayBuffer& buffer);

}

extern "C" void AgcDriverHmdRegisterBuffer_nid_no_patch(std::uint32_t index, const AgcDriver::DisplayBuffer* buffer);
extern "C" void AgcDriverHmdSubmit_nid_no_patch(std::uint32_t index);
extern "C" void AgcDriverHmdSetMonoscopic_nid_no_patch(bool enabled);

extern "C" bool AgcDriverHmdController_nid_no_patch(std::uint32_t hand, AgcDriverHmdController* out);
extern "C" void AgcDriverHmdHaptic_nid_no_patch(std::uint32_t hand, float amplitude);
extern "C" bool AgcDriverHmdGaze_nid_no_patch(float* direction);
extern "C" bool AgcDriverHmdHeadPoses_nid_no_patch(float* out);
extern "C" void AgcDriverHmdRecenter_nid_no_patch();
extern "C" void AgcDriverHmdTrackHead_nid_no_patch(bool tracked);

#endif
