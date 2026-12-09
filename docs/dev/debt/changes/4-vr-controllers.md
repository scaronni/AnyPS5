# libScePad

## add Silent stubs

- [VR controller trigger effects and vibration mode with an OpenXR session](../../../core/libs/prx/libScePad/Export.cpp) (libScePad) - on a VR handle, `scePadVrControllerSetTriggerEffect`, `scePadVrControllerSetTriggerEffects` and `scePadVrControllerSetVibrationMode` return 0 without an effect, and `scePadVrControllerGetTriggerEffectState` and `scePadVrControllerGetTriggerEffectStates` return 0 without writing the states: OpenXR has no trigger effects

## add Functional

- [VR controllers with an OpenXR session](../../../core/libs/prx/libScePad/Export.cpp) (libScePad) - while a headset session runs, `scePadOpen` types 3 and 4 open the left and right controller as handles 0x40 and 0x41, which are not the console's values, and both are reported connected. The button bits are the ones PPSA05666 tests; the grip and trigger thresholds are chosen, and the touch fields, acceleration and angular velocity stay 0. Without a tracked controller the first pad stands in for both. `scePadVrControllerReadCombinedState` answers an invalid handle

# libSceVrTracker2

## add Functional

- [libSceVrTracker2 with an OpenXR session](../../../core/libs/prx/libSceVrTracker2/Export.cpp) (libSceVrTracker2) - while a headset session runs, `sceVrTracker2Initialize` succeeds and `sceVrTracker2GetResult` reports the headset (0x0e010000) and the two VR pad handles. The 0x1a8-byte result layout is recovered from PPSA05666 only: a tracking state of 2 at 0x0c, the requested timestamp at 0x10, a valid flag at 0x18, two qualities of 100 at 0x1c and five poses from 0x60; velocities are left 0, and the requested timestamp is not used for prediction. `sceVrTracker2ResetLocalCoordinate` for the headset recenters on its position and yaw. The remaining exports still answer not initialized and log their name once
