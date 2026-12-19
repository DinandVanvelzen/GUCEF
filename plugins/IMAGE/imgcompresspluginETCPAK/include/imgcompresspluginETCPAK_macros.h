/*
 *  imgcompresspluginETCPAK: Image compressor "etcpak": ETC2 and EAC with etcpak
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

#ifndef GUCEF_IMGCOMPRESSPLUGINETCPAK_MACROS_H
#define GUCEF_IMGCOMPRESSPLUGINETCPAK_MACROS_H

#ifndef GUCEF_IMAGE_MACROS_H
#include "gucefIMAGE_macros.h"
#define GUCEF_IMAGE_MACROS_H
#endif /* GUCEF_IMAGE_MACROS_H ? */

#ifndef GUCEF_IMGCOMPRESSPLUGINETCPAK_CONFIG_H
#include "imgcompresspluginETCPAK_config.h"
#define GUCEF_IMGCOMPRESSPLUGINETCPAK_CONFIG_H
#endif /* GUCEF_IMGCOMPRESSPLUGINETCPAK_CONFIG_H ? */

#undef IMGCOMPRESSPLUGINETCPAK_EXPORTSPEC
#ifdef IMGCOMPRESSPLUGINETCPAK_BUILD_MODULE
  #define IMGCOMPRESSPLUGINETCPAK_EXPORTSPEC GUCEF_EXPORT
#else
  #define IMGCOMPRESSPLUGINETCPAK_EXPORTSPEC GUCEF_IMPORT
#endif /* IMGCOMPRESSPLUGINETCPAK_BUILD_MODULE ? */

#undef IMGCOMPRESSPLUGINETCPAK_PUBLIC_CPP
#ifdef IMGCOMPRESSPLUGINETCPAK_PUBLIC_CPP_CODE
  #define IMGCOMPRESSPLUGINETCPAK_PUBLIC_CPP IMGCOMPRESSPLUGINETCPAK_EXPORTSPEC
#else
  #define IMGCOMPRESSPLUGINETCPAK_PUBLIC_CPP GUCEF_HIDDEN
#endif /* IMGCOMPRESSPLUGINETCPAK_PUBLIC_CPP_CODE ? */

#undef IMGCOMPRESSPLUGINETCPAK_PUBLIC_C
#ifdef IMGCOMPRESSPLUGINETCPAK_PUBLIC_C_CODE
  #define IMGCOMPRESSPLUGINETCPAK_PUBLIC_C IMGCOMPRESSPLUGINETCPAK_EXPORTSPEC
#else
  #define IMGCOMPRESSPLUGINETCPAK_PUBLIC_C GUCEF_HIDDEN
#endif /* IMGCOMPRESSPLUGINETCPAK_PUBLIC_C_CODE ? */

#endif /* GUCEF_IMGCOMPRESSPLUGINETCPAK_MACROS_H ? */
