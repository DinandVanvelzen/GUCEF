/*
 *  assetpluginUNREAL: Converts a DecalComponent to a decal of the scene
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


/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALDECALCONVERTER_H
#include "assetpluginUNREAL_CUnrealDecalConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALDECALCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALDECALCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#include "assetpluginUNREAL_CUnrealTransformMath.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H ? */

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

using namespace ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

Int32
CUnrealDecalConverter::AddToScene( const CUnrealObjectProperties& component, UInt32 componentNode, const Float64 worldScale[ 3 ], Int32 material, ASSETCONVERTER::CAssetScene& scene )
{GUCEF_TRACE;

    if ( componentNode >= scene.m_nodes.size() )
        return -1;

    const Float64 defaultSize[ 3 ] = { 128.0, 256.0, 256.0 };
    Float64 half[ 3 ];
    CUnrealTransformMath::ReadVector( component, "DecalSize", half, defaultSize );
    Float64 scale[ 3 ];
    for ( UInt32 a=0; a<3; ++a )
        scale[ a ] = fabs( worldScale[ a ] ) > 1.0e-9 ? fabs( worldScale[ a ] ) : 1.0;

    CAssetDecal decal;
    decal.name = scene.m_nodes[ componentNode ].name + ".decal";
    decal.material = material;
    // the box: U along Y, V along Z, the depth along X of the component
    decal.size[ 0 ] = (Float32) ( 2.0 * half[ 1 ] * scale[ 1 ] );
    decal.size[ 1 ] = (Float32) ( 2.0 * half[ 2 ] * scale[ 2 ] );
    decal.size[ 2 ] = (Float32) ( 2.0 * half[ 0 ] * scale[ 0 ] );
    decal.sortOrder = component.GetInt32( "SortOrder", 0 );
    decal.fadeScreenSize = (Float32) component.GetDouble( "FadeScreenSize", 0.01 );
    decal.fadeStartDelay = (Float32) component.GetDouble( "FadeStartDelay", 0.0 );
    decal.fadeDuration = (Float32) component.GetDouble( "FadeDuration", 0.0 );
    scene.m_decals.push_back( decal );
    const Int32 decalIndex = (Int32) scene.m_decals.size() - 1;

    // the node: the forward axis of the scene (-Y of the node) onto -X of the component, a quarter turn about Z the other way than a light
    const UInt32 child = scene.AddNode( decal.name, (Int32) componentNode );
    const Float64 half2 = MATH::CTMathConstants< Float64 >::InverseSqrt2();
    const Float64 noTranslation[ 3 ] = { 0.0, 0.0, 0.0 };
    const Float64 quarterTurn[ 4 ] = { 0.0, 0.0, -half2, half2 };
    const Float64 inverseScale[ 3 ] = { 1.0 / scale[ 0 ], 1.0 / scale[ 1 ], 1.0 / scale[ 2 ] };
    CUnrealTransformMath::SetNodeTransform( scene.m_nodes[ child ], noTranslation, quarterTurn, inverseScale );
    scene.m_nodes[ child ].decal = decalIndex;

    CORE::CDataNode& extras = scene.m_nodes[ child ].extras;
    extras.SetAttribute( "unrealClass", CORE::CVariant( CORE::CString( "DecalComponent" ) ) );
    if ( component.Has( "FadeInDuration" ) )
        extras.SetAttribute( "decalFadeInDuration", (Float32) component.GetDouble( "FadeInDuration", 0.0 ) );
    if ( component.Has( "FadeInStartDelay" ) )
        extras.SetAttribute( "decalFadeInStartDelay", (Float32) component.GetDouble( "FadeInStartDelay", 0.0 ) );
    if ( component.GetBool( "bDestroyOwnerAfterFade", false ) )
        extras.SetAttribute( "decalDestroyOwnerAfterFade", true );
    return decalIndex;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
