/*
 *  assetpluginUNREAL: The meshes that particle systems draw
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
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPARTICLEMESHCACHE_H
#include "assetpluginUNREAL_CUnrealParticleMeshCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPARTICLEMESHCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPARTICLEMESHCACHE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALENGINEMESHES_H
#include "assetpluginUNREAL_CUnrealEngineMeshes.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALENGINEMESHES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALENGINEMESHES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHCONVERTER_H
#include "assetpluginUNREAL_CUnrealStaticMeshConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHREADER_H
#include "assetpluginUNREAL_CUnrealStaticMeshReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H
#include "assetpluginUNREAL_CUnrealMaterialImporter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const char* const SourceName = "unreal";

/** The index of the top level StaticMesh export whose object path is the path, else the one named like the path, else -1 */
Int32
FindStaticMeshExport( CUnrealPackage& package, const CORE::CString& objectPath )
{GUCEF_TRACE;

    const CORE::CString name = CUnrealObjectPathResolver::ObjectNameOf( objectPath );
    const CUnrealPackage::TExportVector& exports = package.GetExports();
    for ( size_t e=0; e<exports.size(); ++e )
    {
        if ( !exports[ e ].outerIndex.IsNull() || package.GetClassName( exports[ e ] ) != "StaticMesh" )
            continue;
        if ( package.GetExportPath( (UInt32) e ) == objectPath || ( !name.IsNULLOrEmpty() && exports[ e ].objectName == name ) )
            return (Int32) e;
    }
    return -1;
}

/** The level of detail the mesh draws: the requested one, else the closest authored level before it */
UInt32
ChooseLod( const CUnrealStaticMesh& mesh, UInt32 requested )
{GUCEF_TRACE;

    UInt32 lod = requested < mesh.lods.size() ? requested : (UInt32) mesh.lods.size() - 1;
    while ( lod > 0 && mesh.lods[ lod ].generated )
        --lod;
    return lod;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealParticleMeshCache::CUnrealParticleMeshCache( const CUnrealObjectPathResolver& resolver, CIUnrealOodleProvider* provider, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
    : m_resolver( resolver )
    , m_provider( provider )
    , m_scene( scene )
    , m_report( report )
    , m_entries()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Int32
CUnrealParticleMeshCache::GetMesh( CUnrealPackage& package, const CORE::CString& objectPath, UInt32 lodLevel, const CORE::CString& subject, GUCEF::vector< Int32 >* slotMaterials )
{GUCEF_TRACE;

    const CORE::CString key = objectPath + "|" + CORE::UInt32ToString( lodLevel );
    TEntryMap::const_iterator known = m_entries.find( key );
    if ( known != m_entries.end() )
    {
        if ( GUCEF_NULL != slotMaterials )
            *slotMaterials = (*known).second.slotMaterials;
        return (*known).second.index;
    }
    SEntry entry;
    entry.index = -1;
    m_entries[ key ] = entry;
    if ( objectPath.IsNULLOrEmpty() || objectPath.Equals( "None", false ) )
        return -1;

    CUnrealStaticMesh mesh;
    CORE::CString vfsPath;
    if ( CUnrealEngineMeshes::IsEngineMesh( objectPath ) )
    {
        CORE::CString note;
        CORE::CString refusal;
        if ( !CUnrealEngineMeshes::Make( objectPath, mesh, note, refusal ) )
        {
            m_report.AddSkipped( SourceName, subject, refusal );
            return -1;
        }
        if ( !note.IsNULLOrEmpty() )
            m_report.AddApproximation( SourceName, subject, note );
        entry.slotMaterials.assign( mesh.materialSlots.size(), -1 );
    }
    else
    {
        CUnrealPackage opened;
        CUnrealPackage* source = &package;
        Int32 meshExport = FindStaticMeshExport( package, objectPath );
        if ( meshExport < 0 )
        {
            if ( !m_resolver.ResolveReference( objectPath, ASSETCONVERTER::CAssetReference::KindUsesMesh, vfsPath ) )
            {
                m_report.AddSkipped( SourceName, subject, "The mesh " + objectPath + " of the mesh renderer is not in the pack: the particles have no mesh" );
                return -1;
            }
            if ( !opened.Open( vfsPath ) )
            {
                m_report.AddError( SourceName, subject, "The package of the mesh " + objectPath + " cannot be read: " + opened.GetError() );
                return -1;
            }
            meshExport = FindStaticMeshExport( opened, objectPath );
            if ( meshExport < 0 )
            {
                m_report.AddSkipped( SourceName, subject, "The package of " + objectPath + " holds no StaticMesh: the particles have no mesh" );
                return -1;
            }
            source = &opened;
            m_scene.AddDependency( vfsPath );
        }
        CUnrealStaticMeshReader reader;
        if ( !reader.Read( *source, (UInt32) meshExport, m_provider, &m_report, mesh ) )
        {
            if ( reader.IsProviderMissing() || reader.IsWithoutGeometry() )
                m_report.AddSkipped( SourceName, subject, "Class StaticMesh: " + reader.GetError() );
            else
                m_report.AddError( SourceName, subject, reader.GetError() );
            return -1;
        }
        CUnrealMaterialImporter::AddMaterialsOfSlots( *source, mesh.materialSlots, m_resolver, m_scene, m_report, entry.slotMaterials );
    }
    if ( mesh.lods.empty() )
    {
        m_report.AddSkipped( SourceName, subject, "The static mesh " + objectPath + " has no levels of detail" );
        return -1;
    }
    const UInt32 lod = ChooseLod( mesh, lodLevel );
    ASSETCONVERTER::CAssetMesh assetMesh;
    if ( !CUnrealStaticMeshConverter::MakeMesh( mesh, lod, false, entry.slotMaterials, assetMesh ) || assetMesh.subMeshes.empty() )
    {
        m_report.AddSkipped( SourceName, subject, "The static mesh " + objectPath + " has no geometry in level " + CORE::UInt32ToString( lod ) );
        return -1;
    }
    if ( lod != lodLevel && lodLevel > 0 )
        m_report.AddApproximation( SourceName, subject, "the mesh " + objectPath + " has no authored level of detail " + CORE::UInt32ToString( lodLevel ) + ": level " + CORE::UInt32ToString( lod ) + " is drawn" );
    m_scene.m_meshes.push_back( assetMesh );
    entry.index = (Int32) m_scene.m_meshes.size() - 1;
    m_entries[ key ] = entry;
    if ( GUCEF_NULL != slotMaterials )
        *slotMaterials = entry.slotMaterials;
    return entry.index;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
