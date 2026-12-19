/*
 *  gucefSFX: GUCEF module providing engine independent definitions of special effects: visual and audio effect layers, libraries and the interfaces the players use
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

#ifndef GUCEF_SFX_H
#define GUCEF_SFX_H
/*
 *      This is the main include header for the gucefSFX library.
 *      It is part of a framework called GUCEF.
 *      The library holds the engine independent definitions of special effects: visual effect layers, audio parts,
 *      the libraries that load them and the interfaces that effect players use to reach a target.
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_SFX_CONFIG_H
#include "gucefSFX_config.h"
#define GUCEF_SFX_CONFIG_H
#endif /* GUCEF_SFX_CONFIG_H ? */

#ifndef GUCEF_SFX_MACROS_H
#include "gucefSFX_macros.h"
#define GUCEF_SFX_MACROS_H
#endif /* GUCEF_SFX_MACROS_H ? */

#ifdef __cplusplus

#ifndef GUCEF_SFX_CMODULE_H
#include "gucefSFX_CModule.h"
#define GUCEF_SFX_CMODULE_H
#endif /* GUCEF_SFX_CMODULE_H ? */

#ifndef GUCEF_SFX_CEFFECTDEFINITION_H
#include "gucefSFX_CEffectDefinition.h"
#define GUCEF_SFX_CEFFECTDEFINITION_H
#endif /* GUCEF_SFX_CEFFECTDEFINITION_H ? */

#ifndef GUCEF_SFX_CEFFECTLIBRARY_H
#include "gucefSFX_CEffectLibrary.h"
#define GUCEF_SFX_CEFFECTLIBRARY_H
#endif /* GUCEF_SFX_CEFFECTLIBRARY_H ? */

#ifndef GUCEF_SFX_CSPECIALEFFECTDEFINITION_H
#include "gucefSFX_CSpecialEffectDefinition.h"
#define GUCEF_SFX_CSPECIALEFFECTDEFINITION_H
#endif /* GUCEF_SFX_CSPECIALEFFECTDEFINITION_H ? */

#ifndef GUCEF_SFX_CIEFFECTGROUNDPROBE_H
#include "gucefSFX_CIEffectGroundProbe.h"
#define GUCEF_SFX_CIEFFECTGROUNDPROBE_H
#endif /* GUCEF_SFX_CIEFFECTGROUNDPROBE_H ? */

#ifndef GUCEF_SFX_CIEFFECTSOCKETSOURCE_H
#include "gucefSFX_CIEffectSocketSource.h"
#define GUCEF_SFX_CIEFFECTSOCKETSOURCE_H
#endif /* GUCEF_SFX_CIEFFECTSOCKETSOURCE_H ? */

#ifndef GUCEF_SFX_CSPECIALEFFECTLIBRARY_H
#include "gucefSFX_CSpecialEffectLibrary.h"
#define GUCEF_SFX_CSPECIALEFFECTLIBRARY_H
#endif /* GUCEF_SFX_CSPECIALEFFECTLIBRARY_H ? */

#ifndef GUCEF_SFX_CVFSAUDIOFXCLIPLOADER_H
#include "gucefSFX_CVfsAudioFxClipLoader.h"
#define GUCEF_SFX_CVFSAUDIOFXCLIPLOADER_H
#endif /* GUCEF_SFX_CVFSAUDIOFXCLIPLOADER_H ? */

#ifndef GUCEF_SFX_CFOLIAGEDEFINITION_H
#include "gucefSFX_CFoliageDefinition.h"
#define GUCEF_SFX_CFOLIAGEDEFINITION_H
#endif /* GUCEF_SFX_CFOLIAGEDEFINITION_H ? */

#ifndef GUCEF_SFX_CIMPOSTORDEFINITION_H
#include "gucefSFX_CImpostorDefinition.h"
#define GUCEF_SFX_CIMPOSTORDEFINITION_H
#endif /* GUCEF_SFX_CIMPOSTORDEFINITION_H ? */

#ifndef GUCEF_SFX_CIMPOSTORMATH_H
#include "gucefSFX_CImpostorMath.h"
#define GUCEF_SFX_CIMPOSTORMATH_H
#endif /* GUCEF_SFX_CIMPOSTORMATH_H ? */

#ifndef GUCEF_SFX_CINSTANCEBATCHFILE_H
#include "gucefSFX_CInstanceBatchFile.h"
#define GUCEF_SFX_CINSTANCEBATCHFILE_H
#endif /* GUCEF_SFX_CINSTANCEBATCHFILE_H ? */

#ifndef GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#include "gucefSFX_CLevelSequenceDefinition.h"
#define GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#endif /* GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H ? */

#endif /* __cplusplus ? */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SFX_H ? */
