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
    return ( !arrange.Deserialize( settings, problem ) || arrange.m_isGiven ) && !scene.m_meshes.empty();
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

    const size_t nodeCount = scene.m_nodes.size();
    GUCEF::vector< UInt8 > usedNodes( settings.m_nodes.size() + 1, 0 );
    GUCEF::vector< UInt8 > usedWithoutNodes( settings.m_withoutNodes.size() + 1, 0 );
    GUCEF::vector< UInt8 > usedWithoutMaterials( settings.m_withoutMaterials.size() + 1, 0 );
    GUCEF::vector< UInt8 > isWanted( nodeCount, 0 );
    GUCEF::vector< UInt8 > isLeftOut( nodeCount, 0 );
    GUCEF::vector< UInt8 > isMaterialLeftOut( scene.m_materials.size(), 0 );
    for ( size_t n=0; n<nodeCount; ++n )
    {
        isWanted[ n ] = settings.m_nodes.empty() || IsNamed( settings.m_nodes, scene.m_nodes[ n ].name, usedNodes ) ? 1 : 0;
        isLeftOut[ n ] = IsNamed( settings.m_withoutNodes, scene.m_nodes[ n ].name, usedWithoutNodes ) ? 1 : 0;
    }
    for ( size_t m=0; m<scene.m_materials.size(); ++m )
        isMaterialLeftOut[ m ] = IsNamed( settings.m_withoutMaterials, scene.m_materials[ m ].m_name, usedWithoutMaterials ) ? 1 : 0;
    bool isValid = CheckUsed( settings.m_nodes, usedNodes, "node", report );
    isValid = CheckUsed( settings.m_withoutNodes, usedWithoutNodes, "node", report ) && isValid;
    isValid = CheckUsed( settings.m_withoutMaterials, usedWithoutMaterials, "material", report ) && isValid;
    if ( !isValid )
        return false;

    // the later levels of detail show the same as the first
    bool isContinuous = false;
    for ( size_t g=0; g<scene.m_lodGroups.size(); ++g )
    {
        isContinuous = isContinuous || scene.m_lodGroups[ g ].m_nanite;
        for ( size_t l=1; l<scene.m_lodGroups[ g ].m_levels.size(); ++l )
            if ( scene.m_lodGroups[ g ].m_levels[ l ].node < nodeCount && scene.m_lodGroups[ g ].m_levels[ l ].node != scene.m_lodGroups[ g ].m_levels[ 0 ].node )
                isLeftOut[ scene.m_lodGroups[ g ].m_levels[ l ].node ] = 1;
    }

    CAssetMesh model;
    model.name = scene.m_name;
    const MATH::TFloat32Matrix4D turn = MakeTurn( settings.m_turn );
    for ( size_t n=0; n<nodeCount; ++n )
    {
        if ( scene.m_nodes[ n ].mesh < 0 || (size_t) scene.m_nodes[ n ].mesh >= scene.m_meshes.size() )
            continue;
        bool wanted = false;
        bool leftOut = false;
        size_t steps = 0;
        for ( Int32 at=(Int32) n; at>=0 && (size_t) at<nodeCount && steps<=nodeCount; at=scene.m_nodes[ at ].parent, ++steps )
        {
            wanted = wanted || 0 != isWanted[ at ];
            leftOut = leftOut || 0 != isLeftOut[ at ];
        }
        if ( !wanted || leftOut )
            continue;

        // the vertices of a skinned mesh are where the skin has them: its node does not move them
        const MATH::TFloat32Matrix4D matrix = scene.m_nodes[ n ].skin >= 0 ? turn : CSceneMath::Multiply( turn, CSceneMath::GetWorld( scene, (Int32) n ) );
        const CAssetMesh& mesh = scene.m_meshes[ (size_t) scene.m_nodes[ n ].mesh ];
        for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        {
            const Int32 material = mesh.subMeshes[ s ].m_materialIndex;
            if ( ( material >= 0 && (size_t) material < isMaterialLeftOut.size() && 0 != isMaterialLeftOut[ material ] ) || scene.IsHiddenByActiveSet( mesh.subMeshes[ s ] ) )
                continue;
            CAssetSubMesh part( mesh.subMeshes[ s ] );
            part.m_joints.clear();
            part.m_weights.clear();
            part.m_influencesPerVertex = 0;
            part.m_morphTargets.clear();
            part.m_hiddenBy = 0;
            part.Transform( matrix );
            if ( settings.m_hasClip )
                part.Clip( settings.m_clipLow, settings.m_clipHigh );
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
        report.AddError( TypeName, scene.m_name, "nothing of the asset is left with these settings" );
        return false;
    }

    // vertices that no triangle uses do not count for the size
    Float32 low[ 3 ] = { 0.0f, 0.0f, 0.0f };
    Float32 high[ 3 ] = { 0.0f, 0.0f, 0.0f };
    bool isFirst = true;
    for ( size_t s=0; s<model.subMeshes.size(); ++s )
        for ( size_t i=0; i<model.subMeshes[ s ].m_indices.size(); ++i )
        {
            const size_t vertex = (size_t) model.subMeshes[ s ].m_indices[ i ] * 3;
            if ( vertex + 2 >= model.subMeshes[ s ].m_positions.size() )
                continue;
            for ( UInt32 a=0; a<3; ++a )
            {
                const Float32 value = model.subMeshes[ s ].m_positions[ vertex + a ];
                low[ a ] = isFirst || value < low[ a ] ? value : low[ a ];
                high[ a ] = isFirst || value > high[ a ] ? value : high[ a ];
            }
            isFirst = false;
        }

    Float32 origin[ 3 ];
    Float32 scale = 0.0f;
    for ( UInt32 a=0; a<3; ++a )
    {
        origin[ a ] = CArrangeModelSettings::ORIGIN_SOURCE == settings.m_origin ? 0.0f : ( CArrangeModelSettings::ORIGIN_POINT == settings.m_origin ? settings.m_originPoint[ a ] : ( low[ a ] + high[ a ] ) * 0.5f );
        if ( settings.m_fit[ a ] > 0.0f && high[ a ] > low[ a ] )
        {
            const Float32 ratio = settings.m_fit[ a ] / ( high[ a ] - low[ a ] );
            scale = scale > 0.0f && scale < ratio ? scale : ratio;
        }
    }
    if ( CArrangeModelSettings::ORIGIN_GROUND == settings.m_origin )
        origin[ 1 ] = low[ 1 ];
    scale = ( scale > 0.0f ? scale : 1.0f ) * settings.m_scale;

    MATH::TFloat32Matrix4D place = CSceneMath::ToMatrix( MATH::TFloat32Transform3D() );
    for ( UInt32 a=0; a<3; ++a )
    {
        place( a, a ) = scale * settings.m_stretch[ a ];
        place( a, 3 ) = -origin[ a ] * scale * settings.m_stretch[ a ];
        low[ a ] = ( low[ a ] - origin[ a ] ) * scale * settings.m_stretch[ a ];
        high[ a ] = ( high[ a ] - origin[ a ] ) * scale * settings.m_stretch[ a ];
    }
    for ( size_t s=0; s<model.subMeshes.size(); ++s )
        model.subMeshes[ s ].Transform( place );

    // a scene of the model alone, with what the asset is and what its materials need
    CAssetScene made;
    made.m_name = scene.m_name;
    made.m_provenance = scene.m_provenance;
    made.m_coordinateSystem = scene.m_coordinateSystem;
    made.m_normalMapConvention = scene.m_normalMapConvention;
    made.m_materials = scene.m_materials;
    made.m_textures = scene.m_textures;
    made.m_materialGraphs = scene.m_materialGraphs;
    made.m_subsurfaceProfiles = scene.m_subsurfaceProfiles;
    made.m_parameterCollections = scene.m_parameterCollections;
    made.m_curves = scene.m_curves;
    made.m_dependencies = scene.m_dependencies;
    made.m_references = scene.m_references;
    made.m_settings = scene.m_settings;
    made.m_extras = scene.m_extras;
    made.m_normalisation = scene.m_normalisation;
    made.m_meshes.push_back( model );
    const UInt32 node = made.AddNode( scene.m_name );
    made.m_nodes[ node ].mesh = 0;
    if ( isContinuous )
    {
        CAssetLodGroup group;
        group.m_name = scene.m_name;
        group.m_nanite = true;
        group.m_autoScreenSize = true;
        group.AddLevel( node, -1.0f );
        made.m_nodes[ node ].lodGroup = 0;
        made.m_lodGroups.push_back( group );
    }
    made.RemoveUnusedMaterials();
    made.RemoveUnusedTextures();
    made.RemoveUnusedMaterialGraphs();
    made.RemoveUnusedSubsurfaceProfiles();
    if ( !scene.m_skins.empty() )
        report.AddInfo( TypeName, scene.m_name, "the model does not move: skins and animations of the asset are left out" );

    CORE::CDataNode* facts = made.m_extras.FindChild( ExtrasName );
    if ( GUCEF_NULL != facts )
        made.m_extras.DelChild( ExtrasName );
    if ( GUCEF_DATATYPE_OBJECT != made.m_extras.GetNodeType() )
        made.m_extras.SetNodeType( GUCEF_DATATYPE_OBJECT );
    facts = made.m_extras.AddChild( ExtrasName, GUCEF_DATATYPE_OBJECT );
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
