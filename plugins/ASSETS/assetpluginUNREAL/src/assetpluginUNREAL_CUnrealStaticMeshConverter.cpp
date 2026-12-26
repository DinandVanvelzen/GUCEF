/*
 *  assetpluginUNREAL: Static meshes into the intermediate scene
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHCONVERTER_H
#include "assetpluginUNREAL_CUnrealStaticMeshConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHCONVERTER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const SourceName = "unreal";

/*-------------------------------------------------------------------------*/

MATH::CCoordinateSystem
CUnrealStaticMeshConverter::GetCoordinateSystem( void )
{GUCEF_TRACE;

    // The models of Unreal packs coincide with the Godot and FBX forms of the same models after the swap of Y and Z:
    // X to the right, Z up, the front of a model toward -Y. This is the form in which the
    // engine receives models that were modelled with a +Z front (the Unity and Godot habit), not the +X forward axis of the engine itself.
    return MATH::CCoordinateSystem( MATH::SIGNEDAXIS_POSITIVE_X, MATH::SIGNEDAXIS_POSITIVE_Z, MATH::SIGNEDAXIS_NEGATIVE_Y, 100.0 );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealStaticMeshConverter::TurnsTriangles( void )
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealStaticMeshConverter::MakeMesh( const CUnrealStaticMesh& mesh, UInt32 lodIndex, bool numberedName, const GUCEF::vector< Int32 >& slotMaterials, ASSETCONVERTER::CAssetMesh& assetMesh )
{GUCEF_TRACE;

    if ( lodIndex >= mesh.lods.size() )
        return false;
    const CUnrealStaticMesh::SLod& lod = mesh.lods[ lodIndex ];
    assetMesh = ASSETCONVERTER::CAssetMesh();
    assetMesh.name = numberedName ? mesh.name + "_LOD" + CORE::UInt32ToString( lodIndex ) : mesh.name;
    for ( size_t s=0; s<lod.sections.size(); ++s )
    {
        const CUnrealStaticMesh::SSection& section = lod.sections[ s ];
        if ( section.indices.empty() )
            continue;
        ASSETCONVERTER::CAssetSubMesh subMesh;
        subMesh.m_materialIndex = section.slot >= 0 && (size_t) section.slot < slotMaterials.size() ? slotMaterials[ (size_t) section.slot ] : -1;
        subMesh.m_positions = section.positions;
        subMesh.m_normals = section.normals;
        subMesh.m_tangents = section.tangents;
        subMesh.m_colours = section.colours;
        for ( UInt32 u=0; u<lod.uvSetCount && u<ASSETCONVERTER::CAssetSubMesh::MaxUvSets; ++u )
            subMesh.m_uvSets[ u ] = section.uvSets[ u ];
        subMesh.m_indices = section.indices;
        if ( TurnsTriangles() )
            subMesh.ReverseWinding();
        assetMesh.subMeshes.push_back( subMesh );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealStaticMeshConverter::AddToScene( const CUnrealStaticMesh& mesh                  ,
                                        const GUCEF::vector< Int32 >& slotMaterials    ,
                                        ASSETCONVERTER::CAssetScene& scene             ,
                                        ASSETCONVERTER::CConversionReport& report      ,
                                        UInt32& rootNode                               )
{GUCEF_TRACE;

    if ( mesh.lods.empty() )
    {
        report.AddError( SourceName, mesh.name, "The static mesh has no levels of detail" );
        return false;
    }
    const UInt32 holder = scene.AddNode( mesh.name );
    rootNode = holder;
    ASSETCONVERTER::CAssetLodGroup group;
    group.m_name = mesh.name;
    bool anyScreenSize = false;
    UInt32 authored = 0;
    for ( size_t l=0; l<mesh.lods.size(); ++l )
        if ( !mesh.lods[ l ].generated )
            ++authored;
    for ( size_t l=0; l<mesh.lods.size(); ++l )
    {
        const CUnrealStaticMesh::SLod& lod = mesh.lods[ l ];
        if ( lod.generated )
            continue;
        ASSETCONVERTER::CAssetMesh assetMesh;
        MakeMesh( mesh, (UInt32) l, authored > 1, slotMaterials, assetMesh );
        scene.m_meshes.push_back( assetMesh );
        const UInt32 meshNode = scene.AddNode( assetMesh.name, (Int32) holder );
        scene.m_nodes[ meshNode ].mesh = (Int32) scene.m_meshes.size() - 1;
        group.AddLevel( meshNode, lod.screenSize > 0.0f ? lod.screenSize : -1.0f );
        anyScreenSize = anyScreenSize || lod.screenSize > 0.0f;
    }

    // the levels the engine generates: the position in the levels of the source is the index, the base level is named by its source model
    UInt32 generatedCount = 0;
    for ( size_t l=0; l<mesh.lods.size(); ++l )
    {
        const CUnrealStaticMesh::SLod& lod = mesh.lods[ l ];
        if ( !lod.generated )
            continue;
        UInt32 base = 0;
        bool found = false;
        for ( size_t b=0; b<l && !found; ++b )
            if ( mesh.lods[ b ].sourceIndex == lod.baseLodModel )
            {
                base = (UInt32) b;
                found = true;
            }
        if ( !found )
        {
            report.AddSkipped( SourceName, mesh.name, "source model " + CORE::UInt32ToString( lod.sourceIndex ) + " is generated from source model " + CORE::UInt32ToString( lod.baseLodModel ) + ", which is not a level before it that the mesh holds: the level is not made" );
            continue;
        }
        ASSETCONVERTER::CAssetLodGroup::SGeneratedLevel level;
        level.lodIndex = (UInt32) l;
        level.screenRelativeHeight = lod.screenSize > 0.0f ? lod.screenSize : -1.0f;
        level.percentTriangles = lod.percentTriangles;
        level.percentVertices = lod.percentVertices;
        level.maxDeviation = lod.maxDeviation;
        level.pixelError = lod.pixelError;
        level.baseLevel = base;
        level.criterion = lod.criterion;
        group.m_generated.push_back( level );
        anyScreenSize = anyScreenSize || lod.screenSize > 0.0f;
        ++generatedCount;
    }
    group.m_autoScreenSize = mesh.autoScreenSize;
    group.m_sourceGroup = mesh.lodGroup;
    group.m_nanite = mesh.nanite;
    if ( mesh.nanite )
        group.m_extras = mesh.naniteSettings;
    if ( group.m_levels.size() > 1 || generatedCount > 0 || mesh.nanite || !mesh.lodGroup.IsNULLOrEmpty() )
    {
        scene.m_lodGroups.push_back( group );
        scene.m_nodes[ holder ].lodGroup = (Int32) scene.m_lodGroups.size() - 1;
        if ( group.GetSourceLevelCount() > 1 && !anyScreenSize && !mesh.autoScreenSize )
            report.AddApproximation( SourceName, mesh.name, "the mesh states no screen sizes for its LODs: the levels are in the order of the LODs" );
    }
    report.AddInfo( SourceName, mesh.name, "Static mesh with " + CORE::UInt64ToString( mesh.lods.size() ) + " LODs (" + CORE::UInt32ToString( generatedCount ) + " generated by the engine), " + CORE::UInt32ToString( mesh.GetVertexCount( 0 ) ) + " vertices and " + CORE::UInt32ToString( mesh.GetTriangleCount( 0 ) ) + " triangles in the first LOD" );
    return true;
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
