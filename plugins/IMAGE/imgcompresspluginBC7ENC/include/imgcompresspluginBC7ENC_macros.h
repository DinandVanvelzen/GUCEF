/*
 *  imgcompresspluginBC7ENC: Image compressor "bc7enc": BC7 with bc7enc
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

#ifndef GUCEF_IMGCOMPRESSPLUGINBC7ENC_MACROS_H
#define GUCEF_IMGCOMPRESSPLUGINBC7ENC_MACROS_H

#ifndef GUCEF_IMAGE_MACROS_H
#include "gucefIMAGE_macros.h"
#define GUCEF_IMAGE_MACROS_H
#endif /* GUCEF_IMAGE_MACROS_H ? */

#ifndef GUCEF_IMGCOMPRESSPLUGINBC7ENC_CONFIG_H
#include "imgcompresspluginBC7ENC_config.h"
#define GUCEF_IMGCOMPRESSPLUGINBC7ENC_CONFIG_H
#endif /* GUCEF_IMGCOMPRESSPLUGINBC7ENC_CONFIG_H ? */

#undef IMGCOMPRESSPLUGINBC7ENC_EXPORTSPEC
#ifdef IMGCOMPRESSPLUGINBC7ENC_BUILD_MODULE
  #define IMGCOMPRESSPLUGINBC7ENC_EXPORTSPEC GUCEF_EXPORT
#else
  #define IMGCOMPRESSPLUGINBC7ENC_EXPORTSPEC GUCEF_IMPORT
#endif /* IMGCOMPRESSPLUGINBC7ENC_BUILD_MODULE ? */

#undef IMGCOMPRESSPLUGINBC7ENC_PUBLIC_CPP
#ifdef IMGCOMPRESSPLUGINBC7ENC_PUBLIC_CPP_CODE
  #define IMGCOMPRESSPLUGINBC7ENC_PUBLIC_CPP IMGCOMPRESSPLUGINBC7ENC_EXPORTSPEC
#else
  #define IMGCOMPRESSPLUGINBC7ENC_PUBLIC_CPP GUCEF_HIDDEN
#endif /* IMGCOMPRESSPLUGINBC7ENC_PUBLIC_CPP_CODE ? */

#undef IMGCOMPRESSPLUGINBC7ENC_PUBLIC_C
#ifdef IMGCOMPRESSPLUGINBC7ENC_PUBLIC_C_CODE
  #define IMGCOMPRESSPLUGINBC7ENC_PUBLIC_C IMGCOMPRESSPLUGINBC7ENC_EXPORTSPEC
#else
  #define IMGCOMPRESSPLUGINBC7ENC_PUBLIC_C GUCEF_HIDDEN
#endif /* IMGCOMPRESSPLUGINBC7ENC_PUBLIC_C_CODE ? */

#endif /* GUCEF_IMGCOMPRESSPLUGINBC7ENC_MACROS_H ? */
