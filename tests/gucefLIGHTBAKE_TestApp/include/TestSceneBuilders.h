/*
 *  gucefLIGHTBAKE_TestApp: GUCEF test application for the LightBake module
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


#ifndef GUCEF_LIGHTBAKE_TESTAPP_TESTSCENEBUILDERS_H
#define GUCEF_LIGHTBAKE_TESTAPP_TESTSCENEBUILDERS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MT_CACTIVEOBJECT_H
#include "gucefMT_CActiveObject.h"
#define GUCEF_MT_CACTIVEOBJECT_H
#endif /* GUCEF_MT_CACTIVEOBJECT_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_LIGHTBAKE_CBAKESCENE_H
#include "gucefLIGHTBAKE_CBakeScene.h"
#define GUCEF_LIGHTBAKE_CBAKESCENE_H
#endif /* GUCEF_LIGHTBAKE_CBAKESCENE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace SceneBuilders {

using namespace GUCEF;
using namespace GUCEF::LIGHTBAKE;

/** The mesh of one quad a, b, c, d counter clockwise seen from the front; surface and lightmap UV are the unit square */
inline CBakeMesh
MakeQuad( const TVector3& a, const TVector3& b, const TVector3& c, const TVector3& d, UInt32 material, bool isLightmapped )
{
    CBakeMesh mesh;
    mesh.AddVertex( a, TVector3( 0.0f, 0.0f, 0.0f ), TVector2( 0.0f, 0.0f ), TVector2( 0.0f, 0.0f ) );
    mesh.AddVertex( b, TVector3( 0.0f, 0.0f, 0.0f ), TVector2( 1.0f, 0.0f ), TVector2( 1.0f, 0.0f ) );
    mesh.AddVertex( c, TVector3( 0.0f, 0.0f, 0.0f ), TVector2( 1.0f, 1.0f ), TVector2( 1.0f, 1.0f ) );
    mesh.AddVertex( d, TVector3( 0.0f, 0.0f, 0.0f ), TVector2( 0.0f, 1.0f ), TVector2( 0.0f, 1.0f ) );
    mesh.AddTriangle( 0, 1, 2, material );
    mesh.AddTriangle( 0, 2, 3, material );
    mesh.SetIsLightmapped( isLightmapped );
    return mesh;
}

/** A Lambert material with an albedo and no emission */
inline CBakeMaterial
MakeDiffuse( Float32 r, Float32 g, Float32 b )
{
    CBakeMaterial material;
    material.SetAlbedoFactor( TVector3( r, g, b ) );
    return material;
}

/** A material that emits radiance 'radiance' and reflects 'albedo' */
inline CBakeMaterial
MakeEmissive( Float32 radiance, Float32 albedo )
{
    CBakeMaterial material = MakeDiffuse( albedo, albedo, albedo );
    material.SetEmission( TVector3( radiance, radiance, radiance ) );
    return material;
}

/** The floor of the test scenes: x and z in -half ... half at height 0, front facing up */
inline CBakeMesh
MakeFloor( Float32 half, UInt32 material, bool isLightmapped )
{
    return MakeQuad( TVector3( -half, 0.0f, -half ), TVector3( -half, 0.0f, half ), TVector3( half, 0.0f, half ), TVector3( half, 0.0f, -half ), material, isLightmapped );
}

/** A horizontal quad of edge 2 * half centred above the origin at 'height', front facing down */
inline CBakeMesh
MakeCeilingQuad( Float32 half, Float32 height, UInt32 material, bool isLightmapped )
{
    return MakeQuad( TVector3( -half, height, -half ), TVector3( half, height, -half ), TVector3( half, height, half ), TVector3( -half, height, half ), material, isLightmapped );
}

/**
 *  Adds the six walls of a cube with edge 2 * half centred on the origin, front facing inwards, each with the material
 *  given in the order -x, +x, -y, +y, -z, +z. Only the walls in 'lightmappedMask' (bit i for wall i) are lightmapped.
 */
inline void
AddRoom( CBakeScene& scene, Float32 half, const UInt32 ( &materials )[ 6 ], UInt32 lightmappedMask )
{
    const Float32 h = half;
    // -x wall, front facing +x
    scene.AddMesh( MakeQuad( TVector3( -h, -h, -h ), TVector3( -h, h, -h ), TVector3( -h, h, h ), TVector3( -h, -h, h ), materials[ 0 ], 0 != ( lightmappedMask & 1 ) ) );
    // +x wall, front facing -x
    scene.AddMesh( MakeQuad( TVector3( h, -h, -h ), TVector3( h, -h, h ), TVector3( h, h, h ), TVector3( h, h, -h ), materials[ 1 ], 0 != ( lightmappedMask & 2 ) ) );
    // -y wall (floor), front facing +y
    scene.AddMesh( MakeQuad( TVector3( -h, -h, -h ), TVector3( -h, -h, h ), TVector3( h, -h, h ), TVector3( h, -h, -h ), materials[ 2 ], 0 != ( lightmappedMask & 4 ) ) );
    // +y wall (ceiling), front facing -y
    scene.AddMesh( MakeQuad( TVector3( -h, h, -h ), TVector3( h, h, -h ), TVector3( h, h, h ), TVector3( -h, h, h ), materials[ 3 ], 0 != ( lightmappedMask & 8 ) ) );
    // -z wall, front facing +z
    scene.AddMesh( MakeQuad( TVector3( -h, -h, -h ), TVector3( h, -h, -h ), TVector3( h, h, -h ), TVector3( -h, h, -h ), materials[ 4 ], 0 != ( lightmappedMask & 16 ) ) );
    // +z wall, front facing -z
    scene.AddMesh( MakeQuad( TVector3( -h, -h, h ), TVector3( -h, h, h ), TVector3( h, h, h ), TVector3( h, -h, h ), materials[ 5 ], 0 != ( lightmappedMask & 32 ) ) );
}

/** True when a and b differ at most 'relative' times the larger magnitude, or at most 'absolute' */
inline bool
IsNear( Float64 a, Float64 b, Float64 relative, Float64 absolute )
{
    const Float64 diff = a > b ? a - b : b - a;
    const Float64 ma = a < 0 ? -a : a;
    const Float64 mb = b < 0 ? -b : b;
    const Float64 larger = ma > mb ? ma : mb;
    return diff <= absolute || diff <= relative * larger;
}

/** A triangle far away from everything, a scene needs geometry to be baked: it does not touch the rays of the tests */
inline CBakeMesh
MakeFarTriangle( UInt32 material )
{
    CBakeMesh mesh;
    mesh.AddVertex( TVector3( 900.0f, 900.0f, 900.0f ) );
    mesh.AddVertex( TVector3( 901.0f, 900.0f, 900.0f ) );
    mesh.AddVertex( TVector3( 900.0f, 901.0f, 900.0f ) );
    mesh.AddTriangle( 0, 1, 2, material );
    mesh.SetIsLightmapped( false );
    return mesh;
}

}

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LIGHTBAKE_TESTAPP_TESTSCENEBUILDERS_H ? */
