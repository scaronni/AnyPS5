#ifndef CORE_LIBS_PRX_LIBSCEAGCDRIVER_EXECUTION_INCLUDE_HMDOUTPUT_HPP
#define CORE_LIBS_PRX_LIBSCEAGCDRIVER_EXECUTION_INCLUDE_HMDOUTPUT_HPP

#include "prx/libSceAgcDriver/Execution/include/DisplayBuffer.hpp"
#include <cstdint>

namespace AgcDriver::Hmd {

inline constexpr std::uint32_t MaxBuffers = 8;

inline constexpr float TanOut = 1.84177089f;
inline constexpr float TanIn = 0.947190642f;
inline constexpr float TanTop = 1.32898104f;
inline constexpr float TanBottom = 1.32898104f;

void SetMonoscopic(bool enabled);
bool Monoscopic();

void RegisterBuffer(std::uint32_t index, const DisplayBuffer& buffer);
void Submit(std::uint32_t index);
bool Latest(DisplayBuffer& buffer);

}

extern "C" void AgcDriverHmdRegisterBuffer_nid_no_patch(std::uint32_t index, const AgcDriver::DisplayBuffer* buffer);
extern "C" void AgcDriverHmdSubmit_nid_no_patch(std::uint32_t index);
extern "C" void AgcDriverHmdSetMonoscopic_nid_no_patch(bool enabled);

#endif
