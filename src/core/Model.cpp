// Owner: Member 1
//
// The only job of this file is to compile stb_image's implementation exactly
// once for the whole program. reference/lab4/model.h did this inside the
// header, which works there because the lab builds a single .cpp. Here several
// members include core/Model.h, so the implementation has to live in one .cpp
// or the linker reports every stb function as defined more than once.

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
