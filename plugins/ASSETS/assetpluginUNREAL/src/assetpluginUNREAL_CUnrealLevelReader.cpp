/*
 *  assetpluginUNREAL: Reads the actors of a World export into a CUnrealLevel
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELREADER_H
#include "assetpluginUNREAL_CUnrealLevelReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELREADER_H ? */


#include <algorithm>
#include <math.h>

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#include "assetpluginUNREAL_CUnrealExportPropertyCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#include "AssetConverterLib_CVfsPaths.h"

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

/** The data the reader collects while it walks the packages of a level */
struct SReadState
{
    GUCEF::vector< CUnrealPackage* > packages;                  /**< by package slot */
    GUCEF::vector< GUCEF::vector< Int32 > > actorOfExport;      /**< by slot, by export: index in the actors, -1 for none */
    GUCEF::vector< GUCEF::vector< Int32 > > componentOfExport;  /**< by slot, by export: index in the components, -1 for none */
    GUCEF::map< CORE::CString, Int32 > componentByName;         /**< "<actor name>.<component name>" */
    GUCEF::vector< Int32 > actorOfComponent;                    /**< by component */
    GUCEF::map< CORE::CString, UInt32 > infoCounts;             /**< classes of actors that carry nothing to convert, with their count */
    CUnrealExportPropertyCache cache;
    CORE::CString::StringVector* notes;
    const CUnrealObjectPathResolver* resolver;
    GUCEF::map< CORE::CString, CUnrealPackage* > archetypePackages;     /**< by VFS path; null for a package that cannot be read; owned */
    UInt32 archetypeComponents;                                         /**< components and actors that took properties from their archetypes */
    UInt32 archetypeProperties;                                         /**< the properties they took */

    SReadState( void ) : packages(), actorOfExport(), componentOfExport(), componentByName(), actorOfComponent(), infoCounts(), cache(), notes( GUCEF_NULL ), resolver( GUCEF_NULL ),
                         archetypePackages(), archetypeComponents( 0 ), archetypeProperties( 0 ) {}

    ~SReadState()
    {GUCEF_TRACE;

        for ( GUCEF::map< CORE::CString, CUnrealPackage* >::iterator p = archetypePackages.begin(); p != archetypePackages.end(); ++p )
            delete (*p).second;
    }

    private:
    SReadState( const SReadState& src );
    SReadState& operator=( const SReadState& src );
};

/*-------------------------------------------------------------------------*/

void
CopyChildren( const CORE::CDataNode& from, CORE::CDataNode& to )
{GUCEF_TRACE;

    for ( CORE::CDataNode::const_iterator i = from.ConstBegin(); i != from.ConstEnd(); ++i )
        to.AddChild( **i );
}

/*-------------------------------------------------------------------------*/

/** Objects whose outer is the level and that are not actors */
bool
IsNonActorClass( const CORE::CString& className )
{GUCEF_TRACE;

    if ( "Model" == className || "ModelComponent" == className || "Polys" == className || "MetaData" == className || "CubeBuilder" == className ||
         "WorldThumbnailInfo" == className || "WorldSettings" == className )
        return true;
    if ( className.HasSubstr( "NavigationSystem" ) == 0 )
        return true;
    const UInt32 length = className.Length();
    return length >= 12 && className.SubstrFromRange( length - 12, length ) == "BrushBuilder";
}

/*-------------------------------------------------------------------------*/

/** Actors that exist for the editor or are generated and that nothing is converted from */
bool
IsInfoClass( const CORE::CString& className )
{GUCEF_TRACE;

    return "GroupActor" == className || "WorldPartitionHLOD" == className || "WorldPartitionMiniMap" == className ||
           "WorldDataLayers" == className || "Note" == className || "ProceduralFoliageVolume" == className;
}

/*-------------------------------------------------------------------------*/

/** The export index an object reference of the property points to, -1 when it is null or an import */
Int32
ExportOfReference( const CORE::CDataNode& properties, const CORE::CString& name, const CUnrealPackage& package )
{GUCEF_TRACE;

    const CUnrealObjectProperties view( properties );
    if ( !view.Has( name ) )
        return -1;
    const Int32 reference = view.GetInt32( name, 0 );
    if ( reference <= 0 )
        return -1;
    const CUnrealPackageIndex index( reference );
    return index.ToExportIndex() < package.GetExports().size() ? (Int32) index.ToExportIndex() : -1;
}

/*-------------------------------------------------------------------------*/

/** The actor properties of one export as read, empty when they cannot be read (with a note) */
void
ReadProperties( SReadState& state, CUnrealPackage& package, UInt32 exportIndex, const CORE::CString& what, CORE::CDataNode& target )
{GUCEF_TRACE;

    const CORE::CDataNode* properties = state.cache.Get( package, (Int32) exportIndex );
    if ( GUCEF_NULL != properties )
        CopyChildren( *properties, target );
    else
        state.notes->push_back( "The properties of " + what + " cannot be read: " + state.cache.GetError() );
}

/*-------------------------------------------------------------------------*/

/** The package of an import chain: the outermost import, with the names of the chain below it (object first) */
bool
SplitImportChain( const CUnrealPackage& package, UInt32 importIndex, CORE::CString& packageName, GUCEF::vector< CORE::CString >& names )
{GUCEF_TRACE;

    CUnrealPackageIndex current( -(Int32) importIndex - 1 );
    for ( UInt32 depth=0; depth<16 && current.IsImport() && current.ToImportIndex() < package.GetImports().size(); ++depth )
    {
        const CUnrealObjectImport& import = package.GetImports()[ current.ToImportIndex() ];
        if ( import.outerIndex.IsNull() )
        {
            packageName = import.objectName;
            return !names.empty();
        }
        names.push_back( import.objectName );
        current = import.outerIndex;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** The export of the package that the names of an import chain describe: the object named first, its outers named after it, the last one outside any object */
Int32
FindExportByChain( const CUnrealPackage& package, const GUCEF::vector< CORE::CString >& names )
{GUCEF_TRACE;

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    for ( UInt32 e=0; e<exports.size(); ++e )
    {
        if ( exports[ e ].objectName != names[ 0 ] )
            continue;
        const CUnrealObjectExport* current = &exports[ e ];
        bool matches = true;
        for ( size_t n=1; n<names.size() && matches; ++n )
        {
            if ( !current->outerIndex.IsExport() || current->outerIndex.ToExportIndex() >= exports.size() )
            {
                matches = false;
                break;
            }
            current = &exports[ current->outerIndex.ToExportIndex() ];
            matches = current->objectName == names[ n ];
        }
        if ( matches && !current->outerIndex.IsExport() )
            return (Int32) e;
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

/** Opens the package of a pack object path once, null when the pack does not hold it or it cannot be read */
CUnrealPackage*
OpenArchetypePackage( SReadState& state, const CORE::CString& packageName, const CUnrealReaderLimits& limits )
{GUCEF_TRACE;

    CORE::CString vfsPath;
    if ( GUCEF_NULL == state.resolver || !state.resolver->Resolve( packageName, vfsPath ) )
        return GUCEF_NULL;
    GUCEF::map< CORE::CString, CUnrealPackage* >::iterator found = state.archetypePackages.find( vfsPath );
    if ( found != state.archetypePackages.end() )
        return (*found).second;
    CUnrealPackage* opened = new CUnrealPackage();
    if ( !opened->Open( vfsPath, limits ) )
    {
        state.notes->push_back( "The package " + vfsPath + " of an archetype cannot be read: " + opened->GetError() );
        delete opened;
        opened = GUCEF_NULL;
    }
    state.archetypePackages[ vfsPath ] = opened;
    return opened;
}

/*-------------------------------------------------------------------------*/

/**
 *  Collects into 'archetype' the tagged properties of the archetype chain of an export that 'saved' does not hold. The archetype of an
 *  export is its template: an export of the same package, or an import that names an object of another package of the pack (the
 *  component of a Blueprint). The nearest archetype wins over the ones behind it. An archetype outside the pack (the default object of
 *  a native class) adds nothing: the defaults of native classes are those of the converters.
 */
void
ReadArchetypes( SReadState& state, CUnrealPackage& package, UInt32 exportIndex, const CORE::CDataNode& saved, CORE::CDataNode& archetype )
{GUCEF_TRACE;

    CUnrealPackage* current = &package;
    UInt32 currentExport = exportIndex;
    GUCEF::set< CORE::CString > visited;
    for ( UInt32 depth=0; depth<16; ++depth )
    {
        const CUnrealObjectExport& object = current->GetExports()[ currentExport ];
        CUnrealPackage* next = GUCEF_NULL;
        UInt32 nextExport = 0;
        if ( object.templateIndex.IsExport() )
        {
            if ( object.templateIndex.ToExportIndex() >= current->GetExports().size() || object.templateIndex.ToExportIndex() == currentExport )
                return;
            next = current;
            nextExport = object.templateIndex.ToExportIndex();
        }
        else
        if ( object.templateIndex.IsImport() )
        {
            CORE::CString packageName;
            GUCEF::vector< CORE::CString > names;
            if ( object.templateIndex.ToImportIndex() >= current->GetImports().size() || !SplitImportChain( *current, object.templateIndex.ToImportIndex(), packageName, names ) )
                return;
            next = OpenArchetypePackage( state, packageName, package.GetLimits() );
            if ( GUCEF_NULL == next )
                return;
            const Int32 found = FindExportByChain( *next, names );
            if ( found < 0 )
                return;
            nextExport = (UInt32) found;
        }
        else
            return;

        const CORE::CString key = next->GetSource().GetName() + "|" + CORE::UInt32ToString( nextExport );
        if ( !visited.insert( key ).second )
            return;
        const CORE::CDataNode* properties = state.cache.Get( *next, (Int32) nextExport );
        if ( GUCEF_NULL == properties )
        {
            state.notes->push_back( "The properties of the archetype " + next->GetExports()[ nextExport ].objectName + " cannot be read: " + state.cache.GetError() );
            return;
        }
        for ( CORE::CDataNode::const_iterator p = properties->ConstBegin(); p != properties->ConstEnd(); ++p )
        {
            const CORE::CString& name = (*p)->GetName();
            if ( name.IsNULLOrEmpty() || GUCEF_NULL != saved.FindChild( name ) || GUCEF_NULL != archetype.FindChild( name ) )
                continue;
            archetype.AddChild( **p );
            ++state.archetypeProperties;
        }
        current = next;
        currentExport = nextExport;
    }
}

/*-------------------------------------------------------------------------*/

/** The object path of the Blueprint class of an actor, empty for a native class */
CORE::CString
BlueprintClassPathOf( const CUnrealPackage& package, const CUnrealObjectExport& object )
{GUCEF_TRACE;

    if ( !object.classIndex.IsImport() || object.classIndex.ToImportIndex() >= package.GetImports().size() )
        return CORE::CString();
    const CUnrealObjectImport& import = package.GetImports()[ object.classIndex.ToImportIndex() ];
    if ( import.className.HasSubstr( "GeneratedClass" ) < 0 )
        return CORE::CString();
    return package.GetImportPath( object.classIndex.ToImportIndex() );
}

/*-------------------------------------------------------------------------*/

/** Takes the actors and their components of a package. levelExport is the export of the level in the package, -1 for an external actor package. */
void
ReadActorsOfPackage( SReadState& state, CUnrealPackage& package, Int32 slot, Int32 levelExport, CUnrealLevel& out )
{GUCEF_TRACE;

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    const CUnrealPackage::TImportVector& imports = package.GetImports();

    state.actorOfExport[ slot ].assign( exports.size(), -1 );
    state.componentOfExport[ slot ].assign( exports.size(), -1 );

    // the actors: objects of the level, or in an external package objects without outer or outside the package in the level
    for ( UInt32 i=0; i<exports.size(); ++i )
    {
        const CUnrealObjectExport& object = exports[ i ];
        bool isActor = false;
        if ( levelExport >= 0 )
            isActor = object.outerIndex.IsExport() && (Int32) object.outerIndex.ToExportIndex() == levelExport;
        else
        if ( object.outerIndex.IsNull() )
            isActor = true;
        else
        if ( object.outerIndex.IsImport() && object.outerIndex.ToImportIndex() < imports.size() )
            isActor = "Level" == imports[ object.outerIndex.ToImportIndex() ].className;
        if ( !isActor )
            continue;

        const CORE::CString className = package.GetClassName( object );
        if ( IsNonActorClass( className ) )
            continue;

        CUnrealLevel::SActor actor;
        actor.name = object.objectName;
        actor.className = className;
        actor.classPath = BlueprintClassPathOf( package, object );
        actor.exportIndex = (Int32) i;
        actor.packageSlot = slot;
        ReadProperties( state, package, i, "the actor " + object.objectName, actor.properties );
        {
            const UInt32 before = state.archetypeProperties;
            ReadArchetypes( state, package, i, actor.properties, actor.archetype );
            if ( state.archetypeProperties > before )
                ++state.archetypeComponents;
        }
        const CUnrealObjectProperties view( actor.properties );
        actor.label = view.GetString( "ActorLabel" );
        actor.editorOnly = view.GetBool( "bIsEditorOnlyActor", false );
        if ( IsInfoClass( className ) )
            ++state.infoCounts[ className ];

        state.actorOfExport[ slot ][ i ] = (Int32) out.actors.size();
        out.actors.push_back( actor );
    }

    // the components: objects whose outer is an actor
    for ( UInt32 i=0; i<exports.size(); ++i )
    {
        const CUnrealObjectExport& object = exports[ i ];
        if ( !object.outerIndex.IsExport() || object.outerIndex.ToExportIndex() >= exports.size() )
            continue;
        const Int32 actorIndex = state.actorOfExport[ slot ][ object.outerIndex.ToExportIndex() ];
        if ( actorIndex < 0 )
            continue;

        CUnrealLevel::SComponent component;
        component.name = object.objectName;
        component.className = package.GetClassName( object );
        component.exportIndex = (Int32) i;
        component.packageSlot = slot;
        ReadProperties( state, package, i, "the component " + object.objectName, component.properties );
        {
            const UInt32 before = state.archetypeProperties;
            ReadArchetypes( state, package, i, component.properties, component.archetype );
            if ( state.archetypeProperties > before )
                ++state.archetypeComponents;
        }
        component.attachSocket = CUnrealObjectProperties( component.properties ).GetString( "AttachSocketName" );
        if ( "None" == component.attachSocket )
            component.attachSocket.Clear();

        const Int32 componentIndex = (Int32) out.components.size();
        state.componentOfExport[ slot ][ i ] = componentIndex;
        state.actorOfComponent.push_back( actorIndex );
        CUnrealLevel::SActor& actor = out.actors[ (size_t) actorIndex ];
        actor.components.push_back( (UInt32) componentIndex );
        state.componentByName[ actor.name + "." + component.name ] = componentIndex;
        out.components.push_back( component );
    }

    // the root components
    for ( UInt32 i=0; i<exports.size(); ++i )
    {
        const Int32 actorIndex = state.actorOfExport[ slot ][ i ];
        if ( actorIndex < 0 )
            continue;
        CUnrealLevel::SActor& actor = out.actors[ (size_t) actorIndex ];
        const Int32 rootExport = ExportOfReference( actor.properties, "RootComponent", package );
        if ( rootExport >= 0 )
            actor.rootComponent = state.componentOfExport[ slot ][ (size_t) rootExport ];
    }
}

/*-------------------------------------------------------------------------*/

/** The names an import is reached by, the object first: [ component, actor, level, package ] */
void
NameChainOfImport( const CUnrealPackage& package, UInt32 importIndex, GUCEF::vector< CORE::CString >& names )
{GUCEF_TRACE;

    CUnrealPackageIndex current( -(Int32) importIndex - 1 );
    for ( UInt32 depth=0; depth<16 && current.IsImport() && current.ToImportIndex() < package.GetImports().size(); ++depth )
    {
        const CUnrealObjectImport& import = package.GetImports()[ current.ToImportIndex() ];
        names.push_back( import.objectName );
        current = import.outerIndex;
    }
}

/*-------------------------------------------------------------------------*/

/** The component the AttachParent of a component points to, -1 when it is not set or is not in the level */
Int32
FindAttachParent( const SReadState& state, const CUnrealLevel& level, const CUnrealLevel::SComponent& component, bool& referenced )
{GUCEF_TRACE;

    referenced = false;
    const CUnrealObjectProperties view( component.properties );
    if ( !view.Has( "AttachParent" ) )
        return -1;
    const Int32 reference = view.GetInt32( "AttachParent", 0 );
    if ( 0 == reference )
        return -1;
    referenced = true;

    const CUnrealPackage& package = *state.packages[ (size_t) component.packageSlot ];
    const CUnrealPackageIndex index( reference );
    if ( index.IsExport() )
    {
        if ( index.ToExportIndex() >= package.GetExports().size() )
            return -1;
        return state.componentOfExport[ (size_t) component.packageSlot ][ index.ToExportIndex() ];
    }

    // an import: the component of an actor that sits in another package of the level, found by actor and component name
    if ( index.ToImportIndex() >= package.GetImports().size() )
        return -1;
    GUCEF::vector< CORE::CString > names;
    NameChainOfImport( package, index.ToImportIndex(), names );
    if ( names.size() < 2 )
        return -1;
    GUCEF::map< CORE::CString, Int32 >::const_iterator found = state.componentByName.find( names[ 1 ] + "." + names[ 0 ] );
    return found == state.componentByName.end() ? -1 : found->second;
}

/*-------------------------------------------------------------------------*/

/** The streaming levels: objects of the world whose class is a level streaming class */
void
ReadStreamingLevels( SReadState& state, CUnrealPackage& package, UInt32 worldExport, CUnrealLevel& out )
{GUCEF_TRACE;

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    for ( UInt32 i=0; i<exports.size(); ++i )
    {
        const CUnrealObjectExport& object = exports[ i ];
        if ( !object.outerIndex.IsExport() || object.outerIndex.ToExportIndex() != worldExport )
            continue;
        const CORE::CString className = package.GetClassName( object );
        if ( className.HasSubstr( "LevelStreaming" ) != 0 )
            continue;
        if ( className.Length() >= 6 && className.SubstrFromRange( className.Length() - 6, className.Length() ) == "Editor" )
            continue;

        CORE::CDataNode properties;
        ReadProperties( state, package, i, "the streaming level " + object.objectName, properties );
        const CUnrealObjectProperties view( properties );

        CUnrealLevel::SStreamingLevel streaming;
        streaming.className = className;
        streaming.worldPath = view.GetString( "WorldAsset" );
        if ( streaming.worldPath.IsNULLOrEmpty() )
            streaming.worldPath = view.GetString( "PackageName" );

        const char* const translationNames[] = { "LevelTransform/translation", "LevelTransform/Translation" };
        const char* const rotationNames[] = { "LevelTransform/rotation", "LevelTransform/Rotation" };
        const char* const scaleNames[] = { "LevelTransform/scale3D", "LevelTransform/Scale3D" };
        for ( UInt32 n=0; n<2; ++n )
        {
            if ( view.Has( translationNames[ n ] ) )
            {
                streaming.translation[ 0 ] = view.GetComponent( translationNames[ n ], "x", 0.0 );
                streaming.translation[ 1 ] = view.GetComponent( translationNames[ n ], "y", 0.0 );
                streaming.translation[ 2 ] = view.GetComponent( translationNames[ n ], "z", 0.0 );
            }
            if ( view.Has( rotationNames[ n ] ) )
            {
                streaming.rotation[ 0 ] = view.GetComponent( rotationNames[ n ], "x", 0.0 );
                streaming.rotation[ 1 ] = view.GetComponent( rotationNames[ n ], "y", 0.0 );
                streaming.rotation[ 2 ] = view.GetComponent( rotationNames[ n ], "z", 0.0 );
                streaming.rotation[ 3 ] = view.GetComponent( rotationNames[ n ], "w", 1.0 );
            }
            if ( view.Has( scaleNames[ n ] ) )
            {
                streaming.scale[ 0 ] = view.GetComponent( scaleNames[ n ], "x", 1.0 );
                streaming.scale[ 1 ] = view.GetComponent( scaleNames[ n ], "y", 1.0 );
                streaming.scale[ 2 ] = view.GetComponent( scaleNames[ n ], "z", 1.0 );
            }
        }
        out.streamingLevels.push_back( streaming );
    }
}

/*-------------------------------------------------------------------------*/

/** The VFS folder of the external actor packages of a level and the folder of its external objects, empty when the place of the level is not known */
bool
ExternalFolders( const CUnrealPackage& worldPackage, CORE::CString& actorFolder, CORE::CString& objectFolder )
{GUCEF_TRACE;

    const CORE::CString path = worldPackage.GetSource().GetName().ReplaceChar( '\\', '/' );
    const CORE::CString prefixed = "/" + path;
    const Int32 content = prefixed.HasSubstr( "/Content/" );
    if ( content < 0 )
        return false;
    const CORE::CString contentRoot = prefixed.SubstrFromRange( 1, (UInt32) content + 8 );

    // /Game/A/B/Map: the map path below the mount is A/B/Map
    CORE::CString packageName = CUnrealObjectPathResolver::PackageNameOfFile( worldPackage.GetSummary().packageName, path );
    if ( packageName.IsNULLOrEmpty() || '/' != packageName[ 0 ] )
        return false;
    const Int32 mountEnd = packageName.HasChar( '/', 1, true );
    if ( mountEnd < 0 )
        return false;
    const CORE::CString mapPath = packageName.SubstrFromRange( (UInt32) mountEnd + 1, packageName.Length() );
    if ( mapPath.IsNULLOrEmpty() )
        return false;
    actorFolder = contentRoot + "/__ExternalActors__/" + mapPath;
    objectFolder = contentRoot + "/__ExternalObjects__/" + mapPath;
    return true;
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------*/

CUnrealLevelReader::CUnrealLevelReader( void )
    : m_packages()
    , m_ownedFrom( 1 )
    , m_error()
    , m_notes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealLevelReader::~CUnrealLevelReader()
{GUCEF_TRACE;

    ClearExternalPackages();
}

/*-------------------------------------------------------------------------*/

void
CUnrealLevelReader::ClearExternalPackages( void )
{GUCEF_TRACE;

    for ( size_t i=m_ownedFrom; i<m_packages.size(); ++i )
        delete m_packages[ i ];
    m_packages.clear();
}

/*-------------------------------------------------------------------------*/

bool
CUnrealLevelReader::Read( CUnrealPackage& worldPackage, UInt32 worldExport, const CUnrealObjectPathResolver& resolver, CUnrealLevel& out )
{GUCEF_TRACE;

    ClearExternalPackages();
    m_notes.clear();
    m_error.Clear();
    out.Clear();
    m_packages.push_back( &worldPackage );

    if ( !worldPackage.IsOpen() || worldExport >= worldPackage.GetExports().size() )
    {
        m_error = "The world export is not in the package";
        return false;
    }
    const CUnrealObjectExport& world = worldPackage.GetExports()[ worldExport ];
    if ( "World" != worldPackage.GetClassName( world ) )
    {
        m_error = "The export " + world.objectName + " is not a World but a " + worldPackage.GetClassName( world );
        return false;
    }
    out.name = world.objectName;
    out.packageName = CUnrealObjectPathResolver::PackageNameOfFile( worldPackage.GetSummary().packageName, worldPackage.GetSource().GetName() );

    // the level is the export of class Level in the world; WorldSettings and the streaming levels are found the same way
    const CUnrealPackage::TExportVector& exports = worldPackage.GetExports();
    Int32 levelExport = -1;
    Int32 settingsExport = -1;
    for ( UInt32 i=0; i<exports.size(); ++i )
    {
        const CORE::CString className = worldPackage.GetClassName( exports[ i ] );
        if ( -1 == levelExport && "Level" == className && exports[ i ].outerIndex.IsExport() && exports[ i ].outerIndex.ToExportIndex() == worldExport )
            levelExport = (Int32) i;
        else
        if ( -1 == settingsExport && "WorldSettings" == className )
            settingsExport = (Int32) i;
    }
    if ( levelExport < 0 )
    {
        for ( UInt32 i=0; i<exports.size(); ++i )
            if ( "Level" == worldPackage.GetClassName( exports[ i ] ) )
            {
                levelExport = (Int32) i;
                break;
            }
    }
    if ( levelExport < 0 )
    {
        m_error = "The world " + out.name + " has no Level object";
        return false;
    }

    SReadState state;
    state.notes = &m_notes;
    state.resolver = &resolver;
    state.packages.push_back( &worldPackage );
    state.actorOfExport.resize( 1 );
    state.componentOfExport.resize( 1 );

    CORE::CDataNode levelProperties;
    ReadProperties( state, worldPackage, (UInt32) levelExport, "the level " + exports[ (size_t) levelExport ].objectName, levelProperties );
    {
        const CUnrealObjectProperties view( levelProperties );
        out.usesExternalActors = view.GetBool( "bUseExternalActors", false );
        out.partitioned = view.GetBool( "bIsPartitioned", false );
    }

    if ( settingsExport >= 0 )
    {
        ReadProperties( state, worldPackage, (UInt32) settingsExport, "the world settings", out.worldSettings );
        const CUnrealObjectProperties view( out.worldSettings );
        if ( view.Has( "WorldToMeters" ) && fabs( view.GetDouble( "WorldToMeters", 100.0 ) - 100.0 ) > 1e-6 )
            m_notes.push_back( "The world uses WorldToMeters " + CORE::ToString( view.GetDouble( "WorldToMeters", 100.0 ) ) + " instead of 100" );
    }

    ReadStreamingLevels( state, worldPackage, worldExport, out );
    ReadActorsOfPackage( state, worldPackage, 0, levelExport, out );

    // the external actor packages, in the order of their paths
    if ( out.usesExternalActors )
    {
        CORE::CString actorFolder;
        CORE::CString objectFolder;
        if ( !ExternalFolders( worldPackage, actorFolder, objectFolder ) )
            m_notes.push_back( "The level uses external actors but the place of its package is not known: the external actors are not read" );
        else
        {
            VFS::CVFS::TStringVector files;
            VFS::CVfsGlobal::Instance()->GetVfs().GetFileList( files, actorFolder, true, true, CORE::CString::EmptyStringSet, 1000000 );
            std::sort( files.begin(), files.end() );
            for ( size_t i=0; i<files.size(); ++i )
            {
                const CORE::CString extension = ASSETCONVERTER::CVfsPaths::ExtensionOf( files[ i ] ).Lowercase();
                if ( "uasset" != extension )
                    continue;
                CUnrealPackage* external = new CUnrealPackage();
                if ( !external->Open( files[ i ], worldPackage.GetLimits() ) )
                {
                    m_notes.push_back( "The external actor package " + files[ i ] + " cannot be read: " + external->GetError() );
                    delete external;
                    continue;
                }
                const Int32 slot = (Int32) m_packages.size();
                m_packages.push_back( external );
                state.packages.push_back( external );
                state.actorOfExport.resize( (size_t) slot + 1 );
                state.componentOfExport.resize( (size_t) slot + 1 );
                out.externalPackages.push_back( files[ i ] );
                ReadActorsOfPackage( state, *external, slot, -1, out );
            }

            VFS::CVFS::TStringVector objectFiles;
            VFS::CVfsGlobal::Instance()->GetVfs().GetFileList( objectFiles, objectFolder, true, true, CORE::CString::EmptyStringSet, 1000000 );
            if ( !objectFiles.empty() )
                m_notes.push_back( "Info: " + CORE::UInt32ToString( (UInt32) objectFiles.size() ) + " external object packages of the level are not read" );
        }
    }

    // the attachment of the components: AttachParent, else the root component of the actor
    for ( size_t c=0; c<out.components.size(); ++c )
    {
        CUnrealLevel::SComponent& component = out.components[ c ];
        const Int32 actorIndex = state.actorOfComponent[ c ];
        const CUnrealLevel::SActor& actor = out.actors[ (size_t) actorIndex ];
        bool referenced = false;
        Int32 parent = FindAttachParent( state, out, component, referenced );
        if ( referenced && parent < 0 )
            m_notes.push_back( "The attach parent of the component " + actor.name + "." + component.name + " is not in the level" );
        if ( !referenced && actor.rootComponent >= 0 && actor.rootComponent != (Int32) c )
            parent = actor.rootComponent;
        if ( parent == (Int32) c )
            parent = -1;
        component.parent = parent;
    }

    // a chain of parents that leads back to its start is cut at the component that closes it
    for ( size_t c=0; c<out.components.size(); ++c )
    {
        Int32 at = out.components[ c ].parent;
        for ( size_t depth=0; at >= 0 && depth<=out.components.size(); ++depth )
        {
            if ( at == (Int32) c )
            {
                m_notes.push_back( "The attachment of the component " + out.components[ c ].name + " leads back to itself: cut" );
                out.components[ c ].parent = -1;
                break;
            }
            at = out.components[ (size_t) at ].parent;
        }
    }

    // the actor attachment: the root component of an actor that attaches to a component of another actor
    for ( size_t a=0; a<out.actors.size(); ++a )
    {
        CUnrealLevel::SActor& actor = out.actors[ a ];
        if ( actor.rootComponent < 0 )
            continue;
        const Int32 parent = out.components[ (size_t) actor.rootComponent ].parent;
        if ( parent >= 0 && state.actorOfComponent[ (size_t) parent ] != (Int32) a )
            actor.attachParentActor = state.actorOfComponent[ (size_t) parent ];
    }

    for ( GUCEF::map< CORE::CString, UInt32 >::const_iterator i = state.infoCounts.begin(); i != state.infoCounts.end(); ++i )
        m_notes.push_back( "Info: " + CORE::UInt32ToString( i->second ) + " actors of class " + i->first + " are editor or generated data and nothing is converted from them" );

    if ( state.archetypeComponents > 0 )
        m_notes.push_back( "Info: " + CORE::UInt32ToString( state.archetypeComponents ) + " components and actors took " + CORE::UInt32ToString( state.archetypeProperties ) + " properties from their archetypes" );

    state.cache.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

const GUCEF::vector< CUnrealPackage* >&
CUnrealLevelReader::GetPackages( void ) const
{GUCEF_TRACE;

    return m_packages;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealLevelReader::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUnrealLevelReader::GetNotes( void ) const
{GUCEF_TRACE;

    return m_notes;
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
