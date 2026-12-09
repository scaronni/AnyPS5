# libSceHmd2

## add Functional

- [sceHmd2ReprojectionSetParam with an OpenXR session](../../../core/libs/prx/libSceHmd2/Export.cpp) (libSceHmd2) - shows the buffer set it names in the headset and returns 0; the frame id and the parameter's poses, depth and overlay layers are not read. The picture is submitted with the default field of view of `sceHmd2GetFieldOfViewWithoutHandle`. `sceHmd2ReprojectionSetRenderConfig` flag 0 is taken as monoscopic because PPSA05666 sets it while only the left eye is drawn; the left picture is then shown to both eyes
