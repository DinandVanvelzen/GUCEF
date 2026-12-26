/*
 *  assetpluginUNREAL: imports the hair cards, helmet meshes, hair materials and baked textures of a groom into the intermediate scene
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

#ifndef ASSETCONVERTERLIB_CHAIRROOTBINDER_H
#include "AssetConverterLib_CHairRootBinder.h"
#define ASSETCONVERTERLIB_CHAIRROOTBINDER_H
#endif /* ASSETCONVERTERLIB_CHAIRROOTBINDER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETREFERENCE_H
#include "AssetConverterLib_CAssetReference.h"
#define ASSETCONVERTERLIB_CASSETREFERENCE_H
#endif /* ASSETCONVERTERLIB_CASSETREFERENCE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALGROOMCONVERTER_H
#include "assetpluginUNREAL_CUnrealGroomConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALGROOMCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALGROOMCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHREADER_H
#include "assetpluginUNREAL_CUnrealStaticMeshReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHCONVERTER_H
#include "assetpluginUNREAL_CUnrealStaticMeshConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H
#include "assetpluginUNREAL_CUnrealMaterialImporter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H
#include "assetpluginUNREAL_CUnrealTextureConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H ? */

#include "assetpluginUNREAL_CUnrealGroomMeshImporter.h"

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const char* const SourceName = "unreal";

/** The number of skin influences per bound vertex, the number of CUnrealGroomConverter */
static const UInt32 MeshInfluences = CUnrealGroomConverter::BindInfluences;

/*-------------------------------------------------------------------------*/

bool
FindTopLevelExport( CUnrealPackage& package, const char* className, const CORE::CString& objectName, UInt32& exportIndex )
{GUCEF_TRACE;

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    bool found = false;
    for ( size_t e=0; e<exports.size(); ++e )
    {
        if ( !exports[ e ].outerIndex.IsNull() || package.GetClassName( exports[ e ] ) != className )
            continue;
        if ( exports[ e ].objectName == objectName )
        {
            exportIndex = (UInt32) e;
            return true;
        }
        if ( !found )
        {
            exportIndex = (UInt32) e;
            found = true;
        }
    }
    return found;
}

/*-------------------------------------------------------------------------*/

/**
 *  Binds every vertex of the submesh to the target: the skin influences of the surface point, and with a source the position
 *  carried by the frame of the root triangle and the normal and tangent directions by the deformation gradient of the root
 *  triangle (CHairRootBinder::TransferDirections). False with the reason in 'problem'.
 */
bool
BindSubMesh( const ASSETCONVERTER::CHairRootBinder& binder, const ASSETCONVERTER::CAssetSubMesh& target, const ASSETCONVERTER::CAssetSubMesh* source, ASSETCONVERTER::CAssetSubMesh& subMesh, CORE::CString& problem )
{GUCEF_TRACE;

    ASSETCONVERTER::CHairRootBinder::TUInt32Vector triangles;
    ASSETCONVERTER::CHairRootBinder::TFloatVector barycentrics, moved, distances;
    if ( !binder.Bind( subMesh.m_positions, MeshInfluences, triangles, barycentrics, subMesh.m_joints, subMesh.m_weights, moved, distances, problem ) )
        return false;
    subMesh.m_influencesPerVertex = MeshInfluences;
    const UInt32 vertexCount = (UInt32) ( subMesh.m_positions.size() / 3 );
    if ( GUCEF_NULL != source )
    {
        const bool tangentsOfFour = subMesh.m_tangents.size() == (size_t) vertexCount * 4;
        const bool tangentsOfThree = subMesh.m_tangents.size() == (size_t) vertexCount * 3;
        const bool hasNormals = subMesh.m_normals.size() == (size_t) vertexCount * 3;
        const size_t tangentStride = tangentsOfFour ? 4 : 3;
        for ( UInt32 v=0; v<vertexCount; ++v )
        {
            Float32* normal = hasNormals ? &subMesh.m_normals[ (size_t) v * 3 ] : GUCEF_NULL;
            Float32* tangent = ( tangentsOfFour || tangentsOfThree ) ? &subMesh.m_tangents[ (size_t) v * tangentStride ] : GUCEF_NULL;
            ASSETCONVERTER::CHairRootBinder::TransferDirections( *source, target, triangles[ v ], normal, tangent );
        }
    }
    subMesh.m_positions = moved;
    return true;
}

/*-------------------------------------------------------------------------*/

/** The index in the scene of the texture of an object path: one that has been added is found by its name, else it is converted */
Int32
AddTexture( const CORE::CString& objectPath, const CUnrealObjectPathResolver& resolver, CIUnrealOodleProvider* provider, const CORE::CString& folder, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    const CORE::CString name = CUnrealObjectPathResolver::ObjectNameOf( objectPath );
    for ( size_t t=0; t<scene.m_textures.size(); ++t )
        if ( !name.IsNULLOrEmpty() && scene.m_textures[ t ].m_name == name )
            return (Int32) t;
    CORE::CString vfsPath;
    if ( !resolver.ResolveReference( objectPath, ASSETCONVERTER::CAssetReference::KindUsesTexture, vfsPath ) )
    {
        report.AddWarning( SourceName, objectPath, "The texture " + objectPath + " is not in the pack: it is not imported" );
        return -1;
    }
    CUnrealPackage package;
    if ( !package.Open( vfsPath ) )
    {
        report.AddWarning( SourceName, objectPath, "The package of the texture " + objectPath + " cannot be read: " + package.GetError() );
        return -1;
    }
    Int32 index = -1;
    CUnrealTextureConverter::AddToScene( package, -1, provider, folder, scene, report, index );
    return index;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealGroomMeshImporter::SBinding::SBinding( void )
    : mesh( -1 )
    , subMesh( -1 )
    , skin( -1 )
    , source( GUCEF_NULL )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealGroomMeshImporter::AddMeshes( const CUnrealGroomReader& groom                       ,
                                     Int32 groomIndex                                      ,
                                     const SBinding& binding                               ,
                                     const CUnrealObjectPathResolver& resolver             ,
                                     CIUnrealOodleProvider* provider                       ,
                                     ASSETCONVERTER::CAssetScene& scene                    ,
                                     ASSETCONVERTER::CConversionReport& report             )
{GUCEF_TRACE;

    if ( groomIndex < 0 || (size_t) groomIndex >= scene.m_grooms.size() )
        return 0;
    const CORE::CString& name = groom.GetName();
    const CUnrealObjectProperties values( groom.GetProperties() );
    const UInt32 sourceCount = values.GetCount( "HairGroupsCards" ) + values.GetCount( "HairGroupsMeshes" );
    if ( 0 == sourceCount )
        return 0;

    // the target of the binding: a copy, the scene's list of meshes grows while the meshes are imported
    ASSETCONVERTER::CAssetSubMesh target;
    ASSETCONVERTER::CHairRootBinder binder;
    bool bind = false;
    if ( binding.mesh >= 0 )
    {
        if ( (size_t) binding.mesh >= scene.m_meshes.size() || binding.subMesh < 0 || (size_t) binding.subMesh >= scene.m_meshes[ (size_t) binding.mesh ].subMeshes.size() )
        {
            report.AddError( SourceName, name, "The groom " + name + ": the submesh the hair cards are to be bound to is not in the scene" );
            return 0;
        }
        target = scene.m_meshes[ (size_t) binding.mesh ].subMeshes[ (size_t) binding.subMesh ];
        CORE::CString problem;
        if ( !binder.SetTarget( target, binding.source, problem ) )
        {
            report.AddError( SourceName, name, "The hair cards of the groom " + name + " cannot be bound: " + problem );
            return 0;
        }
        bind = true;
    }

    GUCEF::map< CORE::CString, Int32 > imported;       // the object path of a mesh to its first mesh in the scene, -1: not imported
    UInt32 placed = 0;
    for ( UInt32 kind=0; kind<2; ++kind )
    {
        const CORE::CString property = 0 == kind ? "HairGroupsCards" : "HairGroupsMeshes";
        const CORE::CString geometry = 0 == kind ? ASSETCONVERTER::CAssetGroomLod::GeometryCards : ASSETCONVERTER::CAssetGroomLod::GeometryMeshes;
        const UInt32 count = values.GetCount( property );
        for ( UInt32 i=0; i<count; ++i )
        {
            const CORE::CString base = property + "/" + CORE::UInt32ToString( i ) + "/";
            const Int32 group = values.GetInt32( base + "GroupIndex", 0 );
            const Int32 lod = values.GetInt32( base + "LODIndex", 0 );
            const CORE::CString path = values.GetString( base + "ImportedMesh" );
            const CORE::CString subject = name + " " + property + "[" + CORE::UInt32ToString( i ) + "]";

            // the groom keeps one list of levels, that of group 0, with one mesh per group
            const ASSETCONVERTER::CAssetGroom& groomNow = scene.m_grooms[ (size_t) groomIndex ];
            if ( group < 0 || (size_t) group >= groomNow.groups.size() )
            {
                report.AddSkipped( SourceName, subject, "The source names group " + CORE::Int32ToString( group ) + ", the groom has " + CORE::UInt64ToString( groomNow.groups.size() ) + " groups: not imported" );
                continue;
            }
            if ( lod < 0 || (size_t) lod >= groomNow.lods.size() )
            {
                report.AddSkipped( SourceName, subject, "The source is for level " + CORE::Int32ToString( lod ) + " of group " + CORE::Int32ToString( group ) + ", the level table of the groom (that of group 0) has " + CORE::UInt64ToString( groomNow.lods.size() ) + " levels: not imported" );
                continue;
            }
            const CORE::CString own = CUnrealGroomConverter::GeometryTypeOf( values.GetString( "HairGroupsLOD/" + CORE::Int32ToString( group ) + "/LODs/" + CORE::Int32ToString( lod ) + "/GeometryType" ) );
            if ( groomNow.lods[ (size_t) lod ].geometryType != geometry && ( own.IsNULLOrEmpty() || own == groomNow.lods[ (size_t) lod ].geometryType ) )
            {
                // the level draws another kind of geometry in the group as well as in the table: the engine does not use the source there
                report.AddInfo( SourceName, subject, "The source gives " + geometry + " for level " + CORE::Int32ToString( lod ) + " of group " + CORE::Int32ToString( group ) + ", but that level is " + groomNow.lods[ (size_t) lod ].geometryType +
                                " in the asset: the engine does not draw the source at that level, not imported" );
                continue;
            }
            if ( groomNow.lods[ (size_t) lod ].geometryType != geometry || ( !own.IsNULLOrEmpty() && own != geometry ) )
            {
                report.AddSkipped( SourceName, subject, "The source gives " + geometry + " for level " + CORE::Int32ToString( lod ) + " of group " + CORE::Int32ToString( group ) + ", but that level is " +
                                   ( own.IsNULLOrEmpty() ? groomNow.lods[ (size_t) lod ].geometryType : own ) + " in the asset (the groom's level table is that of group 0 and holds " + groomNow.lods[ (size_t) lod ].geometryType + "): the one mesh per level and group of the scene cannot carry it, not imported" );
                continue;
            }
            if ( path.IsNULLOrEmpty() || "None" == path )
            {
                report.AddSkipped( SourceName, subject, "The source names no mesh: not imported" );
                continue;
            }

            Int32 first = -1;
            GUCEF::map< CORE::CString, Int32 >::const_iterator known = imported.find( path );
            if ( known != imported.end() )
                first = (*known).second;
            else
            {
                imported[ path ] = -1;
                CORE::CString vfsPath;
                if ( !resolver.ResolveReference( path, ASSETCONVERTER::CAssetReference::KindUsesMesh, vfsPath ) )
                {
                    report.AddSkipped( SourceName, subject, "The mesh " + path + " is not in the pack: not imported" );
                    continue;
                }
                CUnrealPackage package;
                if ( !package.Open( vfsPath ) )
                {
                    report.AddError( SourceName, subject, "The package of the mesh " + path + " cannot be read: " + package.GetError() );
                    continue;
                }
                UInt32 meshExport = 0;
                if ( !FindTopLevelExport( package, "StaticMesh", CUnrealObjectPathResolver::ObjectNameOf( path ), meshExport ) )
                {
                    report.AddSkipped( SourceName, subject, "The package of " + path + " holds no StaticMesh: not imported" );
                    continue;
                }
                CUnrealStaticMeshReader reader;
                CUnrealStaticMesh mesh;
                if ( !reader.Read( package, meshExport, provider, &report, mesh ) )
                {
                    if ( reader.IsProviderMissing() || reader.IsWithoutGeometry() )
                        report.AddSkipped( SourceName, subject, "Class StaticMesh: " + reader.GetError() );
                    else
                        report.AddError( SourceName, subject, reader.GetError() );
                    continue;
                }
                GUCEF::vector< Int32 > slotMaterials;
                CUnrealMaterialImporter::AddMaterialsOfSlots( package, mesh.materialSlots, resolver, scene, report, slotMaterials );
                first = (Int32) scene.m_meshes.size();
                UInt32 rootNode = 0;
                if ( !CUnrealStaticMeshConverter::AddToScene( mesh, slotMaterials, scene, report, rootNode ) )
                {
                    first = -1;
                    continue;
                }
                const Int32 last = (Int32) scene.m_meshes.size();
                if ( last <= first )
                {
                    first = -1;
                    continue;
                }
                imported[ path ] = first;
                if ( bind )
                {
                    UInt32 boundVertices = 0;
                    for ( Int32 m=first; m<last; ++m )
                    {
                        for ( size_t s=0; s<scene.m_meshes[ (size_t) m ].subMeshes.size(); ++s )
                        {
                            CORE::CString problem;
                            ASSETCONVERTER::CAssetSubMesh& subMesh = scene.m_meshes[ (size_t) m ].subMeshes[ s ];
                            if ( !BindSubMesh( binder, target, binding.source, subMesh, problem ) )
                            {
                                report.AddError( SourceName, subject, "The mesh " + path + " cannot be bound: " + problem );
                                break;
                            }
                            boundVertices += subMesh.GetVertexCount();
                        }
                    }
                    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
                        if ( scene.m_nodes[ n ].mesh >= first && scene.m_nodes[ n ].mesh < last )
                            scene.m_nodes[ n ].skin = binding.skin;
                    report.AddInfo( SourceName, subject, "Mesh " + mesh.name + ": " + CORE::UInt32ToString( boundVertices ) + " vertices bound to submesh " + CORE::Int32ToString( binding.subMesh ) + " of " + scene.m_meshes[ (size_t) binding.mesh ].name +
                                    " with " + CORE::UInt32ToString( MeshInfluences ) + " influences" + ( GUCEF_NULL != binding.source ? ", carried from the template source mesh (positions through the frame of the root triangle, normals and tangents through its deformation gradient)" : "" ) );
                }
                else
                    report.AddInfo( SourceName, subject, "Mesh " + mesh.name + " imported without a binding: the groom is not bound to a mesh" );
            }
            if ( first < 0 )
                continue;
            scene.m_grooms[ (size_t) groomIndex ].lods[ (size_t) lod ].groupMeshes[ (size_t) group ] = first;
            ++placed;
        }
    }
    return placed;
}

/*-------------------------------------------------------------------------*/

void
CUnrealGroomMeshImporter::AddMaterials( Int32 groomIndex                                     ,
                                        const CUnrealObjectPathResolver& resolver            ,
                                        ASSETCONVERTER::CAssetScene& scene                   ,
                                        ASSETCONVERTER::CConversionReport& report            )
{GUCEF_TRACE;

    if ( groomIndex < 0 || (size_t) groomIndex >= scene.m_grooms.size() )
        return;
    for ( size_t g=0; g<scene.m_grooms[ (size_t) groomIndex ].groups.size(); ++g )
    {
        const CORE::CString path = scene.m_grooms[ (size_t) groomIndex ].groups[ g ].extras.GetAttributeValue( "material" ).AsString();
        const CORE::CString slot = scene.m_grooms[ (size_t) groomIndex ].groups[ g ].extras.GetAttributeValue( "materialSlot" ).AsString();
        if ( path.IsNULLOrEmpty() || "None" == path )
            continue;
        const Int32 material = CUnrealMaterialImporter::AddMaterialOfPath( path, slot, resolver, scene, report );
        if ( material >= 0 )
            scene.m_grooms[ (size_t) groomIndex ].groups[ g ].extras.SetAttribute( "materialIndex", material );
    }
}

/*-------------------------------------------------------------------------*/

void
CUnrealGroomMeshImporter::AddTextures( Int32 groomIndex                                      ,
                                       const CORE::CString& bakedTexture                     ,
                                       const CORE::CString& highlightsMask                   ,
                                       const CUnrealObjectPathResolver& resolver             ,
                                       CIUnrealOodleProvider* provider                       ,
                                       const CORE::CString& folder                           ,
                                       ASSETCONVERTER::CAssetScene& scene                    ,
                                       ASSETCONVERTER::CConversionReport& report             )
{GUCEF_TRACE;

    if ( groomIndex < 0 || (size_t) groomIndex >= scene.m_grooms.size() )
        return;
    if ( !bakedTexture.IsNULLOrEmpty() )
    {
        const Int32 index = AddTexture( bakedTexture, resolver, provider, folder, scene, report );
        if ( index >= 0 )
            scene.m_grooms[ (size_t) groomIndex ].bakedTexture = index;
    }
    if ( !highlightsMask.IsNULLOrEmpty() )
    {
        const Int32 index = AddTexture( highlightsMask, resolver, provider, folder, scene, report );
        if ( index >= 0 )
            scene.m_grooms[ (size_t) groomIndex ].extras.SetAttribute( "highlightsMaskTexture", index );
    }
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
