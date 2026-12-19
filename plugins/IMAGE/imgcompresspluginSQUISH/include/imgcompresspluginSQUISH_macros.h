/*
 *  imgcompresspluginSQUISH: Image compressor "squish": BC1, BC3, BC4 and BC5 with libsquish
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

#ifndef GUCEF_IMGCOMPRESSPLUGINSQUISH_MACROS_H
#define GUCEF_IMGCOMPRESSPLUGINSQUISH_MACROS_H

#ifndef GUCEF_IMAGE_MACROS_H
#include "gucefIMAGE_macros.h"
#define GUCEF_IMAGE_MACROS_H
#endif /* GUCEF_IMAGE_MACROS_H ? */

#ifndef GUCEF_IMGCOMPRESSPLUGINSQUISH_CONFIG_H
#include "imgcompresspluginSQUISH_config.h"
#define GUCEF_IMGCOMPRESSPLUGINSQUISH_CONFIG_H
#endif /* GUCEF_IMGCOMPRESSPLUGINSQUISH_CONFIG_H ? */

#undef IMGCOMPRESSPLUGINSQUISH_EXPORTSPEC
#ifdef IMGCOMPRESSPLUGINSQUISH_BUILD_MODULE
  #define IMGCOMPRESSPLUGINSQUISH_EXPORTSPEC GUCEF_EXPORT
#else
  #define IMGCOMPRESSPLUGINSQUISH_EXPORTSPEC GUCEF_IMPORT
#endif /* IMGCOMPRESSPLUGINSQUISH_BUILD_MODULE ? */

#undef IMGCOMPRESSPLUGINSQUISH_PUBLIC_CPP
#ifdef IMGCOMPRESSPLUGINSQUISH_PUBLIC_CPP_CODE
  #define IMGCOMPRESSPLUGINSQUISH_PUBLIC_CPP IMGCOMPRESSPLUGINSQUISH_EXPORTSPEC
#else
  #define IMGCOMPRESSPLUGINSQUISH_PUBLIC_CPP GUCEF_HIDDEN
#endif /* IMGCOMPRESSPLUGINSQUISH_PUBLIC_CPP_CODE ? */

#undef IMGCOMPRESSPLUGINSQUISH_PUBLIC_C
#ifdef IMGCOMPRESSPLUGINSQUISH_PUBLIC_C_CODE
  #define IMGCOMPRESSPLUGINSQUISH_PUBLIC_C IMGCOMPRESSPLUGINSQUISH_EXPORTSPEC
#else
  #define IMGCOMPRESSPLUGINSQUISH_PUBLIC_C GUCEF_HIDDEN
#endif /* IMGCOMPRESSPLUGINSQUISH_PUBLIC_C_CODE ? */

#endif /* GUCEF_IMGCOMPRESSPLUGINSQUISH_MACROS_H ? */
