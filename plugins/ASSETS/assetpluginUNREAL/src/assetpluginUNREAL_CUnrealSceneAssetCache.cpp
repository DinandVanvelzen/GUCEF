/*
 *  assetpluginUNREAL: Converts the assets that the actors of a level refer to once per level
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSCENEASSETCACHE_H
#include "assetpluginUNREAL_CUnrealSceneAssetCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSCENEASSETCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSCENEASSETCACHE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#include "assetpluginUNREAL_CUnrealPropertyReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALARCHIVEREADER_H
#include "assetpluginUNREAL_CUnrealArchiveReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALARCHIVEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALARCHIVEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H
#include "assetpluginUNREAL_CUnrealMaterialImporter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALIMPORTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARASYSTEMCONVERTER_H
#include "assetpluginUNREAL_CUnrealNiagaraSystemConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARASYSTEMCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARASYSTEMCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADEREADER_H
#include "assetpluginUNREAL_CUnrealCascadeReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADECONVERTER_H
#include "assetpluginUNREAL_CUnrealCascadeConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDCUECONVERTER_H
#include "assetpluginUNREAL_CUnrealSoundCueConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDCUECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDCUECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHREADER_H
#include "assetpluginUNREAL_CUnrealSkeletalMeshReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHCONVERTER_H
#include "assetpluginUNREAL_CUnrealSkeletalMeshConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOCKETREADER_H
#include "assetpluginUNREAL_CUnrealSocketReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOCKETREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOCKETREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTCONVERTER_H
#include "assetpluginUNREAL_CUnrealBlueprintConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTREADER_H
#include "assetpluginUNREAL_CUnrealBlueprintReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALINSTANCEDMESHREADER_H
#include "assetpluginUNREAL_CUnrealInstancedMeshReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALINSTANCEDMESHREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALINSTANCEDMESHREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCOLLISIONCONVERTER_H
#include "assetpluginUNREAL_CUnrealCollisionConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCOLLISIONCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCOLLISIONCONVERTER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETREFERENCE_H
#include "AssetConverterLib_CAssetReference.h"
#define ASSETCONVERTERLIB_CASSETREFERENCE_H
#endif /* ASSETCONVERTERLIB_CASSETREFERENCE_H ? */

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
//      IMPLEMENTATION                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The object name of an object path: the text behind the first dot, the whole text when there is no dot */
CORE::CString
ObjectNameOfPath( const CORE::CString& objectPath )
{GUCEF_TRACE;

    const Int32 dot = objectPath.HasChar( '.' );
    return dot >= 0 ? objectPath.SubstrFromRange( (UInt32) dot + 1, objectPath.Length() ) : objectPath;
}

static const char* const SourceName = "unreal";

/** The index of the top level export of the class: the one named 'objectName', else the first of the class */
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

}; /* anonymous namespace */

/*-------------------------------------------------------------------------*/

CUnrealSceneAssetCache::SSkeletalEntry::SSkeletalEntry( void )
    : valid( false )
    , exportIndex( 0 )
    , mesh()
    , slotMaterials()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealSceneAssetCache::SMeshSlots::SMeshSlots( void )
    : valid( false )
    , slotNames()
    , defaultMaterials()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealSceneAssetCache::CUnrealSceneAssetCache( const CUnrealObjectPathResolver& resolver, CIUnrealOodleProvider* provider, const CORE::CString& textureFolder, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
    : m_resolver( &resolver )
    , m_provider( provider )
    , m_textureFolder( textureFolder )
    , m_scene( &scene )
    , m_report( &report )
    , m_templatesRoot( -1 )
    , m_meshSlots()
    , m_materials()
    , m_particleTemplates()
    , m_audioEffects()
    , m_skeletalMeshes()
    , m_blueprints()
    , m_meshPackages()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealSceneAssetCache::~CUnrealSceneAssetCache()
{GUCEF_TRACE;

    for ( TSkeletalMeshMap::iterator m = m_skeletalMeshes.begin(); m != m_skeletalMeshes.end(); ++m )
        delete (*m).second;
    for ( TBlueprintMap::iterator b = m_blueprints.begin(); b != m_blueprints.end(); ++b )
        delete (*b).second;
}

/*-------------------------------------------------------------------------*/

CUnrealSceneAssetCache::SBlueprintComponent::SBlueprintComponent( void )
    : name()
    , className()
    , ownerClass()
    , parentIndex( -1 )
    , templateExport( -1 )
    , properties( "properties" )
    , node( 0 )
    , orderIndex( 0 )
    , meshPath()
    , meshVfsPath()
    , instanced( false )
    , hasInstanceData( false )
    , customDataFloats( 0 )
    , transforms()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealSceneAssetCache::SBlueprintTemplate::SBlueprintTemplate( void )
    : root( -1 )
    , assetPath()
    , problem()
    , components()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnrealSceneAssetCache::ReadMeshSlots( const CORE::CString& meshPath, SMeshSlots& slots )
{GUCEF_TRACE;

    CORE::CString vfsPath;
    if ( !m_resolver->Resolve( meshPath, vfsPath ) )
        return false;
    CUnrealPackage package;
    if ( !package.Open( vfsPath ) )
        return false;

    // the export of the mesh: the one the object path names, else the first static mesh
    const CORE::CString objectName = ObjectNameOfPath( meshPath );
    const CUnrealPackage::TExportVector& exports = package.GetExports();
    Int32 meshExport = -1;
    for ( size_t e=0; e<exports.size(); ++e )
    {
        if ( "StaticMesh" != package.GetClassName( exports[ e ] ) )
            continue;
        if ( exports[ e ].objectName == objectName )
        {
            meshExport = (Int32) e;
            break;
        }
        if ( meshExport < 0 )
            meshExport = (Int32) e;
    }
    if ( meshExport < 0 )
        return false;

    CUnrealArchiveReader reader;
    if ( !package.OpenPropertyRange( (UInt32) meshExport, reader ) )
        return false;
    CORE::CDataNode root( "root" );
    CUnrealPropertyReader properties( package );
    if ( !properties.ReadExport( reader, root, "StaticMesh" ) )
        return false;
    const CUnrealObjectProperties values( root );

    UInt32 slotCount = values.GetCount( "StaticMaterials" );
    const bool legacy = 0 == slotCount;
    if ( legacy )
        slotCount = values.GetCount( "Materials" );
    for ( UInt32 s=0; s<slotCount && s<4096; ++s )
    {
        CUnrealPackageIndex material;
        CORE::CString slotName;
        if ( legacy )
            material = CUnrealPackageIndex( values.GetInt32( "Materials/" + CORE::UInt32ToString( s ), 0 ) );
        else
        {
            const CORE::CString base = "StaticMaterials/" + CORE::UInt32ToString( s ) + "/";
            material = CUnrealPackageIndex( values.GetInt32( base + "MaterialInterface", 0 ) );
            slotName = values.GetString( base + "MaterialSlotName" );
        }
        CORE::CString objectPath;
        if ( material.IsImport() && material.ToImportIndex() < package.GetImports().size() )
            objectPath = package.GetImportPath( material.ToImportIndex() );
        else
        if ( material.IsExport() && material.ToExportIndex() < package.GetExports().size() )
            objectPath = package.GetExportPath( material.ToExportIndex() );
        slots.slotNames.push_back( slotName );
        slots.defaultMaterials.push_back( objectPath );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSceneAssetCache::GetMeshSlots( const CORE::CString& meshPath, CORE::CString::StringVector& slotNames, CORE::CString::StringVector& defaultMaterials )
{GUCEF_TRACE;

    slotNames.clear();
    defaultMaterials.clear();

    TMeshSlotMap::iterator known = m_meshSlots.find( meshPath );
    if ( known == m_meshSlots.end() )
    {
        SMeshSlots slots;
        slots.valid = ReadMeshSlots( meshPath, slots );
        known = m_meshSlots.insert( TMeshSlotMap::value_type( meshPath, slots ) ).first;
    }
    if ( !(*known).second.valid )
        return false;
    slotNames = (*known).second.slotNames;
    defaultMaterials = (*known).second.defaultMaterials;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUnrealSceneAssetCache::GetOverrideMaterialNames( const CORE::CString& meshPath, bool meshResolved, const CORE::CString::StringVector& overrides, CORE::CString::StringVector& names, bool& overridesBeyondSlots )
{GUCEF_TRACE;

    overridesBeyondSlots = false;
    size_t count = overrides.size();
    if ( meshResolved )
    {
        CORE::CString::StringVector slotNames;
        CORE::CString::StringVector defaultMaterials;
        if ( GetMeshSlots( meshPath, slotNames, defaultMaterials ) )
        {
            if ( overrides.size() > slotNames.size() )
                overridesBeyondSlots = true;
            if ( slotNames.size() > count )
                count = slotNames.size();
        }
    }
    names.assign( count, CORE::CString() );
    for ( size_t o=0; o<overrides.size(); ++o )
    {
        if ( overrides[ o ].IsNULLOrEmpty() )
            continue;
        const Int32 index = GetMaterial( overrides[ o ] );
        if ( index >= 0 && (size_t) index < m_scene->materials.size() )
            names[ o ] = m_scene->materials[ (size_t) index ].name;
    }
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealSceneAssetCache::GetMaterial( const CORE::CString& materialPath )
{GUCEF_TRACE;

    if ( materialPath.IsNULLOrEmpty() )
        return -1;
    TMaterialMap::const_iterator known = m_materials.find( materialPath );
    if ( known != m_materials.end() )
        return (*known).second;
    const Int32 index = CUnrealMaterialImporter::AddMaterialOfPath( materialPath, ObjectNameOfPath( materialPath ), *m_resolver, *m_scene, *m_report );
    m_materials[ materialPath ] = index;
    return index;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealSceneAssetCache::ConvertParticleSystem( const CORE::CString& systemPath, bool cascade )
{GUCEF_TRACE;

    CORE::CString vfsPath;
    if ( !m_resolver->Resolve( systemPath, vfsPath ) )
    {
        m_scene->AddUnresolvedReference( ASSETCONVERTER::CAssetReference::KindDependsOn, systemPath );
        return -1;
    }
    m_scene->AddReference( ASSETCONVERTER::CAssetReference::KindDependsOn, vfsPath, systemPath );
    m_scene->AddDependency( vfsPath );

    CUnrealPackage package;
    if ( !package.Open( vfsPath ) )
    {
        m_report->AddWarning( SourceName, systemPath, "The package of the particle system cannot be opened: " + package.GetError() );
        return -1;
    }
    UInt32 systemExport = 0;
    if ( !FindTopLevelExport( package, cascade ? "ParticleSystem" : "NiagaraSystem", ObjectNameOfPath( systemPath ), systemExport ) )
    {
        m_report->AddWarning( SourceName, systemPath, CORE::CString( "The package holds no " ) + ( cascade ? "ParticleSystem" : "NiagaraSystem" ) );
        return -1;
    }

    UInt32 root = 0;
    bool converted = false;
    if ( cascade )
    {
        CUnrealCascadeReader reader;
        CUnrealCascade system;
        if ( !reader.Read( package, systemExport, system ) )
        {
            m_report->AddWarning( SourceName, systemPath, "The particle system cannot be read: " + reader.GetError() );
            return -1;
        }
        for ( size_t n=0; n<reader.GetNotes().size(); ++n )
            m_report->AddInfo( SourceName, system.name, reader.GetNotes()[ n ] );
        converted = CUnrealCascadeConverter::AddToScene( package, system, *m_resolver, *m_scene, *m_report, root );
    }
    else
        converted = CUnrealNiagaraSystemConverter::AddToScene( package, systemExport, *m_resolver, *m_scene, *m_report, root, m_provider, m_textureFolder );
    if ( !converted )
        return -1;
    m_scene->SetParent( root, (Int32) GetTemplatesRoot() );
    return (Int32) root;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealSceneAssetCache::GetParticleTemplate( const CORE::CString& systemPath, bool cascade )
{GUCEF_TRACE;

    if ( systemPath.IsNULLOrEmpty() )
        return -1;
    TTemplateMap::const_iterator known = m_particleTemplates.find( systemPath );
    if ( known != m_particleTemplates.end() )
        return (*known).second;
    const Int32 root = ConvertParticleSystem( systemPath, cascade );
    m_particleTemplates[ systemPath ] = root;
    return root;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealSceneAssetCache::GetAudioEffect( const CORE::CString& soundPath )
{GUCEF_TRACE;

    if ( soundPath.IsNULLOrEmpty() )
        return -1;
    TMaterialMap::const_iterator known = m_audioEffects.find( soundPath );
    if ( known != m_audioEffects.end() )
        return (*known).second;
    Int32 effect = -1;
    if ( !CUnrealSoundConverter::AddToScene( *m_resolver, soundPath, m_provider, m_textureFolder, *m_scene, *m_report, effect ) )
        effect = -1;
    m_audioEffects[ soundPath ] = effect;
    return effect;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSceneAssetCache::ReadSkeletalMesh( const CORE::CString& meshPath, CUnrealPackage& package, SSkeletalEntry& entry )
{GUCEF_TRACE;

    if ( !FindTopLevelExport( package, "SkeletalMesh", ObjectNameOfPath( meshPath ), entry.exportIndex ) )
    {
        m_report->AddWarning( SourceName, meshPath, "The package holds no SkeletalMesh" );
        return false;
    }
    CUnrealSkeletalMeshReader reader;
    if ( !reader.Read( package, entry.exportIndex, entry.mesh ) )
    {
        m_report->AddWarning( SourceName, meshPath, "The skeletal mesh cannot be read: " + reader.GetError() );
        return false;
    }
    for ( size_t n=0; n<reader.GetNotes().size(); ++n )
        m_report->AddInfo( SourceName, meshPath, reader.GetNotes()[ n ] );
    entry.slotMaterials.assign( entry.mesh.materialSlots.size(), -1 );
    CUnrealMaterialImporter::AddMaterialsOfMesh( package, entry.mesh, *m_resolver, *m_scene, *m_report, entry.slotMaterials );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSceneAssetCache::PlaceSkeletalMesh( const CORE::CString& meshPath, const CORE::CString::StringVector& overrideMaterials, UInt32 parentNode, UInt32& meshRoot )
{GUCEF_TRACE;

    CORE::CString vfsPath;
    if ( !m_resolver->Resolve( meshPath, vfsPath ) )
    {
        m_scene->AddUnresolvedReference( ASSETCONVERTER::CAssetReference::KindUsesMesh, meshPath );
        return false;
    }
    TSkeletalMeshMap::const_iterator known = m_skeletalMeshes.find( meshPath );
    if ( known != m_skeletalMeshes.end() && !(*known).second->valid )
        return false;
    m_scene->AddReference( ASSETCONVERTER::CAssetReference::KindUsesMesh, vfsPath, meshPath );
    m_scene->AddDependency( vfsPath );

    CUnrealPackage package;
    if ( !package.Open( vfsPath ) )
    {
        m_report->AddWarning( SourceName, meshPath, "The package of the skeletal mesh cannot be opened: " + package.GetError() );
        return false;
    }

    SSkeletalEntry* entry = GUCEF_NULL;
    SSkeletalEntry local;
    if ( known != m_skeletalMeshes.end() )
        entry = (*known).second;
    else
    {
        const bool cache = m_skeletalMeshes.size() < MaxCachedSkeletalMeshes;
        SSkeletalEntry* fresh = cache ? new SSkeletalEntry : &local;
        fresh->valid = ReadSkeletalMesh( meshPath, package, *fresh );
        if ( cache )
            m_skeletalMeshes[ meshPath ] = fresh;
        entry = fresh;
        if ( !entry->valid )
            return false;
    }

    GUCEF::vector< Int32 > slotMaterials = entry->slotMaterials;
    for ( size_t o=0; o<overrideMaterials.size() && o<slotMaterials.size(); ++o )
        if ( !overrideMaterials[ o ].IsNULLOrEmpty() )
        {
            const Int32 material = GetMaterial( overrideMaterials[ o ] );
            if ( material >= 0 )
                slotMaterials[ o ] = material;
        }

    if ( !CUnrealSkeletalMeshConverter::AddToScene( entry->mesh, slotMaterials, *m_scene, *m_report, meshRoot ) )
        return false;
    m_scene->SetParent( meshRoot, (Int32) parentNode );
    CUnrealSocketReader::AddToScene( package, entry->exportIndex, entry->mesh.skeletonAsset, *m_resolver, meshRoot, *m_scene, *m_report );
    CUnrealCollisionConverter::AddPhysicsAssetColliders( package, entry->exportIndex, *m_resolver, meshRoot, *m_scene, *m_report );
    return true;
}

/*-------------------------------------------------------------------------*/

/** The meshes and instanced components of a Blueprint in a level: references to the mesh packages, and the instances kept as data of the template */
class CBlueprintPlacer : public CUnrealBlueprintConverter::IMeshPlacer
{
    public:

    CBlueprintPlacer( CUnrealSceneAssetCache& cache, CUnrealPackage& package, const CORE::CString& generatedClass, CUnrealSceneAssetCache::SBlueprintTemplate& info )
        : m_cache( cache )
        , m_package( package )
        , m_generatedClass( generatedClass )
        , m_info( info )
        , m_instancedNodes()
        , m_instances()
        , m_unreadInherited()
    {GUCEF_TRACE;

    }

    virtual ~CBlueprintPlacer()
    {GUCEF_TRACE;

    }

    virtual bool PlaceStaticMesh( const CORE::CString& meshObjectPath, const CORE::CString::StringVector& overrideMaterialPaths, UInt32 parentNode, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
    {GUCEF_TRACE;

        CORE::CString vfsPath;
        const bool resolved = m_cache.ResolveMeshPackage( meshObjectPath, vfsPath );
        CORE::CDataNode& extras = scene.nodes[ parentNode ].extras;
        extras.SetAttribute( CORE::CString( "staticMesh" ), CORE::CVariant( meshObjectPath ) );
        if ( !resolved )
            return false;
        scene.nodes[ parentNode ].prefabInstance = vfsPath;
        if ( !overrideMaterialPaths.empty() )
        {
            CORE::CString::StringVector names;
            bool beyond = false;
            m_cache.GetOverrideMaterialNames( meshObjectPath, true, overrideMaterialPaths, names, beyond );
            ASSETCONVERTER::CAssetPrefabInstance instance;
            instance.node = parentNode;
            instance.sourcePrefab = vfsPath;
            instance.overrides.SetValuesOfChildByName( "materials", names );
            m_instances.push_back( instance );
        }
        return true;
    }

    virtual bool PlaceInstancedStaticMesh( const CORE::CString& componentName, const CORE::CString& meshObjectPath, const CORE::CString::StringVector& overrideMaterialPaths, UInt32 node, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
    {GUCEF_TRACE;

        m_instancedNodes.insert( node );
        if ( !meshObjectPath.IsNULLOrEmpty() )
        {
            CORE::CString vfsPath;
            m_cache.ResolveMeshPackage( meshObjectPath, vfsPath );
            scene.nodes[ node ].extras.SetAttribute( CORE::CString( "staticMesh" ), CORE::CVariant( meshObjectPath ) );
        }
        return true;
    }

    virtual void ComponentConverted( const CORE::CString& componentName, const CORE::CString& className, const CORE::CString& ownerClass, UInt32 index, Int32 parentIndex, Int32 templateExport, const CORE::CDataNode& properties, UInt32 node )
    {GUCEF_TRACE;

        CUnrealSceneAssetCache::SBlueprintComponent component;
        component.name = componentName;
        component.className = className;
        component.ownerClass = ownerClass;
        component.parentIndex = parentIndex;
        component.templateExport = templateExport;
        component.node = node;
        for ( CORE::CDataNode::const_iterator c = properties.ConstBegin(); c != properties.ConstEnd(); ++c )
            component.properties.AddChild( **c );
        const CUnrealObjectProperties props( component.properties );
        component.meshPath = props.GetString( "StaticMesh" );
        if ( "None" == component.meshPath )
            component.meshPath.Clear();
        if ( !component.meshPath.IsNULLOrEmpty() )
            m_cache.ResolveMeshPackage( component.meshPath, component.meshVfsPath );
        component.instanced = m_instancedNodes.find( node ) != m_instancedNodes.end();

        if ( component.instanced && templateExport >= 0 )
        {
            if ( ownerClass == m_generatedClass )
            {
                CUnrealInstancedMeshReader::TInstanceVector instances;
                CORE::CString error;
                if ( CUnrealInstancedMeshReader::Read( m_package, (UInt32) templateExport, instances, component.hasInstanceData, component.customDataFloats, error ) )
                {
                    component.transforms.reserve( instances.size() * ASSETCONVERTER::CAssetInstanceBatch::FloatsPerInstance );
                    for ( size_t i=0; i<instances.size(); ++i )
                    {
                        const CUnrealInstancedMeshReader::SInstance& source = instances[ i ];
                        for ( UInt32 a=0; a<3; ++a )
                            component.transforms.push_back( (Float32) source.translation[ a ] );
                        for ( UInt32 a=0; a<4; ++a )
                            component.transforms.push_back( (Float32) source.rotation[ a ] );
                        for ( UInt32 a=0; a<3; ++a )
                            component.transforms.push_back( (Float32) source.scale[ a ] );
                    }
                }
                else
                {
                    component.hasInstanceData = false;
                    m_unreadInherited.push_back( "The instances of the component " + componentName + " cannot be read: " + error );
                }
            }
            else
                m_unreadInherited.push_back( "The instances of the component " + componentName + " belong to the parent Blueprint " + ownerClass + ": they are not read from its template" );
        }
        m_info.components.push_back( component );
    }

    const GUCEF::vector< ASSETCONVERTER::CAssetPrefabInstance >& GetPrefabInstances( void ) const
    {GUCEF_TRACE;

        return m_instances;
    }

    const CORE::CString::StringVector& GetNotes( void ) const
    {GUCEF_TRACE;

        return m_unreadInherited;
    }

    private:

    CBlueprintPlacer( const CBlueprintPlacer& src );            /**< not implemented */
    CBlueprintPlacer& operator=( const CBlueprintPlacer& src ); /**< not implemented */

    CUnrealSceneAssetCache& m_cache;
    CUnrealPackage& m_package;
    CORE::CString m_generatedClass;
    CUnrealSceneAssetCache::SBlueprintTemplate& m_info;
    GUCEF::set< UInt32 > m_instancedNodes;
    GUCEF::vector< ASSETCONVERTER::CAssetPrefabInstance > m_instances;
    CORE::CString::StringVector m_unreadInherited;
};

/*-------------------------------------------------------------------------*/

bool
CUnrealSceneAssetCache::ResolveMeshPackage( const CORE::CString& meshPath, CORE::CString& vfsPath )
{GUCEF_TRACE;

    TPathTextMap::const_iterator known = m_meshPackages.find( meshPath );
    if ( known == m_meshPackages.end() )
    {
        CORE::CString resolved;
        if ( m_resolver->Resolve( meshPath, resolved ) )
            m_scene->AddReference( ASSETCONVERTER::CAssetReference::KindUsesMesh, resolved, meshPath );
        else
        {
            resolved.Clear();
            m_scene->AddUnresolvedReference( ASSETCONVERTER::CAssetReference::KindUsesMesh, meshPath );
            m_report->AddWarning( SourceName, meshPath, "The static mesh " + meshPath + " of a Blueprint is not in the pack: the component keeps its node without a mesh" );
        }
        known = m_meshPackages.insert( TPathTextMap::value_type( meshPath, resolved ) ).first;
    }
    vfsPath = (*known).second;
    return !vfsPath.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealSceneAssetCache::ConvertBlueprint( const CORE::CString& classPath, SBlueprintTemplate& info )
{GUCEF_TRACE;

    // the Blueprint asset is the class path without the suffix _C of the generated class
    const CORE::CString suffix = "_C";
    const CORE::CString blueprintPath = classPath.Length() > suffix.Length() && classPath.EndsWith( suffix ) ? classPath.SubstrFromRange( 0, classPath.Length() - suffix.Length() ) : classPath;

    CORE::CString vfsPath;
    if ( !m_resolver->Resolve( blueprintPath, vfsPath ) )
    {
        m_scene->AddUnresolvedReference( ASSETCONVERTER::CAssetReference::KindInstancesPrefab, blueprintPath );
        info.assetPath = blueprintPath;
        info.problem = "the Blueprint " + blueprintPath + " is not in the pack";
        return -1;
    }
    info.assetPath = vfsPath;
    m_scene->AddReference( ASSETCONVERTER::CAssetReference::KindInstancesPrefab, vfsPath, blueprintPath );
    m_scene->AddDependency( vfsPath );

    CUnrealPackage package;
    if ( !package.Open( vfsPath ) )
    {
        info.problem = "the package of the Blueprint " + blueprintPath + " cannot be opened: " + package.GetError();
        m_report->AddWarning( SourceName, blueprintPath, info.problem );
        return -1;
    }
    const CORE::CString name = ObjectNameOfPath( blueprintPath );
    Int32 blueprintExport = package.FindExport( name );
    if ( blueprintExport < 0 )
    {
        info.problem = "the package of the Blueprint " + blueprintPath + " holds no object of that name";
        m_report->AddWarning( SourceName, blueprintPath, info.problem );
        return -1;
    }
    CUnrealBlueprintReader reader;
    CUnrealBlueprint blueprint;
    if ( !reader.Read( package, (UInt32) blueprintExport, blueprint ) )
    {
        info.problem = "the Blueprint " + blueprintPath + " cannot be read: " + reader.GetError();
        m_report->AddWarning( SourceName, blueprintPath, info.problem );
        return -1;
    }
    for ( size_t n=0; n<reader.GetNotes().size(); ++n )
        m_report->AddInfo( SourceName, blueprint.name, reader.GetNotes()[ n ] );

    CBlueprintPlacer placer( *this, package, blueprint.generatedClassName, info );
    UInt32 root = 0;
    if ( !CUnrealBlueprintConverter::AddToScene( blueprint, *m_resolver, placer, *m_scene, *m_report, root ) )
    {
        info.components.clear();
        info.problem = "the Blueprint " + blueprintPath + " is not an actor Blueprint or cannot be converted";
        return -1;
    }
    for ( size_t n=0; n<placer.GetNotes().size(); ++n )
        m_report->AddInfo( SourceName, blueprint.name, placer.GetNotes()[ n ] );
    m_scene->SetParent( root, (Int32) GetTemplatesRoot() );

    // the overrides of the materials belong to the prefab the converter made
    if ( !m_scene->prefabs.empty() && m_scene->prefabs.back().rootNode == root )
        for ( size_t i=0; i<placer.GetPrefabInstances().size(); ++i )
            m_scene->prefabs.back().instances.push_back( placer.GetPrefabInstances()[ i ] );

    // the position of every node in the depth first order that Place() copies in
    GUCEF::map< UInt32, UInt32 > orderOf;
    ASSETCONVERTER::CAssetScene::TUInt32Vector pending;
    pending.push_back( root );
    UInt32 position = 0;
    while ( !pending.empty() && position <= m_scene->nodes.size() )
    {
        const UInt32 current = pending.back();
        pending.pop_back();
        orderOf[ current ] = position++;
        const ASSETCONVERTER::CAssetScene::TUInt32Vector& children = m_scene->nodes[ current ].children;
        for ( size_t c=children.size(); c>0; --c )
            pending.push_back( children[ c-1 ] );
    }
    for ( size_t c=0; c<info.components.size(); ++c )
        info.components[ c ].orderIndex = orderOf[ info.components[ c ].node ];
    return (Int32) root;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealSceneAssetCache::GetBlueprintTemplate( const CORE::CString& classPath )
{GUCEF_TRACE;

    if ( classPath.IsNULLOrEmpty() )
        return -1;
    TBlueprintMap::const_iterator known = m_blueprints.find( classPath );
    if ( known != m_blueprints.end() )
        return (*known).second->root;
    SBlueprintTemplate* info = new SBlueprintTemplate;
    m_blueprints[ classPath ] = info;
    info->root = ConvertBlueprint( classPath, *info );
    return info->root;
}

/*-------------------------------------------------------------------------*/

const CUnrealSceneAssetCache::SBlueprintTemplate*
CUnrealSceneAssetCache::GetBlueprintInfo( const CORE::CString& classPath ) const
{GUCEF_TRACE;

    TBlueprintMap::const_iterator known = m_blueprints.find( classPath );
    return known == m_blueprints.end() ? GUCEF_NULL : (*known).second;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSceneAssetCache::Place( UInt32 templateRoot, UInt32 parentNode, UInt32& newRoot )
{GUCEF_TRACE;

    // the nodes of the template in the order CloneSubtree copies them: depth first, the root first
    ASSETCONVERTER::CAssetScene::TUInt32Vector order;
    if ( (size_t) templateRoot < m_scene->nodes.size() )
    {
        ASSETCONVERTER::CAssetScene::TUInt32Vector pending;
        pending.push_back( templateRoot );
        while ( !pending.empty() && order.size() < m_scene->nodes.size() )
        {
            const UInt32 current = pending.back();
            pending.pop_back();
            order.push_back( current );
            const ASSETCONVERTER::CAssetScene::TUInt32Vector& children = m_scene->nodes[ current ].children;
            for ( size_t c=children.size(); c>0; --c )
                pending.push_back( children[ c-1 ] );
        }
    }
    if ( !m_scene->CloneSubtree( templateRoot, (Int32) parentNode, newRoot ) )
        return false;

    // the sound emitters at a node of the template play at the copy of the node; the ones with a particle system belong to that
    // system, which the copies share
    const size_t emitterCount = m_scene->soundEmitters.size();
    for ( size_t e=0; e<emitterCount; ++e )
    {
        ASSETCONVERTER::CAssetSoundEmitter emitter = m_scene->soundEmitters[ e ];
        if ( emitter.node < 0 || emitter.particleSystem >= 0 )
            continue;
        Int32 copyNode = -1;
        for ( size_t i=0; i<order.size() && copyNode < 0; ++i )
            if ( order[ i ] == (UInt32) emitter.node )
                copyNode = (Int32) ( newRoot + i );
        if ( copyNode < 0 )
            continue;
        emitter.node = copyNode;
        emitter.name = emitter.name + "#" + CORE::UInt32ToString( (UInt32) copyNode );
        m_scene->soundEmitters.push_back( emitter );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealSceneAssetCache::GetTemplatesRoot( void )
{GUCEF_TRACE;

    if ( m_templatesRoot < 0 )
    {
        m_templatesRoot = (Int32) m_scene->AddNode( "templates" );
        m_scene->nodes[ (size_t) m_templatesRoot ].extras.SetAttribute( "gucefTemplates", true );
    }
    return (UInt32) m_templatesRoot;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
