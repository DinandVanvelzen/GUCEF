/*
 *  imgpluginWEBP: GUCEF image codec plugin providing support for WebP images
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

#ifndef IMGPLUGINWEBP_MACROS_H
#define IMGPLUGINWEBP_MACROS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_IMAGE_MACROS_H
#include "gucefIMAGE_macros.h"  /* gucefIMAGE macros, used here for the export and callspec macros */
#define GUCEF_IMAGE_MACROS_H
#endif /* GUCEF_IMAGE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CODEC_EXPORT_C
 #ifdef GUCEF_CODECPLUGIN_BUILD_MODULE
  #define GUCEF_CODEC_EXPORT_C GUCEF_EXPORT
 #else
  #define GUCEF_CODEC_EXPORT_C GUCEF_IMPORT
 #endif /* GUCEF_CODECPLUGIN_BUILD_MODULE ? */
#endif /* GUCEF_CODEC_EXPORT_C ? */

/*-------------------------------------------------------------------------*/

#endif /* IMGPLUGINWEBP_MACROS_H ? */
