# libSceHmd2

## add Silent stubs

- [sceHmd2ReprojectionBeginFrame, sceHmd2ReprojectionDisableMirroring, sceHmd2ReprojectionDisableVrMode, sceHmd2ReprojectionEnableMirroring, sceHmd2ReprojectionSetMirroringOption and sceHmd2ReprojectionSetRenderConfig with an OpenXR headset](../../../core/libs/prx/libSceHmd2/Export.cpp) (libSceHmd2) - with `APS5_OPENXR` and a runtime that reports a headset they return 0 inside a reprojection session without acting on their arguments, which PPSA05666 needs to finish its PS VR2 set-up; the OpenXR runtime does the reprojection and the title's mirroring buffer is not written. Their console answers inside a session are not measured. Otherwise they still throw

## add Functional

- [sceHmd2Initialize and sceHmd2GetDeviceInformation with an OpenXR headset](../../../core/libs/prx/libSceHmd2/Export.cpp) (libSceHmd2) - with `APS5_OPENXR` and a runtime that reports a headset, `sceHmd2Initialize` succeeds without reading its parameter, and the device status is 0 while the session runs. PPSA05666 opens the headset only for status 0; the other status values are not known

# libSceVideoOut

## add Functional

- [sceVideoOutOpen, bus 0x20 with an OpenXR session](../../../core/libs/prx/libSceVideoOut/src/Output.cpp) (libSceVideoOut) - opens as handle 4 while a headset session runs; the console's handle value is not measured
- [sceVideoOutRegisterBuffers2, category 16](../../../core/libs/prx/libSceVideoOut/src/Buffer.cpp) (libSceVideoOut) - the HMD2 buffer layout is recovered from PPSA05666 only: `data` points to a record pointer and the count 2, and the image address is the first eye record's first 64 bits shifted right by 24. The second eye's record is not read; in PPSA05666 both eyes share one image
