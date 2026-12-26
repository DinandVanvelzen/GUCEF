/*
 *  gucefLIGHTBAKE: GUCEF module providing baked lighting: UV atlas generation, path traced lightmaps, light probes and reflection probes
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


#ifndef GUCEF_LIGHTBAKE_H
#define GUCEF_LIGHTBAKE_H
/*
 *      This is the main include header for the gucefLIGHTBAKE library.
 *      It is part of a framework called GUCEF.
 *      The library bakes lighting for a scene on the CPU: lightmap UV atlases, path traced lightmaps, light probes
 *      and reflection probes.
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_LIGHTBAKE_CONFIG_H
#include "gucefLIGHTBAKE_config.h"
#define GUCEF_LIGHTBAKE_CONFIG_H
#endif /* GUCEF_LIGHTBAKE_CONFIG_H ? */

#ifndef GUCEF_LIGHTBAKE_MACROS_H
#include "gucefLIGHTBAKE_macros.h"
#define GUCEF_LIGHTBAKE_MACROS_H
#endif /* GUCEF_LIGHTBAKE_MACROS_H ? */

#ifndef GUCEF_LIGHTBAKE_ETYPES_H
#include "gucefLIGHTBAKE_ETypes.h"
#define GUCEF_LIGHTBAKE_ETYPES_H
#endif /* GUCEF_LIGHTBAKE_ETYPES_H ? */

#ifdef __cplusplus

#ifndef GUCEF_LIGHTBAKE_CMODULE_H
#include "gucefLIGHTBAKE_CModule.h"
#define GUCEF_LIGHTBAKE_CMODULE_H
#endif /* GUCEF_LIGHTBAKE_CMODULE_H ? */

#ifndef GUCEF_LIGHTBAKE_CLIGHTBAKER_H
#include "gucefLIGHTBAKE_CLightBaker.h"
#define GUCEF_LIGHTBAKE_CLIGHTBAKER_H
#endif /* GUCEF_LIGHTBAKE_CLIGHTBAKER_H ? */

#ifndef GUCEF_LIGHTBAKE_CUVCHARTPACKER_H
#include "gucefLIGHTBAKE_CUvChartPacker.h"
#define GUCEF_LIGHTBAKE_CUVCHARTPACKER_H
#endif /* GUCEF_LIGHTBAKE_CUVCHARTPACKER_H ? */

#ifndef GUCEF_LIGHTBAKE_CBAKEGEOMETRY_H
#include "gucefLIGHTBAKE_CBakeGeometry.h"
#define GUCEF_LIGHTBAKE_CBAKEGEOMETRY_H
#endif /* GUCEF_LIGHTBAKE_CBAKEGEOMETRY_H ? */

#ifndef GUCEF_LIGHTBAKE_CPATHTRACER_H
#include "gucefLIGHTBAKE_CPathTracer.h"
#define GUCEF_LIGHTBAKE_CPATHTRACER_H
#endif /* GUCEF_LIGHTBAKE_CPATHTRACER_H ? */

#ifndef GUCEF_LIGHTBAKE_CLIGHTMAPRASTERISER_H
#include "gucefLIGHTBAKE_CLightmapRasteriser.h"
#define GUCEF_LIGHTBAKE_CLIGHTMAPRASTERISER_H
#endif /* GUCEF_LIGHTBAKE_CLIGHTMAPRASTERISER_H ? */

#ifndef GUCEF_LIGHTBAKE_CLIGHTMAPBAKER_H
#include "gucefLIGHTBAKE_CLightmapBaker.h"
#define GUCEF_LIGHTBAKE_CLIGHTMAPBAKER_H
#endif /* GUCEF_LIGHTBAKE_CLIGHTMAPBAKER_H ? */

#ifndef GUCEF_LIGHTBAKE_CLIGHTMAPDENOISER_H
#include "gucefLIGHTBAKE_CLightmapDenoiser.h"
#define GUCEF_LIGHTBAKE_CLIGHTMAPDENOISER_H
#endif /* GUCEF_LIGHTBAKE_CLIGHTMAPDENOISER_H ? */

#ifndef GUCEF_LIGHTBAKE_CLIGHTMAPDILATOR_H
#include "gucefLIGHTBAKE_CLightmapDilator.h"
#define GUCEF_LIGHTBAKE_CLIGHTMAPDILATOR_H
#endif /* GUCEF_LIGHTBAKE_CLIGHTMAPDILATOR_H ? */

#ifndef GUCEF_LIGHTBAKE_CPROBEBAKER_H
#include "gucefLIGHTBAKE_CProbeBaker.h"
#define GUCEF_LIGHTBAKE_CPROBEBAKER_H
#endif /* GUCEF_LIGHTBAKE_CPROBEBAKER_H ? */

#ifndef GUCEF_LIGHTBAKE_CREFLECTIONPROBEBAKER_H
#include "gucefLIGHTBAKE_CReflectionProbeBaker.h"
#define GUCEF_LIGHTBAKE_CREFLECTIONPROBEBAKER_H
#endif /* GUCEF_LIGHTBAKE_CREFLECTIONPROBEBAKER_H ? */

#endif /* __cplusplus ? */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LIGHTBAKE_H ? */
