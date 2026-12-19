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


#ifndef GUCEF_LIGHTBAKE_ETYPES_H
#define GUCEF_LIGHTBAKE_ETYPES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_ETYPES_H
#include "gucefMATH_ETypes.h"
#define GUCEF_MATH_ETYPES_H
#endif /* GUCEF_MATH_ETYPES_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifdef __cplusplus

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LIGHTBAKE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef MATH::UInt8 UInt8;
typedef MATH::Int8 Int8;
typedef MATH::UInt16 UInt16;
typedef MATH::Int16 Int16;
typedef MATH::UInt32 UInt32;
typedef MATH::Int32 Int32;
typedef MATH::UInt64 UInt64;
typedef MATH::Int64 Int64;
typedef MATH::Float32 Float32;
typedef MATH::Float64 Float64;

typedef MATH::TFloat32Vector2D TVector2;
typedef MATH::TFloat32Vector3D TVector3;

/*-------------------------------------------------------------------------*/

/** The kinds of light the baker evaluates */
enum ELightType
{
    LIGHTTYPE_DIRECTIONAL = 0 ,  /**< parallel light from a direction; the intensity is the irradiance on a surface facing the light */
    LIGHTTYPE_POINT           ,  /**< radiant intensity into every direction, inverse square falloff, optional range window */
    LIGHTTYPE_SPOT               /**< a point light restricted to a cone with a smooth edge */
};
typedef enum ELightType TLightType;

/**
 *  How the baker treats a light. REALTIME lights are ignored. BAKED lights light every texel directly and indirectly.
 *  MIXED lights contribute only indirect light to the lightmap and get a shadow mask channel for their direct term.
 */
enum ELightBakeMode
{
    LIGHTBAKEMODE_REALTIME = 0 ,
    LIGHTBAKEMODE_BAKED        ,
    LIGHTBAKEMODE_MIXED
};
typedef enum ELightBakeMode TLightBakeMode;

/** The source of the radiance that rays escaping the scene see */
enum ESkyKind
{
    SKYKIND_CONSTANT = 0 ,  /**< one colour for every direction */
    SKYKIND_SH           ,  /**< radiance as spherical harmonics up to band 2 */
    SKYKIND_CUBE            /**< six float faces, face order and orientation of IMAGE::CCubemapPrefilter */
};
typedef enum ESkyKind TSkyKind;

/** The stages of a bake, reported by the progress events */
enum EBakeStage
{
    BAKESTAGE_PREPARE = 0 ,
    BAKESTAGE_ATLAS       ,
    BAKESTAGE_LIGHTMAPS   ,
    BAKESTAGE_FILTER      ,
    BAKESTAGE_PROBES      ,
    BAKESTAGE_REFLECTIONS ,
    BAKESTAGE_DONE
};
typedef enum EBakeStage TBakeStage;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

#endif /* __cplusplus ? */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LIGHTBAKE_ETYPES_H ? */
