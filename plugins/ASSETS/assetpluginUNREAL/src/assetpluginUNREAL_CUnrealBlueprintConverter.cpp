/*
 *  assetpluginUNREAL: Puts a Blueprint into the scene as a prefab with its component tree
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTCONVERTER_H
#include "assetpluginUNREAL_CUnrealBlueprintConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTREADER_H
#include "assetpluginUNREAL_CUnrealBlueprintReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOCKETREADER_H
#include "assetpluginUNREAL_CUnrealSocketReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOCKETREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOCKETREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#include "assetpluginUNREAL_CUnrealTransformMath.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H ? */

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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCOLLISIONCONVERTER_H
#include "assetpluginUNREAL_CUnrealCollisionConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCOLLISIONCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCOLLISIONCONVERTER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPREFAB_H
#include "AssetConverterLib_CAssetPrefab.h"
#define ASSETCONVERTERLIB_CASSETPREFAB_H
#endif /* ASSETCONVERTERLIB_CASSETPREFAB_H ? */

#ifndef ASSETCONVERTERLIB_CASSETREFERENCE_H
#include "AssetConverterLib_CAssetReference.h"
#define ASSETCONVERTERLIB_CASSETREFERENCE_H
#endif /* ASSETCONVERTERLIB_CASSETREFERENCE_H ? */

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

namespace {

static const char* const SourceName = "unreal";

/*-------------------------------------------------------------------------*/

CORE::CString
LastPathElement( const CORE::CString& path )
{GUCEF_TRACE;

    Int32 cut = -1;
    for ( UInt32 i=0; i<path.Length(); ++i )
        if ( '.' == path[ i ] || ':' == path[ i ] )
            cut = (Int32) i;
    return cut < 0 ? path : path.SubstrFromRange( (UInt32) cut + 1, path.Length() );
}

/*-------------------------------------------------------------------------*/

/** The name of the object in an object path: the text behind the first dot, the whole text when there is no dot */
CORE::CString
ObjectNameOf( const CORE::CString& objectPath )
{GUCEF_TRACE;

    const Int32 dot = objectPath.HasChar( '.' );
    return dot >= 0 ? objectPath.SubstrFromRange( (UInt32) dot + 1, objectPath.Length() ) : objectPath;
}

/*-------------------------------------------------------------------------*/

/** The path of a Blueprint asset from the path of its generated class (the suffix _C of the object name dropped) */
CORE::CString
BlueprintPathOfClassPath( const CORE::CString& classPath )
{GUCEF_TRACE;

    const CORE::CString suffix = "_C";
    if ( classPath.Length() > suffix.Length() && classPath.EndsWith( suffix ) )
        return classPath.SubstrFromRange( 0, classPath.Length() - suffix.Length() );
    return classPath;
}

/*-------------------------------------------------------------------------*/

void
SetString( CORE::CDataNode& node, const char* name, const CORE::CString& value )
{GUCEF_TRACE;

    node.SetAttribute( CORE::CString( name ), CORE::CVariant( value ) );
}

/*-------------------------------------------------------------------------*/

void
CopyChildren( const CORE::CDataNode& from, CORE::CDataNode& to )
{GUCEF_TRACE;

    for ( CORE::CDataNode::const_iterator i = from.ConstBegin(); i != from.ConstEnd(); ++i )
        to.AddChild( **i );
}

/*-------------------------------------------------------------------------*/

/** Puts the children of 'from' into 'to'; a child that 'to' has already is replaced */
void
MergeChildren( const CORE::CDataNode& from, CORE::CDataNode& to )
{GUCEF_TRACE;

    for ( CORE::CDataNode::const_iterator i = from.ConstBegin(); i != from.ConstEnd(); ++i )
    {
        const CORE::CString& name = (*i)->GetName();
        if ( !name.IsNULLOrEmpty() )
            to.DelChild( name );
        to.AddChild( **i );
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
JoinPaths( const CORE::CString::StringVector& paths )
{GUCEF_TRACE;

    CORE::CString joined;
    for ( size_t p=0; p<paths.size(); ++p )
        joined += "|" + paths[ p ];
    return joined;
}

/*-------------------------------------------------------------------------*/

/** Takes the node out of the list of root nodes and hangs it below the parent */
void
Reparent( ASSETCONVERTER::CAssetScene& scene, UInt32 node, UInt32 newParent )
{GUCEF_TRACE;

    const Int32 oldParent = scene.m_nodes[ node ].parent;
    if ( oldParent >= 0 )
    {
        ASSETCONVERTER::CAssetNode::TUInt32Vector& siblings = scene.m_nodes[ (size_t) oldParent ].children;
        for ( size_t c=0; c<siblings.size(); ++c )
            if ( siblings[ c ] == node )
            {
                siblings.erase( siblings.begin() + c );
                break;
            }
    }
    else
    {
        for ( size_t r=0; r<scene.m_rootNodes.size(); ++r )
            if ( scene.m_rootNodes[ r ] == node )
            {
                scene.m_rootNodes.erase( scene.m_rootNodes.begin() + r );
                break;
            }
    }
    scene.m_nodes[ node ].parent = (Int32) newParent;
    scene.m_nodes[ newParent ].children.push_back( node );
}

/*-------------------------------------------------------------------------*/

/** Copies the node and everything below it under the parent; meshes, lights and skins are shared by index, LOD groups are copied with their levels on the new nodes */
UInt32
CloneSubtree( ASSETCONVERTER::CAssetScene& scene, UInt32 source, UInt32 parent, GUCEF::map< UInt32, UInt32 >& oldToNew )
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetNode original = scene.m_nodes[ source ];
    const UInt32 copy = scene.AddNode( original.name, (Int32) parent );
    ASSETCONVERTER::CAssetNode& node = scene.m_nodes[ copy ];
    node.transform = original.transform;
    node.mesh = original.mesh;
    node.skin = original.skin;
    node.lodGroup = original.lodGroup;
    node.light = original.light;
    node.particleSystem = original.particleSystem;
    node.colliders = original.colliders;
    node.prefabInstance = original.prefabInstance;
    node.extras = original.extras;
    node.morphWeights = original.morphWeights;
    oldToNew[ source ] = copy;
    for ( size_t c=0; c<original.children.size(); ++c )
        CloneSubtree( scene, original.children[ c ], copy, oldToNew );
    return copy;
}

/*-------------------------------------------------------------------------*/

void
CopySubtree( ASSETCONVERTER::CAssetScene& scene, UInt32 source, UInt32 parent )
{GUCEF_TRACE;

    GUCEF::map< UInt32, UInt32 > oldToNew;
    CloneSubtree( scene, source, parent, oldToNew );
    for ( GUCEF::map< UInt32, UInt32 >::const_iterator n = oldToNew.begin(); n != oldToNew.end(); ++n )
    {
        const Int32 group = scene.m_nodes[ (*n).second ].lodGroup;
        if ( group < 0 )
            continue;
        ASSETCONVERTER::CAssetLodGroup copy = scene.m_lodGroups[ (size_t) group ];
        for ( size_t l=0; l<copy.m_levels.size(); ++l )
        {
            GUCEF::map< UInt32, UInt32 >::const_iterator moved = oldToNew.find( copy.m_levels[ l ].node );
            if ( moved != oldToNew.end() )
                copy.m_levels[ l ].node = (*moved).second;
        }
        scene.m_lodGroups.push_back( copy );
        scene.m_nodes[ (*n).second ].lodGroup = (Int32) scene.m_lodGroups.size() - 1;
    }
}

/*-------------------------------------------------------------------------*/

/** Puts the static meshes of the components into the scene by reading their packages; a mesh that is used again is copied from the first use */
class CSceneMeshPlacer : public CUnrealBlueprintConverter::IMeshPlacer
{
    public:

    CSceneMeshPlacer( const CUnrealObjectPathResolver& resolver, CIUnrealOodleProvider* provider )
        : m_resolver( resolver )
        , m_provider( provider )
        , m_meshes()
        , m_built()
    {GUCEF_TRACE;

    }

    virtual ~CSceneMeshPlacer()
    {GUCEF_TRACE;

        for ( TMeshMap::iterator m = m_meshes.begin(); m != m_meshes.end(); ++m )
            delete (*m).second;
    }

    virtual bool PlaceStaticMesh( const CORE::CString& meshObjectPath                       ,
                                  const CORE::CString::StringVector& overrideMaterialPaths  ,
                                  UInt32 parentNode                                         ,
                                  ASSETCONVERTER::CAssetScene& scene                        ,
                                  ASSETCONVERTER::CConversionReport& report                 )
    {GUCEF_TRACE;

        const CORE::CString key = meshObjectPath + JoinPaths( overrideMaterialPaths );
        TBuiltMap::const_iterator built = m_built.find( key );
        if ( built != m_built.end() )
        {
            CopySubtree( scene, (*built).second, parentNode );
            return true;
        }

        SMeshEntry* entry = Load( meshObjectPath, scene, report );
        if ( GUCEF_NULL == entry )
            return false;

        GUCEF::vector< Int32 > slotMaterials;
        CUnrealMaterialImporter::AddMaterialsOfSlots( *entry->package, entry->mesh.materialSlots, m_resolver, scene, report, slotMaterials );
        for ( size_t s=0; s<overrideMaterialPaths.size() && s<slotMaterials.size(); ++s )
            if ( !overrideMaterialPaths[ s ].IsNULLOrEmpty() )
            {
                const CORE::CString& slotName = entry->mesh.materialSlots[ s ].slotName;
                slotMaterials[ s ] = CUnrealMaterialImporter::AddMaterialOfPath( overrideMaterialPaths[ s ], slotName.IsNULLOrEmpty() ? "slot" + CORE::UInt64ToString( s ) : slotName, m_resolver, scene, report );
            }
        if ( overrideMaterialPaths.size() > slotMaterials.size() )
            report.AddWarning( SourceName, entry->mesh.name, "The component overrides " + CORE::UInt64ToString( overrideMaterialPaths.size() ) + " materials but the mesh has " + CORE::UInt64ToString( slotMaterials.size() ) + " slots: the extra overrides are left out" );

        UInt32 meshRoot = 0;
        if ( !CUnrealStaticMeshConverter::AddToScene( entry->mesh, slotMaterials, scene, report, meshRoot ) )
            return false;
        CUnrealCollisionConverter::AddStaticMeshColliders( *entry->package, entry->exportIndex, meshRoot, m_resolver, scene, report );
        Reparent( scene, meshRoot, parentNode );
        m_built[ key ] = meshRoot;
        return true;
    }

    private:

    struct SMeshEntry
    {
        CUnrealPackage* package;
        UInt32 exportIndex;
        CUnrealStaticMesh mesh;

        SMeshEntry( void ) : package( GUCEF_NULL ), exportIndex( 0 ), mesh() {}
        ~SMeshEntry() { delete package; }
    };

    typedef GUCEF::map< CORE::CString, SMeshEntry* > TMeshMap;
    typedef GUCEF::map< CORE::CString, UInt32 > TBuiltMap;

    CSceneMeshPlacer( const CSceneMeshPlacer& src );            /**< not implemented */
    CSceneMeshPlacer& operator=( const CSceneMeshPlacer& src ); /**< not implemented */

    /** The read mesh of the object path, NULL when it cannot be had; a failure is reported once and remembered */
    SMeshEntry* Load( const CORE::CString& meshObjectPath, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
    {GUCEF_TRACE;

        TMeshMap::const_iterator known = m_meshes.find( meshObjectPath );
        if ( known != m_meshes.end() )
            return (*known).second;
        m_meshes[ meshObjectPath ] = GUCEF_NULL;

        CORE::CString vfsPath;
        if ( !m_resolver.ResolveReference( meshObjectPath, ASSETCONVERTER::CAssetReference::KindUsesMesh, vfsPath, true ) )
        {
            report.AddWarning( SourceName, meshObjectPath, "The static mesh " + meshObjectPath + " is not in the pack: the component keeps its node without a mesh" );
            return GUCEF_NULL;
        }
        SMeshEntry* entry = new SMeshEntry();
        entry->package = new CUnrealPackage();
        if ( !entry->package->Open( vfsPath ) )
        {
            report.AddWarning( SourceName, meshObjectPath, "The package of the static mesh " + meshObjectPath + " cannot be opened: " + entry->package->GetError() );
            delete entry;
            return GUCEF_NULL;
        }
        scene.AddDependency( vfsPath );

        Int32 meshExport = entry->package->FindExport( ObjectNameOf( meshObjectPath ) );
        if ( meshExport < 0 || "StaticMesh" != entry->package->GetClassName( entry->package->GetExports()[ (size_t) meshExport ] ) )
        {
            meshExport = -1;
            for ( size_t e=0; e<entry->package->GetExports().size() && meshExport < 0; ++e )
                if ( "StaticMesh" == entry->package->GetClassName( entry->package->GetExports()[ e ] ) )
                    meshExport = (Int32) e;
        }
        if ( meshExport < 0 )
        {
            report.AddWarning( SourceName, meshObjectPath, "The package of " + meshObjectPath + " holds no StaticMesh" );
            delete entry;
            return GUCEF_NULL;
        }
        entry->exportIndex = (UInt32) meshExport;

        CUnrealStaticMeshReader reader;
        if ( !reader.Read( *entry->package, entry->exportIndex, m_provider, &report, entry->mesh ) )
        {
            if ( reader.IsProviderMissing() || reader.IsWithoutGeometry() )
                report.AddSkipped( SourceName, meshObjectPath, "Class StaticMesh: " + reader.GetError() );
            else
                report.AddError( SourceName, meshObjectPath, reader.GetError() );
            delete entry;
            return GUCEF_NULL;
        }
        for ( size_t n=0; n<reader.GetNotes().size(); ++n )
            report.AddInfo( SourceName, meshObjectPath, reader.GetNotes()[ n ] );

        m_meshes[ meshObjectPath ] = entry;
        return entry;
    }

    const CUnrealObjectPathResolver& m_resolver;
    CIUnrealOodleProvider* m_provider;
    TMeshMap m_meshes;
    TBuiltMap m_built;
};

/*-------------------------------------------------------------------------*/

/** A component of the merged tree: the component and the class of the Blueprint that defines it */
struct SMergedComponent
{
    CUnrealBlueprint::SComponent component;
    CORE::CString ownerClass;
    CORE::CString unresolvedNativeParent;       /**< the native component of the parent class that the component attaches to and that is not a node */
};

typedef GUCEF::vector< SMergedComponent > TMergedVector;

/** What the chain of Blueprints adds up to */
struct SChain
{
    TMergedVector components;
    CORE::CDataNode defaults;
    UInt32 eventGraphNodes;
    UInt32 functions;
    UInt32 macros;
    UInt32 timelines;
    UInt32 addComponentNodes;
    CORE::CString nativeParent;                 /**< the first native class above the chain, for example Character */
    CORE::CString::StringVector messages;       /**< what the merge noticed: reported as info */
    CORE::CString::StringVector problems;       /**< parents that could not be had: reported as warnings */
    GUCEF::set< CORE::CString > visited;

    SChain( void ) : components(), defaults( "defaults" ), eventGraphNodes( 0 ), functions( 0 ), macros( 0 ), timelines( 0 ), addComponentNodes( 0 ), nativeParent(), messages(), problems(), visited() {}
};

/*-------------------------------------------------------------------------*/

/** Reads the Blueprint that the parent class path names; false with a reason in 'problem' when the parent is not a Blueprint of the pack */
bool
ReadParentBlueprint( const CORE::CString& parentClassPath, const CUnrealObjectPathResolver& resolver, ASSETCONVERTER::CAssetScene& scene, CUnrealBlueprint& parent, CORE::CString& nativeName, CORE::CString& problem )
{GUCEF_TRACE;

    nativeName.Clear();
    problem.Clear();
    if ( parentClassPath.IsNULLOrEmpty() )
        return false;
    if ( parentClassPath.StartsWith( "/Script/" ) )
    {
        nativeName = LastPathElement( parentClassPath );
        return false;
    }

    const CORE::CString blueprintPath = BlueprintPathOfClassPath( parentClassPath );
    CORE::CString vfsPath;
    if ( !resolver.ResolveReference( blueprintPath, ASSETCONVERTER::CAssetReference::KindDependsOn, vfsPath, true ) )
    {
        problem = "The parent class " + parentClassPath + " is not in the pack: its components are not part of the Blueprint";
        return false;
    }
    CUnrealPackage package;
    if ( !package.Open( vfsPath ) )
    {
        problem = "The package of the parent class " + parentClassPath + " cannot be opened: " + package.GetError();
        return false;
    }
    scene.AddDependency( vfsPath );
    const CORE::CString name = ObjectNameOf( blueprintPath );
    Int32 blueprintExport = package.FindExport( name );
    if ( blueprintExport < 0 )
    {
        problem = "The package of the parent class " + parentClassPath + " holds no Blueprint of that name";
        return false;
    }
    CUnrealBlueprintReader reader;
    if ( !reader.Read( package, (UInt32) blueprintExport, parent ) )
    {
        problem = "The parent Blueprint " + parentClassPath + " cannot be read: " + reader.GetError();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The components of the Blueprint and of the chain of its parents, parent first, with the overrides applied */
void
CollectChain( const CUnrealBlueprint& blueprint, const CORE::CString& ownPath, const CUnrealObjectPathResolver& resolver, ASSETCONVERTER::CAssetScene& scene, UInt32 depth, SChain& chain )
{GUCEF_TRACE;

    chain.visited.insert( ownPath );
    TMergedVector inherited;
    CORE::CDataNode inheritedDefaults( "defaults" );

    // the parents first
    if ( !blueprint.parentClassPath.IsNULLOrEmpty() )
    {
        const CORE::CString parentPath = BlueprintPathOfClassPath( blueprint.parentClassPath );
        CUnrealBlueprint parent;
        CORE::CString nativeName;
        CORE::CString problem;
        if ( depth >= CUnrealBlueprintConverter::MaxParentDepth )
            chain.problems.push_back( "The chain of parent Blueprints is deeper than " + CORE::UInt32ToString( CUnrealBlueprintConverter::MaxParentDepth ) + " levels: " + blueprint.parentClassPath + " and its parents are not read" );
        else
        if ( chain.visited.find( parentPath ) != chain.visited.end() )
            chain.problems.push_back( "The parent class " + blueprint.parentClassPath + " is its own ancestor: it is read once" );
        else
        if ( ReadParentBlueprint( blueprint.parentClassPath, resolver, scene, parent, nativeName, problem ) )
        {
            SChain parentChain;
            parentChain.visited = chain.visited;
            CollectChain( parent, parentPath, resolver, scene, depth + 1, parentChain );
            inherited = parentChain.components;
            inheritedDefaults = parentChain.defaults;
            chain.eventGraphNodes += parentChain.eventGraphNodes;
            chain.functions += parentChain.functions;
            chain.macros += parentChain.macros;
            chain.timelines += parentChain.timelines;
            chain.addComponentNodes += parentChain.addComponentNodes;
            chain.nativeParent = parentChain.nativeParent;
            for ( size_t m=0; m<parentChain.messages.size(); ++m )
                chain.messages.push_back( parentChain.messages[ m ] );
            for ( size_t m=0; m<parentChain.problems.size(); ++m )
                chain.problems.push_back( parentChain.problems[ m ] );
            for ( GUCEF::set< CORE::CString >::const_iterator v = parentChain.visited.begin(); v != parentChain.visited.end(); ++v )
                chain.visited.insert( *v );
        }
        else
        if ( !nativeName.IsNULLOrEmpty() )
            chain.nativeParent = nativeName;
        else
        if ( !problem.IsNULLOrEmpty() )
            chain.problems.push_back( problem );
    }

    // the overrides of components of the parents
    for ( size_t o=0; o<blueprint.overrides.size(); ++o )
    {
        const CUnrealBlueprint::SComponentOverride& override = blueprint.overrides[ o ];
        bool applied = false;
        for ( size_t i=0; i<inherited.size() && !applied; ++i )
        {
            if ( inherited[ i ].component.name != override.variableName )
                continue;
            if ( !override.ownerClass.IsNULLOrEmpty() && !inherited[ i ].ownerClass.IsNULLOrEmpty() && override.ownerClass != inherited[ i ].ownerClass )
                continue;
            MergeChildren( override.properties, inherited[ i ].component.properties );
            applied = true;
        }
        if ( !applied )
            chain.messages.push_back( "The Blueprint " + blueprint.name + " overrides the component " + override.variableName + " of a parent Blueprint that is not part of the tree: the override is not applied" );
    }

    // the own components, attached to the inherited ones where they name a parent component
    chain.components = inherited;
    const size_t base = inherited.size();
    Int32 inheritedRoot = -1;
    for ( size_t i=0; i<inherited.size() && inheritedRoot < 0; ++i )
        if ( inherited[ i ].component.parentIndex < 0 )
            inheritedRoot = (Int32) i;
    for ( size_t c=0; c<blueprint.components.size(); ++c )
    {
        SMergedComponent merged;
        merged.component = blueprint.components[ c ];
        merged.ownerClass = blueprint.generatedClassName;
        if ( merged.component.parentIndex >= 0 )
            merged.component.parentIndex += (Int32) base;
        else
        {
            Int32 attachTo = -1;
            if ( !merged.component.parentNativeName.IsNULLOrEmpty() )
            {
                for ( size_t i=0; i<inherited.size() && attachTo < 0; ++i )
                    if ( inherited[ i ].component.name == merged.component.parentNativeName )
                        attachTo = (Int32) i;
                if ( attachTo < 0 )
                    merged.unresolvedNativeParent = merged.component.parentNativeName;
            }
            else
                attachTo = inheritedRoot;
            merged.component.parentIndex = attachTo;
        }
        chain.components.push_back( merged );
    }

    // the defaults and the counts of the graphs
    chain.defaults.Clear();
    CopyChildren( inheritedDefaults, chain.defaults );
    MergeChildren( blueprint.defaults, chain.defaults );
    chain.eventGraphNodes += blueprint.eventGraphNodes;
    chain.functions += blueprint.functions;
    chain.macros += blueprint.macros;
    chain.timelines += blueprint.timelines;
    chain.addComponentNodes += blueprint.addComponentNodes;
}

/*-------------------------------------------------------------------------*/

Float64
SrgbToLinear( Float64 c )
{GUCEF_TRACE;

    return c <= 0.04045 ? c / 12.92 : pow( ( c + 0.055 ) / 1.055, 2.4 );
}

/*-------------------------------------------------------------------------*/

/** The colour of a black body of the temperature in linear sRGB, as FLinearColor::MakeFromColorTemperature */
void
TemperatureColour( Float64 kelvin, Float64 out[ 3 ] )
{GUCEF_TRACE;

    const Float64 t = kelvin < 1000.0 ? 1000.0 : ( kelvin > 15000.0 ? 15000.0 : kelvin );
    const Float64 t2 = t * t;
    const Float64 u = ( 0.860117757 + 1.54118254e-4 * t + 1.28641212e-7 * t2 ) / ( 1.0 + 8.42420235e-4 * t + 7.08145163e-7 * t2 );
    const Float64 v = ( 0.317398726 + 4.22806245e-5 * t + 4.20481691e-8 * t2 ) / ( 1.0 - 2.89741816e-5 * t + 1.61456053e-7 * t2 );
    const Float64 x = 3.0 * u / ( 2.0 * u - 8.0 * v + 4.0 );
    const Float64 y = 2.0 * v / ( 2.0 * u - 8.0 * v + 4.0 );
    const Float64 z = 1.0 - x - y;
    const Float64 bigX = x / y;
    const Float64 bigZ = z / y;
    out[ 0 ] = 3.2404542 * bigX - 1.5371385 - 0.4985314 * bigZ;
    out[ 1 ] = -0.9692660 * bigX + 1.8760108 + 0.0415560 * bigZ;
    out[ 2 ] = 0.0556434 * bigX - 0.2040259 + 1.0572252 * bigZ;
}

/*-------------------------------------------------------------------------*/

/** The intensity of a point or spot light in candela from its units as the engine converts them; 'approximated' is set for units that are estimates */
Float64
ToCandela( Float64 intensity, const CORE::CString& units, bool isSpot, Float64 innerDegrees, Float64 outerDegrees, bool& approximated )
{GUCEF_TRACE;

    const Float64 pi = 3.14159265358979323846;
    if ( units.HasSubstr( "Candelas" ) >= 0 )
        return intensity;
    if ( units.HasSubstr( "Lumens" ) >= 0 )
    {
        if ( !isSpot )
            return intensity / ( 4.0 * pi );
        const Float64 inner = innerDegrees * pi / 180.0;
        Float64 outer = outerDegrees * pi / 180.0;
        if ( outer < inner + 0.001 )
            outer = inner + 0.001;
        const Float64 limit = 89.0 * pi / 180.0;
        if ( outer > limit )
            outer = limit;
        return intensity / ( 2.0 * pi * ( 1.0 - cos( outer ) ) );
    }
    if ( units.HasSubstr( "EV" ) >= 0 )
    {
        approximated = true;
        return pow( 2.0, intensity - 3.0 );
    }
    return intensity / 625.0;           // unitless: 625 units are one candela
}

/*-------------------------------------------------------------------------*/

/** Adds the light of a light component to the scene; returns whether a light was added */
bool
AddLight( const CUnrealObjectProperties& props, const CORE::CString& className, const CORE::CString& name, UInt32 node, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    if ( props.Has( "bAffectsWorld" ) && !props.GetBool( "bAffectsWorld", true ) )
    {
        report.AddInfo( SourceName, name, "The light component does not affect the world: it is left out" );
        return false;
    }

    ASSETCONVERTER::CAssetLight light;
    light.name = name;
    const bool directional = "DirectionalLightComponent" == className;
    const bool spot = "SpotLightComponent" == className;
    light.type = directional ? ASSETCONVERTER::LIGHTTYPE_DIRECTIONAL : ( spot ? ASSETCONVERTER::LIGHTTYPE_SPOT : ASSETCONVERTER::LIGHTTYPE_POINT );

    bool approximated = false;
    const Float64 innerDegrees = props.GetDouble( "InnerConeAngle", 0.0 );
    const Float64 outerDegrees = props.GetDouble( "OuterConeAngle", 44.0 );
    if ( directional )
        light.intensity = (Float32) props.GetDouble( "Intensity", 10.0 );
    else
        light.intensity = (Float32) ToCandela( props.GetDouble( "Intensity", 5000.0 ), props.GetString( "IntensityUnits" ), spot, innerDegrees, outerDegrees, approximated );

    Float64 colour[ 3 ] = { 1.0, 1.0, 1.0 };
    if ( props.Has( "LightColor" ) )
    {
        colour[ 0 ] = SrgbToLinear( props.GetComponent( "LightColor", "r", 255.0 ) / 255.0 );
        colour[ 1 ] = SrgbToLinear( props.GetComponent( "LightColor", "g", 255.0 ) / 255.0 );
        colour[ 2 ] = SrgbToLinear( props.GetComponent( "LightColor", "b", 255.0 ) / 255.0 );
    }
    if ( props.GetBool( "bUseTemperature", false ) )
    {
        Float64 temperature[ 3 ];
        TemperatureColour( props.GetDouble( "Temperature", 6500.0 ), temperature );
        for ( UInt32 c=0; c<3; ++c )
            colour[ c ] *= temperature[ c ] < 0.0 ? 0.0 : temperature[ c ];
        approximated = true;
    }
    for ( UInt32 c=0; c<3; ++c )
        light.colour[ c ] = (Float32) colour[ c ];

    light.range = directional ? 0.0f : (Float32) props.GetDouble( "AttenuationRadius", 1000.0 );
    const Float64 degreesToRadians = 3.14159265358979323846 / 180.0;
    light.outerConeAngle = (Float32) ( outerDegrees * degreesToRadians );
    light.innerConeAngle = (Float32) ( innerDegrees * degreesToRadians );
    scene.m_lights.push_back( light );
    const Int32 lightIndex = (Int32) scene.m_lights.size() - 1;

    if ( directional || spot )
    {
        // the light of the engine shines along +X of the component, the one of the intermediate along the forward axis of the scene
        // (-Y): a quarter turn about Z maps -Y onto +X
        const UInt32 lightNode = scene.AddNode( name + ".light", (Int32) node );
        const Float64 half = 0.70710678118654752440;
        const Float64 identityTranslation[ 3 ] = { 0.0, 0.0, 0.0 };
        const Float64 identityScale[ 3 ] = { 1.0, 1.0, 1.0 };
        const Float64 quarterTurn[ 4 ] = { 0.0, 0.0, half, half };
        CUnrealTransformMath::SetNodeTransform( scene.m_nodes[ lightNode ], identityTranslation, quarterTurn, identityScale );
        scene.m_nodes[ lightNode ].light = lightIndex;
    }
    else
        scene.m_nodes[ node ].light = lightIndex;

    if ( approximated )
        report.AddApproximation( SourceName, name, "the colour of the temperature or the units of the light intensity are estimates of what the engine computes" );
    if ( props.Has( "IESTexture" ) || props.Has( "LightFunctionMaterial" ) || props.GetDouble( "SourceRadius", 0.0 ) > 0.0 || props.GetDouble( "SourceLength", 0.0 ) > 0.0 )
        report.AddApproximation( SourceName, name, "the IES profile, light function, source radius and source length of the light are not carried" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
StartsEnd( const CORE::CString& text, const char* suffix )
{GUCEF_TRACE;

    const CORE::CString tail( suffix );
    return text.Length() >= tail.Length() && text.EndsWith( tail );
}

/*-------------------------------------------------------------------------*/

/** Adds the collider of a box, sphere or capsule component to the node; false for another class or a component without collision */
bool
AddShapeCollider( const CUnrealObjectProperties& props, const CORE::CString& className, const CORE::CString& name, UInt32 node, ASSETCONVERTER::CAssetScene& scene )
{GUCEF_TRACE;

    const CORE::CString enabled = props.GetString( "BodyInstance/CollisionEnabled" );
    const CORE::CString profile = props.GetString( "BodyInstance/CollisionProfileName" );
    if ( enabled.HasSubstr( "NoCollision" ) >= 0 || profile.Equals( "NoCollision", false ) )
        return false;

    ASSETCONVERTER::CAssetCollider collider;
    collider.name = name;
    collider.trigger = enabled.HasSubstr( "QueryOnly" ) >= 0 || profile.HasSubstr( "Overlap" ) >= 0 || profile.Equals( "Trigger", false );
    if ( "BoxComponent" == className )
    {
        collider.shape = ASSETCONVERTER::COLLIDERSHAPE_BOX;
        const Float64 defaults[ 3 ] = { 32.0, 32.0, 32.0 };
        Float64 extent[ 3 ];
        CUnrealTransformMath::ReadVector( props, "BoxExtent", extent, defaults );
        for ( UInt32 a=0; a<3; ++a )
            collider.halfExtents[ a ] = (Float32) extent[ a ];
    }
    else
    if ( "SphereComponent" == className )
    {
        collider.shape = ASSETCONVERTER::COLLIDERSHAPE_SPHERE;
        collider.radius = (Float32) props.GetDouble( "SphereRadius", 32.0 );
    }
    else
    if ( "CapsuleComponent" == className )
    {
        // the capsule of the engine runs along Z, the one of the intermediate along its local Y; the half height of the engine includes the caps
        collider.shape = ASSETCONVERTER::COLLIDERSHAPE_CAPSULE;
        collider.radius = (Float32) props.GetDouble( "CapsuleRadius", 34.0 );
        collider.height = (Float32) ( 2.0 * props.GetDouble( "CapsuleHalfHeight", 88.0 ) );
        collider.transform.rotation.x = 0.70710678f;
        collider.transform.rotation.y = 0.0f;
        collider.transform.rotation.z = 0.0f;
        collider.transform.rotation.w = 0.70710678f;
    }
    else
        return false;
    scene.m_nodes[ node ].colliders.push_back( collider );
    return true;
}

/*-------------------------------------------------------------------------*/

/** The object paths of the OverrideMaterials of a component by slot; empty entries for a slot that keeps its material */
CORE::CString::StringVector
OverrideMaterialsOf( const CUnrealObjectProperties& props )
{GUCEF_TRACE;

    CORE::CString::StringVector paths;
    const UInt32 count = props.GetCount( "OverrideMaterials" );
    bool any = false;
    for ( UInt32 i=0; i<count; ++i )
    {
        paths.push_back( props.GetString( "OverrideMaterials/" + CORE::UInt32ToString( i ) ) );
        any = any || !paths.back().IsNULLOrEmpty();
    }
    if ( !any )
        paths.clear();
    return paths;
}

/*-------------------------------------------------------------------------*/

/** Rotates a vector by a unit quaternion (x, y, z, w) */
static void
RotateVectorByQuat( const Float64 q[ 4 ], const Float64 v[ 3 ], Float64 out[ 3 ] )
{GUCEF_TRACE;

    const Float64 tx = 2.0 * ( q[ 1 ] * v[ 2 ] - q[ 2 ] * v[ 1 ] );
    const Float64 ty = 2.0 * ( q[ 2 ] * v[ 0 ] - q[ 0 ] * v[ 2 ] );
    const Float64 tz = 2.0 * ( q[ 0 ] * v[ 1 ] - q[ 1 ] * v[ 0 ] );
    out[ 0 ] = v[ 0 ] + q[ 3 ] * tx + ( q[ 1 ] * tz - q[ 2 ] * ty );
    out[ 1 ] = v[ 1 ] + q[ 3 ] * ty + ( q[ 2 ] * tx - q[ 0 ] * tz );
    out[ 2 ] = v[ 2 ] + q[ 3 ] * tz + ( q[ 0 ] * ty - q[ 1 ] * tx );
}

/*-------------------------------------------------------------------------*/

bool
IsStaticMeshComponent( const CORE::CString& className )
{GUCEF_TRACE;

    return "StaticMeshComponent" == className || StartsEnd( className, "InstancedStaticMeshComponent" ) || StartsEnd( className, "StaticMeshComponent" );
}

/*-------------------------------------------------------------------------*/

bool
IsLightComponent( const CORE::CString& className )
{GUCEF_TRACE;

    return "PointLightComponent" == className || "SpotLightComponent" == className || "DirectionalLightComponent" == className;
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------*/

bool
CUnrealBlueprintConverter::AddToScene( const CUnrealBlueprint& blueprint, const CUnrealObjectPathResolver& resolver, CIUnrealOodleProvider* provider, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, UInt32& rootNode )
{GUCEF_TRACE;

    CSceneMeshPlacer placer( resolver, provider );
    return AddToScene( blueprint, resolver, placer, scene, report, rootNode );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealBlueprintConverter::AddToScene( const CUnrealBlueprint& blueprint, const CUnrealObjectPathResolver& resolver, IMeshPlacer& meshPlacer, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, UInt32& rootNode )
{GUCEF_TRACE;

    if ( CUnrealBlueprint::KIND_BLUEPRINT != blueprint.kind )
    {
        report.AddSkipped( SourceName, blueprint.name, "Class Blueprint: only Blueprints of actors are converted, this kind holds logic or user interface" );
        return false;
    }

    scene.m_coordinateSystem = CUnrealStaticMeshConverter::GetCoordinateSystem();

    SChain chain;
    CollectChain( blueprint, blueprint.name, resolver, scene, 0, chain );
    for ( size_t m=0; m<chain.messages.size(); ++m )
        report.AddInfo( SourceName, blueprint.name, chain.messages[ m ] );
    for ( size_t m=0; m<chain.problems.size(); ++m )
        report.AddWarning( SourceName, blueprint.name, chain.problems[ m ] );
    if ( !chain.nativeParent.IsNULLOrEmpty() && "Actor" != chain.nativeParent )
        report.AddSkipped( SourceName, blueprint.name, "The inherited native components of the parent class " + chain.nativeParent + " are not part of the package: its sub objects of the class default object are kept in the defaults" );

    const UInt32 root = scene.AddNode( blueprint.name );
    rootNode = root;
    SetString( scene.m_nodes[ root ].extras, "unrealClass", blueprint.generatedClassName );
    SetString( scene.m_nodes[ root ].extras, "parentClass", blueprint.parentClassPath );

    ASSETCONVERTER::CAssetPrefab prefab;
    prefab.name = blueprint.name;
    prefab.rootNode = root;

    GUCEF::vector< UInt32 > nodes( chain.components.size(), 0 );
    GUCEF::map< CORE::CString, UInt32 > otherClasses;
    UInt32 lights = 0;
    UInt32 colliders = 0;
    UInt32 meshes = 0;
    UInt32 instancedComponents = 0;
    UInt32 socketAttachments = 0;

    for ( size_t c=0; c<chain.components.size(); ++c )
    {
        const SMergedComponent& merged = chain.components[ c ];
        const CUnrealBlueprint::SComponent& component = merged.component;
        const CUnrealObjectProperties props( component.properties );

        const Int32 parentIndex = component.parentIndex;
        const UInt32 parentNode = parentIndex >= 0 && (size_t) parentIndex < c ? nodes[ (size_t) parentIndex ] : root;
        const UInt32 node = scene.AddNode( component.name, (Int32) parentNode );
        nodes[ c ] = node;

        // the transform relative to the parent component
        const Float64 zero[ 3 ] = { 0.0, 0.0, 0.0 };
        const Float64 one[ 3 ] = { 1.0, 1.0, 1.0 };
        Float64 translation[ 3 ];
        Float64 scale[ 3 ];
        Float64 rotation[ 4 ];
        CUnrealTransformMath::ReadVector( props, "RelativeLocation", translation, zero );
        CUnrealTransformMath::ReadVector( props, "RelativeScale3D", scale, one );
        CUnrealTransformMath::ReadRotatorAsQuat( props, "RelativeRotation", rotation );
        // an attachment to a socket of the mesh of the parent component: the node is placed at the socket
        bool socketPlaced = false;
        if ( !component.attachSocket.IsNULLOrEmpty() && parentIndex >= 0 && (size_t) parentIndex < c )
        {
            // the sockets that the placement of the mesh put on the scene, else those the static mesh of the parent holds
            ASSETCONVERTER::CAssetSocket socket;
            const ASSETCONVERTER::CAssetSocket* inScene = CUnrealSocketReader::FindSceneSocket( scene, parentNode, component.attachSocket );
            if ( GUCEF_NULL != inScene )
            {
                socket = *inScene;
                socketPlaced = true;
            }
            else
            {
                const CUnrealObjectProperties parentProps( chain.components[ (size_t) parentIndex ].component.properties );
                const CORE::CString parentMesh = IsStaticMeshComponent( chain.components[ (size_t) parentIndex ].component.className ) ? parentProps.GetString( "StaticMesh" ) : CORE::CString::Empty;
                ASSETCONVERTER::CAssetSocket::TSocketVector sockets;
                if ( !parentMesh.IsNULLOrEmpty() && "None" != parentMesh && CUnrealSocketReader::ReadStaticMeshSockets( resolver, parentMesh, sockets ) )
                    for ( size_t s=0; s<sockets.size() && !socketPlaced; ++s )
                        if ( sockets[ s ].name == component.attachSocket )
                        {
                            socket = sockets[ s ];
                            socketPlaced = true;
                        }
            }
            if ( socketPlaced )
            {
                Float64 socketTranslation[ 3 ], socketScale[ 3 ], socketRotation[ 4 ];
                for ( UInt32 a=0; a<3; ++a )
                {
                    socketTranslation[ a ] = socket.translation[ a ];
                    socketScale[ a ] = socket.scale[ a ];
                }
                for ( UInt32 a=0; a<4; ++a )
                    socketRotation[ a ] = socket.rotation[ a ];
                // the transform of the component is relative to the socket: socket * relative
                const Float64 scaled[ 3 ] = { socketScale[ 0 ] * translation[ 0 ], socketScale[ 1 ] * translation[ 1 ], socketScale[ 2 ] * translation[ 2 ] };
                Float64 rotated[ 3 ];
                RotateVectorByQuat( socketRotation, scaled, rotated );
                Float64 placedRotation[ 4 ];
                CUnrealTransformMath::QuatMultiply( socketRotation, rotation, placedRotation );
                for ( UInt32 a=0; a<3; ++a )
                {
                    translation[ a ] = socketTranslation[ a ] + rotated[ a ];
                    scale[ a ] *= socketScale[ a ];
                }
                for ( UInt32 a=0; a<4; ++a )
                    rotation[ a ] = placedRotation[ a ];
                ++socketAttachments;
            }
        }
        CUnrealTransformMath::SetNodeTransform( scene.m_nodes[ node ], translation, rotation, scale );

        CORE::CDataNode& extras = scene.m_nodes[ node ].extras;
        SetString( extras, "unrealClass", component.className );
        if ( !component.attachSocket.IsNULLOrEmpty() )
            SetString( extras, "attachSocket", component.attachSocket );
        if ( !merged.unresolvedNativeParent.IsNULLOrEmpty() )
        {
            SetString( extras, "attachedToNativeComponent", merged.unresolvedNativeParent );
            report.AddInfo( SourceName, blueprint.name, "The component " + component.name + " attaches to the native component " + merged.unresolvedNativeParent + " of the parent class, which the package does not hold: it hangs below the root" );
        }
        if ( props.Has( "bVisible" ) && !props.GetBool( "bVisible", true ) )
            extras.SetAttribute( "visible", false );
        if ( props.GetBool( "bHiddenInGame", false ) )
            extras.SetAttribute( "hiddenInGame", true );

        const CORE::CString& className = component.className;
        if ( IsStaticMeshComponent( className ) )
        {
            const CORE::CString meshPath = props.GetString( "StaticMesh" );
            const bool instanced = StartsEnd( className, "InstancedStaticMeshComponent" );
            if ( instanced && meshPlacer.PlaceInstancedStaticMesh( component.name, "None" == meshPath ? CORE::CString::Empty : meshPath, OverrideMaterialsOf( props ), node, scene, report ) )
            {
                extras.SetAttribute( "instanced", true );
                ++instancedComponents;
            }
            else
            {
                if ( meshPath.IsNULLOrEmpty() )
                    report.AddInfo( SourceName, component.name, "The static mesh component names no mesh" );
                else
                if ( meshPlacer.PlaceStaticMesh( meshPath, OverrideMaterialsOf( props ), node, scene, report ) )
                    ++meshes;
                if ( instanced )
                {
                    // the placer adds nodes to the scene: the reference to the extras of the node is taken again
                    scene.m_nodes[ node ].extras.SetAttribute( "instanced", true );
                    const UInt32 instances = props.GetCount( "PerInstanceSMData" );
                    report.AddApproximation( SourceName, component.name, "an instanced static mesh component draws its mesh once at the component node: " + ( instances > 0 ? CORE::UInt32ToString( instances ) + " instances are" : CORE::CString( "its instances are" ) ) + " not carried" );
                }
            }
        }
        else
        if ( IsLightComponent( className ) )
        {
            if ( AddLight( props, className, component.name, node, scene, report ) )
                ++lights;
        }
        else
        if ( "BoxComponent" == className || "SphereComponent" == className || "CapsuleComponent" == className )
        {
            if ( AddShapeCollider( props, className, component.name, node, scene ) )
                ++colliders;
        }
        else
        if ( "ChildActorComponent" == className )
        {
            const CORE::CString classPath = props.GetString( "ChildActorClass" );
            if ( classPath.IsNULLOrEmpty() )
                report.AddInfo( SourceName, component.name, "The child actor component names no class" );
            else
            {
                const CORE::CString childPath = BlueprintPathOfClassPath( classPath );
                CORE::CString vfsPath;
                if ( !resolver.ResolveReference( childPath, ASSETCONVERTER::CAssetReference::KindDependsOn, vfsPath, true ) )
                    report.AddInfo( SourceName, component.name, "The child actor class " + classPath + " is not in the pack: the instance names it without a converted prefab" );
                scene.m_nodes[ node ].prefabInstance = childPath;
                ASSETCONVERTER::CAssetPrefabInstance instance;
                instance.node = node;
                instance.sourcePrefab = childPath;
                prefab.instances.push_back( instance );
            }
        }
        else
        if ( "SplineMeshComponent" == className && !props.GetString( "StaticMesh" ).IsNULLOrEmpty() && "None" != props.GetString( "StaticMesh" ) &&
             meshPlacer.PlaceSplineMesh( props.GetString( "StaticMesh" ), component.properties, OverrideMaterialsOf( props ), node, scene, report ) )
        {
            // the mesh is baked along the spline of the component; the placer added nodes to the scene, the reference to the extras of the node is taken again
            CORE::CDataNode& splineExtras = scene.m_nodes[ node ].extras;
            splineExtras.SetAttribute( "splineMesh", true );
            SetString( splineExtras, "staticMesh", props.GetString( "StaticMesh" ) );
            ++meshes;
        }
        else
        if ( "SceneComponent" != className )
        {
            // another component: its class and properties are kept with the node
            const bool camera = "CameraComponent" == className || "CineCameraComponent" == className;
            CORE::CDataNode* held = extras.FindOrAddChild( camera ? "camera" : "component" );
            SetString( *held, "className", className );
            CORE::CDataNode* heldProperties = held->FindOrAddChild( "properties" );
            CopyChildren( component.properties, *heldProperties );
            if ( !camera )
                ++otherClasses[ className ];
            if ( "SplineMeshComponent" == className )
                report.AddApproximation( SourceName, component.name, "a spline mesh component is not deformed along its spline: it is kept in the extras of the node" );
        }

        meshPlacer.ComponentConverted( component.name, className, merged.ownerClass, (UInt32) c, parentIndex >= 0 && (size_t) parentIndex < c ? parentIndex : -1, component.templateExport, component.properties, node );
    }

    // what the components that only live in the extras are
    if ( !otherClasses.empty() )
    {
        CORE::CString text;
        for ( GUCEF::map< CORE::CString, UInt32 >::const_iterator o = otherClasses.begin(); o != otherClasses.end(); ++o )
            text += ( text.IsNULLOrEmpty() ? "" : ", " ) + CORE::UInt32ToString( (*o).second ) + " " + (*o).first;
        report.AddInfo( SourceName, blueprint.name, "Components kept in the extras of their nodes: " + text );
    }

    // the logic of the graphs is not converted
    const UInt32 logic = chain.eventGraphNodes + chain.functions + chain.macros + chain.timelines + chain.addComponentNodes;
    if ( logic > 0 )
    {
        report.AddSkipped( SourceName, blueprint.name, "Blueprint logic is not converted: " + CORE::UInt32ToString( chain.eventGraphNodes ) + " event graph nodes, " + CORE::UInt32ToString( chain.functions ) + " functions, " +
            CORE::UInt32ToString( chain.macros ) + " macros, " + CORE::UInt32ToString( chain.timelines ) + " timelines, " + CORE::UInt32ToString( chain.addComponentNodes ) +
            " components added by the graphs (K2Node_AddComponent)" + ( 0 == blueprint.parentClassPath.Length() ? CORE::CString::Empty : " in the Blueprint and its parents" ) );
        scene.m_nodes[ root ].extras.SetAttribute( "logicNodes", logic );
    }

    // the defaults of the class default objects
    if ( chain.defaults.HasChildren() )
        CopyChildren( chain.defaults, *scene.m_nodes[ root ].extras.FindOrAddChild( "defaults" ) );

    scene.m_prefabs.push_back( prefab );
    if ( socketAttachments > 0 )
        report.AddInfo( SourceName, blueprint.name, CORE::UInt32ToString( socketAttachments ) + " components attach to a socket of the static mesh of their parent component and are placed at the socket" );
    report.AddInfo( SourceName, blueprint.name, "Blueprint with " + CORE::UInt64ToString( chain.components.size() ) + " components: " + CORE::UInt32ToString( meshes ) + " meshes, " + CORE::UInt32ToString( lights ) + " lights, " + CORE::UInt32ToString( colliders ) + " colliders" + ( instancedComponents > 0 ? ", " + CORE::UInt32ToString( instancedComponents ) + " instanced mesh components" : CORE::CString::Empty ) );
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
