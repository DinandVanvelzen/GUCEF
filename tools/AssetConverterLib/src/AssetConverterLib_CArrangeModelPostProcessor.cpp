/*
 *  AssetConverterLib: the post-processor that makes one model of parts of an asset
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CSCENEMATH_H
#include "AssetConverterLib_CSceneMath.h"
#define ASSETCONVERTERLIB_CSCENEMATH_H
#endif /* ASSETCONVERTERLIB_CSCENEMATH_H ? */

#include "AssetConverterLib_CArrangeModelPostProcessor.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CArrangeModelPostProcessor::TypeName = "ArrangeModel";
const CORE::CString CArrangeModelPostProcessor::ExtrasName = "arrangedModel";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Whether one of the names, with "*" and "?" free, is the text; marks the names that were of use */
bool
IsNamed( const CORE::CString::StringVector& names, const CORE::CString& text, GUCEF::vector< UInt8 >& used )
{GUCEF_TRACE;

    bool found = false;
    for ( size_t n=0; n<names.size(); ++n )
    {
        if ( text != names[ n ] && !text.WildcardEquals( names[ n ], '*', true ) )
            continue;
        used[ n ] = 1;
        found = true;
    }
    return found;
}

/*-------------------------------------------------------------------------*/

/** Names in the report what did not fit anything: a name that is wrong would else change the model without a word */
bool
CheckUsed( const CORE::CString::StringVector& names, const GUCEF::vector< UInt8 >& used, const char* what, CConversionReport& report )
{GUCEF_TRACE;

    bool allUsed = true;
    for ( size_t n=0; n<names.size(); ++n )
    {
        if ( 0 != used[ n ] )
            continue;
        report.AddError( CArrangeModelPostProcessor::TypeName, names[ n ], CORE::CString( "the asset has no " ) + what + " with this name" );
        allUsed = false;
    }
    return allUsed;
}

/*-------------------------------------------------------------------------*/

/** The rotation about x, then y, then z */
MATH::TFloat32Matrix4D
MakeTurn( const Float32 degrees[ 3 ] )
{GUCEF_TRACE;

    MATH::TFloat32Matrix4D turn = CSceneMath::ToMatrix( MATH::TFloat32Transform3D() );
    for ( UInt32 axis=0; axis<3; ++axis )
    {
        // whole quarters are exact: a model of straight walls stays one
        const Float32 quarters = degrees[ axis ] / 90.0f;
        const Float32 whole = floorf( quarters );
        Float32 s = sinf( degrees[ axis ] * MATH::CTMathConstants< Float32 >::RadiansPerDegree() );
        Float32 c = cosf( degrees[ axis ] * MATH::CTMathConstants< Float32 >::RadiansPerDegree() );
        if ( quarters == whole )
        {
            const Int32 quarter = (Int32) ( whole - 4.0f * floorf( whole / 4.0f ) );
            s = 1 == quarter ? 1.0f : ( 3 == quarter ? -1.0f : 0.0f );
            c = 0 == quarter ? 1.0f : ( 2 == quarter ? -1.0f : 0.0f );
        }
        const UInt32 a = ( axis + 1 ) % 3, b = ( axis + 2 ) % 3;
        MATH::TFloat32Matrix4D step = CSceneMath::ToMatrix( MATH::TFloat32Transform3D() );
        step( a, a ) = c;
        step( a, b ) = -s;
        step( b, a ) = s;
        step( b, b ) = c;
        turn = CSceneMath::Multiply( step, turn );
    }
    return turn;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CArrangeModelPostProcessor::CArrangeModelPostProcessor( void )
    : CIAssetPostProcessor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CArrangeModelPostProcessor::~CArrangeModelPostProcessor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CArrangeModelPostProcessor::GetName( void ) const
{GUCEF_TRACE;

    return TypeName;
}

/*-------------------------------------------------------------------------*/

UInt32
CArrangeModelPostProcessor::GetVersion( void ) const
{GUCEF_TRACE;

    return 1;
}

/*-------------------------------------------------------------------------*/

bool
CArrangeModelPostProcessor::IsActiveFor( const CAssetScene& scene, const CORE::CDataNode& settings ) const
{GUCEF_TRACE;

    CArrangeModelSettings arrange;
    CORE::CString problem;
    // settings that are not allowed are for Process() to report
    return ( !arrange.Deserialize( settings, problem ) || arrange.isGiven ) && !scene.meshes.empty();
}

/*-------------------------------------------------------------------------*/

bool
CArrangeModelPostProcessor::Process( CAssetScene& scene, const CORE::CDataNode& settings, CConversionReport& report )
{GUCEF_TRACE;

    CArrangeModelSettings arrange;
    CORE::CString problem;
    if ( !arrange.Deserialize( settings, problem ) )
    {
        report.AddError( TypeName, "settings", problem );
        return false;
    }
    return ArrangeScene( scene, arrange, report );
}

/*-------------------------------------------------------------------------*/

bool
CArrangeModelPostProcessor::ArrangeScene( CAssetScene& scene, const CArrangeModelSettings& settings, CConversionReport& report )
{GUCEF_TRACE;

    const size_t nodeCount = scene.nodes.size();
    GUCEF::vector< UInt8 > usedNodes( settings.nodes.size() + 1, 0 );
    GUCEF::vector< UInt8 > usedWithoutNodes( settings.withoutNodes.size() + 1, 0 );
    GUCEF::vector< UInt8 > usedWithoutMaterials( settings.withoutMaterials.size() + 1, 0 );
    GUCEF::vector< UInt8 > isWanted( nodeCount, 0 );
    GUCEF::vector< UInt8 > isLeftOut( nodeCount, 0 );
    GUCEF::vector< UInt8 > isMaterialLeftOut( scene.materials.size(), 0 );
    for ( size_t n=0; n<nodeCount; ++n )
    {
        isWanted[ n ] = settings.nodes.empty() || IsNamed( settings.nodes, scene.nodes[ n ].name, usedNodes ) ? 1 : 0;
        isLeftOut[ n ] = IsNamed( settings.withoutNodes, scene.nodes[ n ].name, usedWithoutNodes ) ? 1 : 0;
    }
    for ( size_t m=0; m<scene.materials.size(); ++m )
        isMaterialLeftOut[ m ] = IsNamed( settings.withoutMaterials, scene.materials[ m ].name, usedWithoutMaterials ) ? 1 : 0;
    bool isValid = CheckUsed( settings.nodes, usedNodes, "node", report );
    isValid = CheckUsed( settings.withoutNodes, usedWithoutNodes, "node", report ) && isValid;
    isValid = CheckUsed( settings.withoutMaterials, usedWithoutMaterials, "material", report ) && isValid;
    if ( !isValid )
        return false;

    // the later levels of detail show the same as the first
    bool isContinuous = false;
    for ( size_t g=0; g<scene.lodGroups.size(); ++g )
    {
        isContinuous = isContinuous || scene.lodGroups[ g ].nanite;
        for ( size_t l=1; l<scene.lodGroups[ g ].levels.size(); ++l )
            if ( scene.lodGroups[ g ].levels[ l ].node < nodeCount && scene.lodGroups[ g ].levels[ l ].node != scene.lodGroups[ g ].levels[ 0 ].node )
                isLeftOut[ scene.lodGroups[ g ].levels[ l ].node ] = 1;
    }

    CAssetMesh model;
    model.name = scene.name;
    const MATH::TFloat32Matrix4D turn = MakeTurn( settings.turn );
    for ( size_t n=0; n<nodeCount; ++n )
    {
        if ( scene.nodes[ n ].mesh < 0 || (size_t) scene.nodes[ n ].mesh >= scene.meshes.size() )
            continue;
        bool wanted = false;
        bool leftOut = false;
        size_t steps = 0;
        for ( Int32 at=(Int32) n; at>=0 && (size_t) at<nodeCount && steps<=nodeCount; at=scene.nodes[ at ].parent, ++steps )
        {
            wanted = wanted || 0 != isWanted[ at ];
            leftOut = leftOut || 0 != isLeftOut[ at ];
        }
        if ( !wanted || leftOut )
            continue;

        // the vertices of a skinned mesh are where the skin has them: its node does not move them
        const MATH::TFloat32Matrix4D matrix = scene.nodes[ n ].skin >= 0 ? turn : CSceneMath::Multiply( turn, CSceneMath::GetWorld( scene, (Int32) n ) );
        const CAssetMesh& mesh = scene.meshes[ (size_t) scene.nodes[ n ].mesh ];
        for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        {
            const Int32 material = mesh.subMeshes[ s ].materialIndex;
            if ( ( material >= 0 && (size_t) material < isMaterialLeftOut.size() && 0 != isMaterialLeftOut[ material ] ) || scene.IsHiddenByActiveSet( mesh.subMeshes[ s ] ) )
                continue;
            CAssetSubMesh part( mesh.subMeshes[ s ] );
            part.joints.clear();
            part.weights.clear();
            part.influencesPerVertex = 0;
            part.morphTargets.clear();
            part.hiddenBy = 0;
            part.Transform( matrix );
            if ( settings.hasClip )
                part.Clip( settings.clipLow, settings.clipHigh );
            if ( 0 == part.GetTriangleCount() )
                continue;
            bool isAdded = false;
            for ( size_t p=0; p<model.subMeshes.size() && !isAdded; ++p )
                isAdded = model.subMeshes[ p ].Append( part );
            if ( !isAdded )
                model.subMeshes.push_back( part );
        }
    }
    if ( model.subMeshes.empty() )
    {
        report.AddError( TypeName, scene.name, "nothing of the asset is left with these settings" );
        return false;
    }

    // vertices that no triangle uses do not count for the size
    Float32 low[ 3 ] = { 0.0f, 0.0f, 0.0f };
    Float32 high[ 3 ] = { 0.0f, 0.0f, 0.0f };
    bool isFirst = true;
    for ( size_t s=0; s<model.subMeshes.size(); ++s )
        for ( size_t i=0; i<model.subMeshes[ s ].indices.size(); ++i )
        {
            const size_t vertex = (size_t) model.subMeshes[ s ].indices[ i ] * 3;
            if ( vertex + 2 >= model.subMeshes[ s ].positions.size() )
                continue;
            for ( UInt32 a=0; a<3; ++a )
            {
                const Float32 value = model.subMeshes[ s ].positions[ vertex + a ];
                low[ a ] = isFirst || value < low[ a ] ? value : low[ a ];
                high[ a ] = isFirst || value > high[ a ] ? value : high[ a ];
            }
            isFirst = false;
        }

    Float32 origin[ 3 ];
    Float32 scale = 0.0f;
    for ( UInt32 a=0; a<3; ++a )
    {
        origin[ a ] = CArrangeModelSettings::ORIGIN_SOURCE == settings.origin ? 0.0f : ( CArrangeModelSettings::ORIGIN_POINT == settings.origin ? settings.originPoint[ a ] : ( low[ a ] + high[ a ] ) * 0.5f );
        if ( settings.fit[ a ] > 0.0f && high[ a ] > low[ a ] )
        {
            const Float32 ratio = settings.fit[ a ] / ( high[ a ] - low[ a ] );
            scale = scale > 0.0f && scale < ratio ? scale : ratio;
        }
    }
    if ( CArrangeModelSettings::ORIGIN_GROUND == settings.origin )
        origin[ 1 ] = low[ 1 ];
    scale = ( scale > 0.0f ? scale : 1.0f ) * settings.scale;

    MATH::TFloat32Matrix4D place = CSceneMath::ToMatrix( MATH::TFloat32Transform3D() );
    for ( UInt32 a=0; a<3; ++a )
    {
        place( a, a ) = scale * settings.stretch[ a ];
        place( a, 3 ) = -origin[ a ] * scale * settings.stretch[ a ];
        low[ a ] = ( low[ a ] - origin[ a ] ) * scale * settings.stretch[ a ];
        high[ a ] = ( high[ a ] - origin[ a ] ) * scale * settings.stretch[ a ];
    }
    for ( size_t s=0; s<model.subMeshes.size(); ++s )
        model.subMeshes[ s ].Transform( place );

    // a scene of the model alone, with what the asset is and what its materials need
    CAssetScene made;
    made.name = scene.name;
    made.provenance = scene.provenance;
    made.coordinateSystem = scene.coordinateSystem;
    made.normalMapConvention = scene.normalMapConvention;
    made.materials = scene.materials;
    made.textures = scene.textures;
    made.materialGraphs = scene.materialGraphs;
    made.subsurfaceProfiles = scene.subsurfaceProfiles;
    made.parameterCollections = scene.parameterCollections;
    made.curves = scene.curves;
    made.dependencies = scene.dependencies;
    made.references = scene.references;
    made.settings = scene.settings;
    made.extras = scene.extras;
    made.normalisation = scene.normalisation;
    made.meshes.push_back( model );
    const UInt32 node = made.AddNode( scene.name );
    made.nodes[ node ].mesh = 0;
    if ( isContinuous )
    {
        CAssetLodGroup group;
        group.name = scene.name;
        group.nanite = true;
        group.autoScreenSize = true;
        group.AddLevel( node, -1.0f );
        made.nodes[ node ].lodGroup = 0;
        made.lodGroups.push_back( group );
    }
    made.RemoveUnusedMaterials();
    made.RemoveUnusedTextures();
    made.RemoveUnusedMaterialGraphs();
    made.RemoveUnusedSubsurfaceProfiles();
    if ( !scene.skins.empty() )
        report.AddInfo( TypeName, scene.name, "the model does not move: skins and animations of the asset are left out" );

    CORE::CDataNode* facts = made.extras.FindChild( ExtrasName );
    if ( GUCEF_NULL != facts )
        made.extras.DelChild( ExtrasName );
    if ( GUCEF_DATATYPE_OBJECT != made.extras.GetNodeType() )
        made.extras.SetNodeType( GUCEF_DATATYPE_OBJECT );
    facts = made.extras.AddChild( ExtrasName, GUCEF_DATATYPE_OBJECT );
    CORE::CString::StringVector lowTexts;
    CORE::CString::StringVector highTexts;
    for ( UInt32 a=0; a<3; ++a )
    {
        lowTexts.push_back( CORE::FloatToString( low[ a ] ) );
        highTexts.push_back( CORE::FloatToString( high[ a ] ) );
    }
    facts->SetValuesOfChildByName( "low", lowTexts );
    facts->SetValuesOfChildByName( "high", highTexts );
    facts->SetAttribute( "scale", scale );
    scene = made;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
