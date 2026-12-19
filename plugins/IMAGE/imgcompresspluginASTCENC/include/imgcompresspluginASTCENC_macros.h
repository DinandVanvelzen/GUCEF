/*
 *  imgcompresspluginASTCENC: Image compressor "astcenc": ASTC 4x4 to 12x12 with the Arm ASTC encoder
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef GUCEF_IMGCOMPRESSPLUGINASTCENC_MACROS_H
#define GUCEF_IMGCOMPRESSPLUGINASTCENC_MACROS_H

#ifndef GUCEF_IMAGE_MACROS_H
#include "gucefIMAGE_macros.h"
#define GUCEF_IMAGE_MACROS_H
#endif /* GUCEF_IMAGE_MACROS_H ? */

#ifndef GUCEF_IMGCOMPRESSPLUGINASTCENC_CONFIG_H
#include "imgcompresspluginASTCENC_config.h"
#define GUCEF_IMGCOMPRESSPLUGINASTCENC_CONFIG_H
#endif /* GUCEF_IMGCOMPRESSPLUGINASTCENC_CONFIG_H ? */

#undef IMGCOMPRESSPLUGINASTCENC_EXPORTSPEC
#ifdef IMGCOMPRESSPLUGINASTCENC_BUILD_MODULE
  #define IMGCOMPRESSPLUGINASTCENC_EXPORTSPEC GUCEF_EXPORT
#else
  #define IMGCOMPRESSPLUGINASTCENC_EXPORTSPEC GUCEF_IMPORT
#endif /* IMGCOMPRESSPLUGINASTCENC_BUILD_MODULE ? */

#undef IMGCOMPRESSPLUGINASTCENC_PUBLIC_CPP
#ifdef IMGCOMPRESSPLUGINASTCENC_PUBLIC_CPP_CODE
  #define IMGCOMPRESSPLUGINASTCENC_PUBLIC_CPP IMGCOMPRESSPLUGINASTCENC_EXPORTSPEC
#else
  #define IMGCOMPRESSPLUGINASTCENC_PUBLIC_CPP GUCEF_HIDDEN
#endif /* IMGCOMPRESSPLUGINASTCENC_PUBLIC_CPP_CODE ? */

#undef IMGCOMPRESSPLUGINASTCENC_PUBLIC_C
#ifdef IMGCOMPRESSPLUGINASTCENC_PUBLIC_C_CODE
  #define IMGCOMPRESSPLUGINASTCENC_PUBLIC_C IMGCOMPRESSPLUGINASTCENC_EXPORTSPEC
#else
  #define IMGCOMPRESSPLUGINASTCENC_PUBLIC_C GUCEF_HIDDEN
#endif /* IMGCOMPRESSPLUGINASTCENC_PUBLIC_C_CODE ? */

#endif /* GUCEF_IMGCOMPRESSPLUGINASTCENC_MACROS_H ? */
