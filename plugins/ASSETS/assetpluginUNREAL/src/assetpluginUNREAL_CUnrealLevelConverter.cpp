/*
 *  assetpluginUNREAL: Converts a World export into the nodes of the scene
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELCONVERTER_H
#include "assetpluginUNREAL_CUnrealLevelConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVEL_H
#include "assetpluginUNREAL_CUnrealLevel.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVEL_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVEL_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELREADER_H
#include "assetpluginUNREAL_CUnrealLevelReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSCENEASSETCACHE_H
#include "assetpluginUNREAL_CUnrealSceneAssetCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSCENEASSETCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSCENEASSETCACHE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALINSTANCEDMESHREADER_H
#include "assetpluginUNREAL_CUnrealInstancedMeshReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALINSTANCEDMESHREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALINSTANCEDMESHREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#include "assetpluginUNREAL_CUnrealTransformMath.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHCONVERTER_H
#include "assetpluginUNREAL_CUnrealStaticMeshConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESHCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLIGHTCONVERTER_H
#include "assetpluginUNREAL_CUnrealLightConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLIGHTCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLIGHTCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALENVIRONMENTCONVERTER_H
#include "assetpluginUNREAL_CUnrealEnvironmentConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALENVIRONMENTCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALENVIRONMENTCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOCKETREADER_H
#include "assetpluginUNREAL_CUnrealSocketReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOCKETREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOCKETREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALDECALCONVERTER_H
#include "assetpluginUNREAL_CUnrealDecalConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALDECALCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALDECALCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRUNTIMEVIRTUALTEXTURECONVERTER_H
#include "assetpluginUNREAL_CUnrealRuntimeVirtualTextureConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRUNTIMEVIRTUALTEXTURECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRUNTIMEVIRTUALTEXTURECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKYCONVERTER_H
#include "assetpluginUNREAL_CUnrealSkyConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKYCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKYCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDCUECONVERTER_H
#include "assetpluginUNREAL_CUnrealSoundCueConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDCUECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDCUECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPECONVERTER_H
#include "assetpluginUNREAL_CUnrealLandscapeConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEREADER_H
#include "assetpluginUNREAL_CUnrealLandscapeReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALFOLIAGECONVERTER_H
#include "assetpluginUNREAL_CUnrealFoliageConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALFOLIAGECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALFOLIAGECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#include "assetpluginUNREAL_CUnrealExportPropertyCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSPLINEMESHPARAMS_H
#include "assetpluginUNREAL_CUnrealSplineMeshParams.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSPLINEMESHPARAMS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSPLINEMESHPARAMS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODELCONVERTER_H
#include "assetpluginUNREAL_CUnrealModelConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODELCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODELCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODELREADER_H
#include "assetpluginUNREAL_CUnrealModelReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODELREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODELREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCAMERACONVERTER_H
#include "assetpluginUNREAL_CUnrealCameraConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCAMERACONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCAMERACONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELSEQUENCEBINDER_H
#include "assetpluginUNREAL_CUnrealLevelSequenceBinder.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELSEQUENCEBINDER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELSEQUENCEBINDER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELSEQUENCECONVERTER_H
#include "assetpluginUNREAL_CUnrealLevelSequenceConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELSEQUENCECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELSEQUENCECONVERTER_H ? */

#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#include "assetpluginUNREAL_CUnrealPropertyReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALARCHIVEREADER_H
#include "assetpluginUNREAL_CUnrealArchiveReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALARCHIVEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALARCHIVEREADER_H ? */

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
//      UTILITIES                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const char* const SourceName = "unreal";
static const UInt32 MaxLevelDepth = 16;

/*-------------------------------------------------------------------------*/

/** Translation, rotation (x, y, z, w) and scale of a transform */
struct STrs
{
    Float64 t[ 3 ];
    Float64 q[ 4 ];
    Float64 s[ 3 ];

    STrs( void )
    {GUCEF_TRACE;

        t[ 0 ] = t[ 1 ] = t[ 2 ] = 0.0;
        q[ 0 ] = q[ 1 ] = q[ 2 ] = 0.0;
        q[ 3 ] = 1.0;
        s[ 0 ] = s[ 1 ] = s[ 2 ] = 1.0;
    }
};

/*-------------------------------------------------------------------------*/

void
RotateVector( const Float64 q[ 4 ], const Float64 v[ 3 ], Float64 out[ 3 ] )
{GUCEF_TRACE;

    // v + w * 2 (q x v) + q x (2 (q x v))
    const Float64 tx = 2.0 * ( q[ 1 ] * v[ 2 ] - q[ 2 ] * v[ 1 ] );
    const Float64 ty = 2.0 * ( q[ 2 ] * v[ 0 ] - q[ 0 ] * v[ 2 ] );
    const Float64 tz = 2.0 * ( q[ 0 ] * v[ 1 ] - q[ 1 ] * v[ 0 ] );
    out[ 0 ] = v[ 0 ] + q[ 3 ] * tx + ( q[ 1 ] * tz - q[ 2 ] * ty );
    out[ 1 ] = v[ 1 ] + q[ 3 ] * ty + ( q[ 2 ] * tx - q[ 0 ] * tz );
    out[ 2 ] = v[ 2 ] + q[ 3 ] * tz + ( q[ 0 ] * ty - q[ 1 ] * tx );
}

/*-------------------------------------------------------------------------*/

void
Conjugate( const Float64 q[ 4 ], Float64 out[ 4 ] )
{GUCEF_TRACE;

    out[ 0 ] = -q[ 0 ];
    out[ 1 ] = -q[ 1 ];
    out[ 2 ] = -q[ 2 ];
    out[ 3 ] = q[ 3 ];
}

/*-------------------------------------------------------------------------*/

/** The world transform of a child with the local transform below a parent with the world transform */
STrs
Compose( const STrs& parent, const STrs& local )
{GUCEF_TRACE;

    STrs result;
    const Float64 scaled[ 3 ] = { parent.s[ 0 ] * local.t[ 0 ], parent.s[ 1 ] * local.t[ 1 ], parent.s[ 2 ] * local.t[ 2 ] };
    Float64 rotated[ 3 ];
    RotateVector( parent.q, scaled, rotated );
    for ( UInt32 a=0; a<3; ++a )
    {
        result.t[ a ] = parent.t[ a ] + rotated[ a ];
        result.s[ a ] = parent.s[ a ] * local.s[ a ];
    }
    CUnrealTransformMath::QuatMultiply( parent.q, local.q, result.q );
    return result;
}

/*-------------------------------------------------------------------------*/

Float64
SafeDivide( Float64 value, Float64 divisor )
{GUCEF_TRACE;

    return 0.0 == divisor ? value : value / divisor;
}

/*-------------------------------------------------------------------------*/

void
SetString( CORE::CDataNode& node, const char* name, const CORE::CString& value )
{GUCEF_TRACE;

    node.SetAttribute( CORE::CString( name ), CORE::CVariant( value ) );
}

/*-------------------------------------------------------------------------*/

/** The object name of an object path: the text behind the first dot, the whole text when there is no dot */
CORE::CString
ObjectNameOf( const CORE::CString& objectPath )
{GUCEF_TRACE;

    const Int32 dot = objectPath.HasChar( '.' );
    return dot >= 0 ? objectPath.SubstrFromRange( (UInt32) dot + 1, objectPath.Length() ) : objectPath;
}

/*-------------------------------------------------------------------------*/

bool
EndsWithText( const CORE::CString& text, const char* suffix )
{GUCEF_TRACE;

    const CORE::CString tail( suffix );
    return text.Length() >= tail.Length() && text.EndsWith( tail );
}

/*-------------------------------------------------------------------------*/

bool
IsInstancedMeshClass( const CORE::CString& className )
{GUCEF_TRACE;

    return "InstancedStaticMeshComponent" == className || "HierarchicalInstancedStaticMeshComponent" == className;
}

/*-------------------------------------------------------------------------*/

/** Whether a component of the class takes part in the hierarchy of the level: the classes that have a place in the world */
bool
IsSceneComponentClass( const CORE::CString& className, const CUnrealObjectProperties& props )
{GUCEF_TRACE;

    static const char* const parts[] =
    {
        "Mesh", "Light", "Sky", "Fog", "Atmosphere", "Cloud", "Audio", "Niagara", "ParticleSystem", "Decal", "Camera", "TextRender",
        "Box", "Sphere", "Capsule", "Billboard", "Arrow", "SceneComponent", "Spline", "ChildActor", "Brush", "Model", "Reflection", "Volume",
        "PostProcess", "Landscape", "Shape", "Collision", "Trigger", "Wind", "Vector", "Cable"
    };
    for ( UInt32 p=0; p<sizeof( parts ) / sizeof( parts[ 0 ] ); ++p )
        if ( className.HasSubstr( parts[ p ] ) >= 0 )
            return true;
    return props.Has( "RelativeLocation" ) || props.Has( "RelativeRotation" ) || props.Has( "RelativeScale3D" ) || props.Has( "AttachParent" );
}

/*-------------------------------------------------------------------------*/

/** The object paths of the OverrideMaterials of a component by slot; empty entries for a slot that keeps its material, an empty list when none is set */
CORE::CString::StringVector
OverrideMaterialsOf( const CUnrealObjectProperties& props )
{GUCEF_TRACE;

    CORE::CString::StringVector paths;
    const UInt32 count = props.GetCount( "OverrideMaterials" );
    bool any = false;
    for ( UInt32 i=0; i<count; ++i )
    {
        CORE::CString path = props.GetString( "OverrideMaterials/" + CORE::UInt32ToString( i ) );
        if ( "None" == path || "0" == path )
            path.Clear();
        paths.push_back( path );
        any = any || !path.IsNULLOrEmpty();
    }
    if ( !any )
        paths.clear();
    return paths;
}

/*-------------------------------------------------------------------------*/

bool
IsLightClass( const CORE::CString& className )
{GUCEF_TRACE;

    return "PointLightComponent" == className || "SpotLightComponent" == className || "RectLightComponent" == className || "DirectionalLightComponent" == className;
}

/*-------------------------------------------------------------------------*/

bool
IsEnvironmentClass( const CORE::CString& className )
{GUCEF_TRACE;

    return "SkyLightComponent" == className || "ExponentialHeightFogComponent" == className || "AtmosphericFogComponent" == className ||
           "SkySphereComponent" == className || "SkyAtmosphereComponent" == className || "VolumetricCloudComponent" == className || "PostProcessComponent" == className;
}

/*-------------------------------------------------------------------------*/

/** The reason a component kind is left out of the level */
CORE::CString
GetComponentSkipReason( const CORE::CString& className )
{GUCEF_TRACE;

    if ( "Model" == className || "ModelComponent" == className )
        return "the BSP model of the level is converted from the model of the level, not from the components of actors";
    if ( "ProceduralFoliageComponent" == className )
        return "the procedural simulation is not converted: the instances it placed are those baked into the foliage actors";
    if ( "BillboardComponent" == className || "ArrowComponent" == className || ( className.Length() > 4 && className.SubstrFromRange( 0, 4 ) == "Draw" ) )
        return "editor visualisation of the actor without a runtime counterpart";
    return "the conversion of this component kind is not implemented yet";
}

/*-------------------------------------------------------------------------*/

/** The names of the data layers of an actor, joined with a comma: the object paths of DataLayerAssets and RuntimeDataLayers, the Name of the DataLayers structs */
CORE::CString
DataLayersOf( const CUnrealObjectProperties& props )
{GUCEF_TRACE;

    CORE::CString layers;
    static const char* const arrays[] = { "DataLayerAssets", "RuntimeDataLayers", "DataLayers" };
    for ( UInt32 a=0; a<sizeof( arrays ) / sizeof( arrays[ 0 ] ); ++a )
    {
        const CORE::CString base = arrays[ a ];
        const UInt32 count = props.GetCount( base );
        for ( UInt32 i=0; i<count; ++i )
        {
            const CORE::CString element = base + "/" + CORE::UInt32ToString( i );
            CORE::CString name = props.GetString( element + "/Name" );
            if ( name.IsNULLOrEmpty() )
                name = props.GetString( element );
            if ( name.IsNULLOrEmpty() || "None" == name )
                continue;
            if ( !layers.IsNULLOrEmpty() )
                layers += ",";
            layers += name;
        }
    }
    return layers;
}

/*-------------------------------------------------------------------------*/

/** Sets the attributes x, y and z of the child 'name' of the node */
void
SetVectorChild( CORE::CDataNode& parent, const char* name, const Float64 value[ 3 ] )
{GUCEF_TRACE;

    CORE::CDataNode* child = parent.FindOrAddChild( CORE::CString( name ) );
    if ( GUCEF_NULL != child )
    {
        child->SetAttribute( CORE::CString( "x" ), CORE::CVariant( (Float32) value[ 0 ] ) );
        child->SetAttribute( CORE::CString( "y" ), CORE::CVariant( (Float32) value[ 1 ] ) );
        child->SetAttribute( CORE::CString( "z" ), CORE::CVariant( (Float32) value[ 2 ] ) );
    }
}

/*-------------------------------------------------------------------------*/

/** The reason an actor class is left out of the level, empty for a class that is converted */
CORE::CString
GetActorSkipReason( const CORE::CString& className )
{GUCEF_TRACE;

    if ( className.Length() >= 9 && className.SubstrFromRange( 0, 9 ) == "Landscape" )
        return "landscape helper actors (gizmos, mesh proxies, streaming helpers) have no counterpart in the terrain";
    if ( "Brush" == className )
        return "the builder brush of the level is an editor tool and is not drawn: the geometry of the level is its BSP model";
    return CORE::CString();
}

/*-------------------------------------------------------------------------*/

/** The text of the streaming kind of a level streaming class: LevelStreamingAlwaysLoaded gives alwaysLoaded */
CORE::CString
StreamingKindOf( const CORE::CString& className )
{GUCEF_TRACE;

    CORE::CString kind = className;
    const CORE::CString prefix = "LevelStreaming";
    if ( kind.Length() > prefix.Length() && kind.SubstrFromRange( 0, prefix.Length() ) == prefix )
        kind = kind.SubstrFromRange( prefix.Length(), kind.Length() );
    if ( kind.IsNULLOrEmpty() )
        return "persistent";
    return kind.SubstrFromRange( 0, 1 ).Lowercase() + kind.SubstrFromRange( 1, kind.Length() );
}

/*-------------------------------------------------------------------------*/

/** A world as the conversion keeps it: the package, the reader that owns the external packages and the data of the level */
struct SWorld
{
    CUnrealPackage* package;
    bool ownsPackage;
    CUnrealLevelReader* reader;
    CUnrealLevel level;
    bool reported;

    SWorld( void )
        : package( GUCEF_NULL )
        , ownsPackage( false )
        , reader( GUCEF_NULL )
        , level()
        , reported( false )
    {GUCEF_TRACE;

    }

    ~SWorld()
    {GUCEF_TRACE;

        delete reader;
        if ( ownsPackage )
            delete package;
    }

    private:
    SWorld( const SWorld& src );
    SWorld& operator=( const SWorld& src );
};

/*-------------------------------------------------------------------------*/

/** The counters of one level, for its report line */
struct SLevelCounts
{
    UInt32 actors;
    UInt32 meshComponents;
    UInt32 blueprintActors;
    UInt32 instances;
    UInt32 batches;
    UInt32 sublevels;
    UInt32 lights;
    UInt32 environment;
    UInt32 skeletalMeshes;
    UInt32 particleSystems;
    UInt32 sounds;
    UInt32 others;                              /**< decals, cameras, texts, volumes, reflection captures and level sequences */
    GUCEF::set< CORE::CString > meshes;

    SLevelCounts( void ) : actors( 0 ), meshComponents( 0 ), blueprintActors( 0 ), instances( 0 ), batches( 0 ), sublevels( 0 ), lights( 0 ), environment( 0 ), skeletalMeshes( 0 ), particleSystems( 0 ), sounds( 0 ), others( 0 ), meshes() {}
};

/*-------------------------------------------------------------------------*/

/** A LevelSequenceActor whose sequence is converted when every level is built: the binder knows all actors by then */
struct SPendingSequence
{
    UInt32 node;
    CORE::CString path;
    CORE::CDataNode properties;
    CUnrealPackage* package;
    CORE::CString actorName;

    SPendingSequence( void ) : node( 0 ), path(), properties( "properties" ), package( GUCEF_NULL ), actorName() {}
};

/*-------------------------------------------------------------------------*/

/** What one placement of a level needs while its actors are built */
struct SLevelState
{
    SWorld* world;
    Int32 levelNode;
    STrs levelWorld;
    GUCEF::vector< Int32 > componentNode;
    GUCEF::vector< STrs > componentWorld;
    GUCEF::vector< UInt8 > componentState;      /**< 0 not built, 1 in progress, 2 done */
    GUCEF::vector< Int32 > ownerOfComponent;
    GUCEF::vector< Int32 > actorNode;
    GUCEF::vector< STrs > actorWorld;
    GUCEF::vector< UInt8 > actorState;
    UInt32 depth;
    SLevelCounts counts;
    UInt32 firstVolume;                         /**< the runtime virtual texture volumes of the scene that the actors of this placement made: [ firstVolume, endVolume ) */
    UInt32 endVolume;

    SLevelState( void ) : world( GUCEF_NULL ), levelNode( -1 ), levelWorld(), componentNode(), componentWorld(), componentState(), ownerOfComponent(), actorNode(), actorWorld(), actorState(), depth( 0 ), counts(), firstVolume( 0 ), endVolume( 0 ) {}
};

/*-------------------------------------------------------------------------*/

/** The conversion of one World export with its sublevels and level instances */
class CLevelBuilder
{
    public:

    CLevelBuilder( const CUnrealObjectPathResolver& resolver, CIUnrealOodleProvider* provider, const CORE::CString& textureFolder, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
        : m_resolver( &resolver )
        , m_provider( provider )
        , m_textureFolder( textureFolder )
        , m_scene( &scene )
        , m_report( &report )
        , m_cache( resolver, provider, textureFolder, scene, report )
        , m_properties()
        , m_landscapeActors( 0 )
        , m_foliageActors( 0 )
        , m_foliageBatches( 0 )
        , m_proceduralVolumes( 0 )
        , m_proceduralComponents( 0 )
        , m_prefab( -1 )
        , m_worlds()
        , m_meshPaths()
        , m_chain()
        , m_levelName()
        , m_skippedActors()
        , m_skippedComponents()
        , m_withoutInstanceData()
        , m_withoutBlueprintInstances()
        , m_constructionScriptComponents( 0 )
        , m_addedComponents( 0 )
        , m_unresolvedMeshes()
        , m_failedWorlds()
        , m_reportedErrors()
        , m_editorOnlyActors( 0 )
        , m_absoluteTransforms( 0 )
        , m_skyMeshes( 0 )
        , m_embedMeshes( scene.m_settings.GetAttributeValueOrChildValueByName( "levelMeshes" ).AsString( "referenced" ).Equals( "embedded", false ) )
        , m_embeddedPlaced( 0 )
        , m_embeddedBatches( 0 )
        , m_notEmbedded( 0 )
        , m_socketAttachments( 0 )
        , m_unattached( 0 )
        , m_cycles( 0 )
        , m_tooDeep( 0 )
        , m_extraOverrides( 0 )
        , m_packedLevelActors( 0 )
        , m_unreadInstances( 0 )
        , m_lightCounts( "lights" )
        , m_notes()
        , m_unconvertedParticles()
        , m_unplacedSkeletal()
        , m_unconvertedSounds()
        , m_relations()
        , m_volumes()
        , m_boxedVolumes( 0 )
        , m_unboxedVolumes( 0 )
        , m_staticSockets()
        , m_socketPlaced( 0 )
        , m_socketBones( 0 )
        , m_notConverted()
        , m_skySphereSun()
        , m_skySpheres( 0 )
        , m_decals( 0 )
        , m_windSources( 0 )
        , m_windDefaulted( 0 )
        , m_splineComponents( 0 )
        , m_splineWithoutMesh( 0 )
        , m_landscapeSplineMeshes( 0 )
        , m_unresolvedSplineMeshes( 0 )
        , m_splineBodySetups( 0 )
        , m_binder()
        , m_pendingSequences()
        , m_sequences( 0 )
        , m_sequencesBound( 0 )
        , m_sequencesUnbound( 0 )
        , m_ue5( false )
        , m_ue4( 0 )
    {GUCEF_TRACE;

        m_binder.SetScene( m_scene );
    }

    ~CLevelBuilder()
    {GUCEF_TRACE;

        for ( TWorldMap::iterator w = m_worlds.begin(); w != m_worlds.end(); ++w )
            delete (*w).second;
    }

    /** Converts the World export of the package: the node of the level, -1 when the level cannot be read */
    Int32 AddTopLevel( CUnrealPackage& worldPackage, UInt32 worldExport )
    {GUCEF_TRACE;

        const CORE::CString exportName = worldExport < worldPackage.GetExports().size() ? worldPackage.GetExports()[ worldExport ].objectName : CORE::CString( "World" );
        SWorld* world = new SWorld;
        world->package = &worldPackage;
        world->ownsPackage = false;
        world->reader = new CUnrealLevelReader;
        if ( !world->reader->Read( worldPackage, worldExport, *m_resolver, world->level ) )
        {
            m_report->AddError( SourceName, exportName, "Class World: " + world->reader->GetError() );
            delete world;
            return -1;
        }
        const CORE::CString packageName = world->level.packageName.IsNULLOrEmpty() ? world->level.name : world->level.packageName;
        m_worlds[ packageName ] = world;
        m_levelName = world->level.name;
        m_ue5 = worldPackage.GetVersions().GetUe5Version() > 0;
        m_ue4 = worldPackage.GetVersions().GetUe4Version();
        ReportRead( *world );

        ASSETCONVERTER::CAssetPrefab prefab;
        prefab.name = world->level.name;
        prefab.rootNode = 0;
        m_scene->m_prefabs.push_back( prefab );
        m_prefab = (Int32) m_scene->m_prefabs.size() - 1;

        m_chain.push_back( packageName );
        const STrs identity;
        const Int32 node = AddLevel( *world, -1, identity, identity, 0, world->level.name, CORE::CString(), CORE::CString() );
        m_chain.pop_back();
        m_scene->m_prefabs[ (size_t) m_prefab ].rootNode = (UInt32) node;
        return node;
    }

    /** The items of the report that span the whole conversion */
    void Finish( void )
    {GUCEF_TRACE;

        for ( TSkipMap::const_iterator a = m_skippedActors.begin(); a != m_skippedActors.end(); ++a )
            m_report->AddSkipped( SourceName, m_levelName, "Class " + (*a).first + ": " + CORE::UInt32ToString( (*a).second.count ) + " actors not converted: " + (*a).second.reason );
        for ( TSkipMap::const_iterator c = m_skippedComponents.begin(); c != m_skippedComponents.end(); ++c )
            m_report->AddSkipped( SourceName, m_levelName, "Class " + (*c).first + ": " + CORE::UInt32ToString( (*c).second.count ) + " components not converted: " + (*c).second.reason );
        for ( TSkipMap::const_iterator i = m_withoutInstanceData.begin(); i != m_withoutInstanceData.end(); ++i )
            m_report->AddSkipped( SourceName, m_levelName, "Class " + (*i).first + ": " + CORE::UInt32ToString( (*i).second.count ) + " components not converted: " + (*i).second.reason );
        for ( TSkipMap::const_iterator b = m_withoutBlueprintInstances.begin(); b != m_withoutBlueprintInstances.end(); ++b )
            m_report->AddSkipped( SourceName, m_levelName, "Class " + (*b).first + ": " + CORE::UInt32ToString( (*b).second.count ) + " components of Blueprint actors not converted: " + (*b).second.reason );
        if ( m_constructionScriptComponents > 0 )
            m_report->AddInfo( SourceName, m_levelName, CORE::UInt32ToString( m_constructionScriptComponents ) + " components of Blueprint actors were made by their construction scripts: their saved data is converted" );
        if ( m_addedComponents > 0 )
            m_report->AddInfo( SourceName, m_levelName, CORE::UInt32ToString( m_addedComponents ) + " components were added to Blueprint actors in the level: they are converted like native components" );
        if ( m_editorOnlyActors > 0 )
            m_report->AddInfo( SourceName, m_levelName, CORE::UInt32ToString( m_editorOnlyActors ) + " editor only actors are left out" );
        if ( !m_unresolvedMeshes.empty() )
        {
            UInt32 components = 0;
            for ( GUCEF::map< CORE::CString, UInt32 >::const_iterator m = m_unresolvedMeshes.begin(); m != m_unresolvedMeshes.end(); ++m )
                components += (*m).second;
            m_report->AddWarning( SourceName, m_levelName, CORE::UInt32ToString( components ) + " static mesh components refer to " + CORE::UInt64ToString( m_unresolvedMeshes.size() ) + " meshes that are not in the pack: the nodes are kept without a mesh" );
        }
        if ( m_embedMeshes )
            m_report->AddInfo( SourceName, m_levelName, "levelMeshes embedded: " + CORE::UInt32ToString( m_embeddedPlaced ) + " static mesh components hold their mesh in the scene, " + CORE::UInt32ToString( m_embeddedBatches ) + " instance batches show an embedded mesh template" + ( m_notEmbedded > 0 ? ", " + CORE::UInt32ToString( m_notEmbedded ) + " meshes stay references (not in the pack or not convertible)" : CORE::CString::Empty ) + "; the meshes of the components of Blueprint actors stay references" );
        if ( m_skyMeshes > 0 )
            m_report->AddInfo( SourceName, m_levelName, CORE::UInt32ToString( m_skyMeshes ) + " static mesh components are sky meshes (world bounds radius above " + CORE::UInt32ToString( (UInt32) CUnrealSkyConverter::SkyMeshMinRadius ) + " cm, only unlit materials): they are marked skyMesh" );
        if ( m_absoluteTransforms > 0 )
            m_report->AddApproximation( SourceName, m_levelName, CORE::UInt32ToString( m_absoluteTransforms ) + " components use an absolute location, rotation or scale: the local transform is computed against the transform of the parent as stored, which is exact for uniform scale" );
        if ( m_socketAttachments > 0 )
            m_report->AddApproximation( SourceName, m_levelName, CORE::UInt32ToString( m_socketAttachments ) + " components attach to a socket that cannot be found on the mesh of their parent: they are attached to the node of the parent component without the offset of the socket" );
        if ( m_socketPlaced > 0 )
            m_report->AddInfo( SourceName, m_levelName, CORE::UInt32ToString( m_socketPlaced ) + " components attach to a socket and are placed at it: below the bone of a skeletal mesh, at the socket of a static mesh" );
        if ( m_socketBones > 0 )
            m_report->AddApproximation( SourceName, m_levelName, CORE::UInt32ToString( m_socketBones ) + " components attach to the socket of a skeletal mesh: they hang below the bone node at the offset of the socket, the transform of the bone in the pose is not part of the transform they are given in the level" );
        if ( m_unattached > 0 )
            m_report->AddInfo( SourceName, m_levelName, CORE::UInt32ToString( m_unattached ) + " actors attach to a component that is not converted or that attaches back to them: they hang below their level" );
        if ( m_extraOverrides > 0 )
            m_report->AddWarning( SourceName, m_levelName, CORE::UInt32ToString( m_extraOverrides ) + " components override more materials than their mesh has slots" );
        if ( m_packedLevelActors > 0 )
            m_report->AddInfo( SourceName, m_levelName, CORE::UInt32ToString( m_packedLevelActors ) + " packed level actors keep their packed instances: the world they pack is not expanded" );
        if ( m_cycles > 0 )
            m_report->AddWarning( SourceName, m_levelName, CORE::UInt32ToString( m_cycles ) + " sublevels or level instances name a world that contains them: they are not expanded" );
        if ( m_tooDeep > 0 )
            m_report->AddWarning( SourceName, m_levelName, CORE::UInt32ToString( m_tooDeep ) + " sublevels or level instances are nested deeper than " + CORE::UInt32ToString( MaxLevelDepth ) + " levels: they are not expanded" );
        for ( GUCEF::map< CORE::CString, UInt32 >::const_iterator f = m_failedWorlds.begin(); f != m_failedWorlds.end(); ++f )
            m_report->AddWarning( SourceName, m_levelName, "The world " + (*f).first + " is used " + CORE::UInt32ToString( (*f).second ) + " times and cannot be read: it is not expanded" );
        if ( m_unreadInstances > 0 )
            m_report->AddWarning( SourceName, m_levelName, CORE::UInt32ToString( m_unreadInstances ) + " instanced static mesh components hold instance data that cannot be read: they are left out" );
        CUnrealRuntimeVirtualTextureConverter::LinkTerrains( m_terrainLinks, *m_scene, *m_report );
        if ( m_landscapeActors > 0 )
            m_report->AddInfo( SourceName, m_levelName, "Class Landscape: " + CORE::UInt32ToString( m_landscapeActors ) + " landscape actors are converted by the landscape converter into terrains" );
        if ( m_foliageActors > 0 )
            m_report->AddInfo( SourceName, m_levelName, "Class InstancedFoliageActor: " + CORE::UInt32ToString( m_foliageActors ) + " foliage actors are converted by the foliage converter into " + CORE::UInt32ToString( m_foliageBatches ) + " instance batches" );
        if ( m_proceduralVolumes > 0 || m_proceduralComponents > 0 )
            m_report->AddInfo( SourceName, m_levelName, CORE::UInt32ToString( m_proceduralVolumes ) + " procedural foliage volumes and " + CORE::UInt32ToString( m_proceduralComponents ) +
                               " procedural foliage components: the instances they placed are those baked into the foliage actors, the simulation itself is not converted" );
        FinishEnvironment();
        ReportLights();
        for ( GUCEF::map< CORE::CString, UInt32 >::const_iterator n = m_notes.begin(); n != m_notes.end(); ++n )
            m_report->AddApproximation( SourceName, m_levelName, (*n).first + " (" + CORE::UInt32ToString( (*n).second ) + " times)" );
        ReportUnconverted( m_unconvertedParticles, " particle components refer to ", " particle systems that are not in the pack or cannot be converted: they are left out" );
        ReportUnconverted( m_unplacedSkeletal, " skeletal mesh components refer to ", " skeletal meshes that are not in the pack or cannot be converted: the nodes are kept without a mesh" );
        ReportUnconverted( m_unconvertedSounds, " audio components refer to ", " sounds that are not in the pack or cannot be converted: they are left out" );
        for ( GUCEF::map< CORE::CString, UInt32 >::const_iterator v = m_volumes.begin(); v != m_volumes.end(); ++v )
            m_report->AddInfo( SourceName, m_levelName, "Class " + (*v).first + ": " + CORE::UInt32ToString( (*v).second ) + " volumes are kept as nodes without data of their own" );
        if ( m_splineComponents > 0 )
            m_report->AddInfo( SourceName, m_levelName, CORE::UInt32ToString( m_splineComponents ) + " spline mesh components are placed from " + CORE::UInt32ToString( m_cache.GetSplineTemplateCount() ) +
                               " baked spline meshes of " + CORE::UInt64ToString( m_cache.GetSplineBakedVertexCount() ) + " vertices (the meshes they were made from hold " + CORE::UInt64ToString( m_cache.GetSplineSourceVertexCount() ) + ")" );
        if ( m_splineWithoutMesh > 0 )
            m_report->AddWarning( SourceName, m_levelName, CORE::UInt32ToString( m_splineWithoutMesh ) + " spline mesh components name no static mesh: the nodes are kept without a mesh" );
        if ( m_landscapeSplineMeshes > 0 )
            m_report->AddInfo( SourceName, m_levelName, CORE::UInt32ToString( m_landscapeSplineMeshes ) + " spline mesh components of landscape actors are skipped: the editor makes them from the landscape splines" );
        if ( m_splineBodySetups > 0 )
            m_report->AddSkipped( SourceName, m_levelName, "Class SplineMeshComponent: " + CORE::UInt32ToString( m_splineBodySetups ) + " components hold a collision body of their own: the collision of the mesh deformed along the spline is used instead" );
        if ( m_windSources > 0 )
            m_report->AddInfo( SourceName, m_levelName, CORE::UInt32ToString( m_windSources ) + " wind directional sources are kept as wind sources of the scene" );
        if ( m_windDefaulted > 0 )
            m_report->AddInfo( SourceName, m_levelName, CORE::UInt32ToString( m_windDefaulted ) + " wind sources do not store every value: Strength 1, Speed 1 and gusts 1 to 2 are assumed for the missing ones, a package that states a value equal to the default does not prove them" );
        if ( m_boxedVolumes > 0 )
            m_report->AddApproximation( SourceName, m_levelName, CORE::UInt32ToString( m_boxedVolumes ) + " blocking volumes are boxes of the size of their brush builder: the polygons of the brush are not read" );
        if ( m_unboxedVolumes > 0 )
            m_report->AddSkipped( SourceName, m_levelName, "Class BlockingVolume: " + CORE::UInt32ToString( m_unboxedVolumes ) + " volumes not converted: their brush builder is not a cube builder" );
    }

    private:

    /** The node of the directional light of the actor of this name or below it */
    Int32 FindLightBelow( Int32 node ) const
    {GUCEF_TRACE;

        if ( node < 0 || (size_t) node >= m_scene->m_nodes.size() )
            return -1;
        const Int32 light = m_scene->m_nodes[ (size_t) node ].light;
        if ( light >= 0 && (size_t) light < m_scene->m_lights.size() && ASSETCONVERTER::LIGHTTYPE_DIRECTIONAL == m_scene->m_lights[ (size_t) light ].type )
            return node;
        for ( size_t i=0; i<m_scene->m_nodes.size(); ++i )
            if ( m_scene->m_nodes[ i ].parent == node )
            {
                const Int32 found = FindLightBelow( (Int32) i );
                if ( found >= 0 )
                    return found;
            }
        return -1;
    }

    /**
     *  The socket a component attaches to, on the mesh of the component with the node 'targetNode': the sockets that were put on the scene
     *  with the skeletal mesh (the component then goes below the bone node of the socket), else those of the static mesh the target holds.
     *  'hangNode' becomes the node the component goes below; 'parentWorld' the world transform of the socket, the frame the local transform of
     *  the component is read against; 'socketLocal' the transform of the socket in the space of the node it hangs below.
     */
    bool AttachToSocket( const CORE::CString& socketName, Int32 targetNode, Int32& hangNode, STrs& parentWorld, STrs& socketLocal )
    {GUCEF_TRACE;

        if ( targetNode < 0 || (size_t) targetNode >= m_scene->m_nodes.size() )
            return false;
        ASSETCONVERTER::CAssetSocket socket;
        bool onBone = false;
        const ASSETCONVERTER::CAssetSocket* sceneSocket = CUnrealSocketReader::FindSceneSocket( *m_scene, (UInt32) targetNode, socketName );
        if ( GUCEF_NULL != sceneSocket )
        {
            socket = *sceneSocket;
            onBone = (Int32) socket.node != targetNode;
        }
        else
        {
            const CORE::CString meshPath = m_scene->m_nodes[ (size_t) targetNode ].extras.GetAttributeValue( "staticMesh" ).AsString();
            if ( meshPath.IsNULLOrEmpty() )
                return false;
            TSocketMap::iterator known = m_staticSockets.find( meshPath );
            if ( known == m_staticSockets.end() )
            {
                ASSETCONVERTER::CAssetSocket::TSocketVector sockets;
                CUnrealSocketReader::ReadStaticMeshSockets( *m_resolver, meshPath, sockets );
                known = m_staticSockets.insert( TSocketMap::value_type( meshPath, sockets ) ).first;
            }
            bool found = false;
            for ( size_t s=0; s<(*known).second.size() && !found; ++s )
                if ( (*known).second[ s ].name == socketName )
                {
                    socket = (*known).second[ s ];
                    found = true;
                }
            if ( !found )
                return false;
        }
        for ( UInt32 a=0; a<3; ++a )
        {
            socketLocal.t[ a ] = socket.translation[ a ];
            socketLocal.s[ a ] = socket.scale[ a ];
        }
        for ( UInt32 a=0; a<4; ++a )
            socketLocal.q[ a ] = socket.rotation[ a ];
        if ( onBone )
        {
            hangNode = (Int32) socket.node;
            ++m_socketBones;
        }
        parentWorld = Compose( parentWorld, socketLocal );
        ++m_socketPlaced;
        return true;
    }

    /** The environment items that span the level: the sun of the sky sphere, the units of the lights and what the look took */
    void FinishEnvironment( void )
    {GUCEF_TRACE;

        ASSETCONVERTER::CAssetEnvironment& env = m_scene->m_environment;
        if ( !m_skySphereSun.IsNULLOrEmpty() && env.sunNode < 0 )
        {
            // the reference is an object path: the actor is the part after the last '.'
            const CORE::CString::StringVector parts = m_skySphereSun.ParseElements( '.', false );
            const CORE::CString actorName = parts.empty() ? m_skySphereSun : parts.back();
            for ( size_t i=0; i<m_scene->m_nodes.size() && env.sunNode < 0; ++i )
                if ( actorName == m_scene->m_nodes[ i ].extras.GetAttributeValue( "unrealName" ).AsString() )
                    env.sunNode = FindLightBelow( (Int32) i );
            if ( env.sunNode < 0 )
                m_report->AddWarning( SourceName, m_levelName, "The sky sphere names the directional light " + actorName + " which is not in the level: the sun is the light with the sun flag or the brightest directional light" );
        }
        CUnrealEnvironmentConverter::Finish( *m_scene );
        if ( env.lightingUnits.IsNULLOrEmpty() && ( !m_scene->m_lights.empty() || !m_scene->m_lookVolumes.empty() || !env.IsEmpty() ) )
            env.lightingUnits = "physical";

        if ( m_decals > 0 )
            m_report->AddInfo( SourceName, m_levelName, CORE::UInt32ToString( m_decals ) + " decals are converted into projected decals" );
        if ( !m_scene->m_lookVolumes.empty() )
            m_report->AddInfo( SourceName, m_levelName, CORE::UInt64ToString( m_scene->m_lookVolumes.size() ) + " post process volumes are converted into look volumes" );
        if ( !env.look.IsEmpty() )
            m_report->AddInfo( SourceName, m_levelName, "The look of the level: exposure " + CORE::CString( ASSETCONVERTER::CAssetLookSettings::EXPOSUREMODE_FIXED == env.look.exposureMode ? "fixed" : "automatic" ) +
                               ", sky " + ( env.skyKind.IsNULLOrEmpty() ? CORE::CString( "none" ) : env.skyKind ) );
        for ( GUCEF::map< CORE::CString, UInt32 >::const_iterator n = m_notConverted.begin(); n != m_notConverted.end(); ++n )
            m_report->AddApproximation( SourceName, m_levelName, "Post process setting " + (*n).first + " is overridden and not converted (" + CORE::UInt32ToString( (*n).second ) + " times)" );
    }

    struct SSkip
    {
        UInt32 count;
        CORE::CString reason;
        SSkip( void ) : count( 0 ), reason() {}
    };

    typedef GUCEF::map< CORE::CString, SWorld* > TWorldMap;
    typedef GUCEF::map< CORE::CString, CORE::CString > TPathMap;
    typedef GUCEF::map< CORE::CString, SSkip > TSkipMap;

    /** One report item for the sum over a map of paths to counts */
    void ReportUnconverted( const GUCEF::map< CORE::CString, UInt32 >& paths, const char* middle, const char* tail )
    {GUCEF_TRACE;

        if ( paths.empty() )
            return;
        UInt32 components = 0;
        for ( GUCEF::map< CORE::CString, UInt32 >::const_iterator p = paths.begin(); p != paths.end(); ++p )
            components += (*p).second;
        m_report->AddWarning( SourceName, m_levelName, CORE::UInt32ToString( components ) + middle + CORE::UInt64ToString( paths.size() ) + tail );
    }

    /** The items for what the light converter counted */
    void ReportLights( void )
    {GUCEF_TRACE;

        static const char* const approximations[][ 2 ] =
        {
            { "IesProfile", " lights have an IES profile: the profile is kept in the extras of the light node and not applied" },
            { "LightFunction", " lights have a light function material: it is kept in the extras of the light node and not applied" },
            { "SourceLength", " lights have a source length: it is kept in the extras of the light node" },
            { "ExponentFalloff", " lights do not use the inverse squared falloff: the exponent is kept in the extras of the light node" },
            { "ApproximatedIntensity", " lights have an intensity in units that are approximated" },
            { "ApproximatedColour", " lights have a colour that is approximated" }
        };
        for ( UInt32 a=0; a<sizeof( approximations ) / sizeof( approximations[ 0 ] ); ++a )
        {
            const CORE::CDataNode* child = m_lightCounts.FindChild( CORE::CString( approximations[ a ][ 0 ] ) );
            if ( GUCEF_NULL != child )
                m_report->AddApproximation( SourceName, m_levelName, CORE::UInt32ToString( child->GetAttributeValue( "count" ).AsUInt32( 0, true ) ) + approximations[ a ][ 1 ] );
        }
        const CORE::CDataNode* unaffecting = m_lightCounts.FindChild( "NotAffectingWorld" );
        if ( GUCEF_NULL != unaffecting )
            m_report->AddInfo( SourceName, m_levelName, CORE::UInt32ToString( unaffecting->GetAttributeValue( "count" ).AsUInt32( 0, true ) ) + " lights do not affect the world: they are left out" );
    }

    void CountSkip( TSkipMap& skips, const CORE::CString& className, const CORE::CString& reason )
    {GUCEF_TRACE;

        SSkip& skip = skips[ className ];
        ++skip.count;
        if ( skip.reason.IsNULLOrEmpty() )
            skip.reason = reason;
    }

    void ReportRead( SWorld& world )
    {GUCEF_TRACE;

        const CORE::CString::StringVector& notes = world.reader->GetNotes();
        for ( size_t n=0; n<notes.size(); ++n )
            m_report->AddInfo( SourceName, world.level.name, notes[ n ] );
        for ( size_t e=0; e<world.level.externalPackages.size(); ++e )
            m_scene->AddDependency( world.level.externalPackages[ e ] );
    }

    /** The world of an object path, read once; NULL when it is not in the pack or cannot be read */
    SWorld* GetWorld( const CORE::CString& worldPath )
    {GUCEF_TRACE;

        const CORE::CString packageName = CUnrealObjectPathResolver::PackageNameOf( worldPath );
        TWorldMap::const_iterator known = m_worlds.find( packageName );
        if ( known != m_worlds.end() )
            return (*known).second;

        SWorld* world = GUCEF_NULL;
        CORE::CString vfsPath;
        if ( !m_resolver->Resolve( worldPath, vfsPath ) )
            m_scene->AddUnresolvedReference( ASSETCONVERTER::CAssetReference::KindDependsOn, worldPath );
        else
        {
            m_scene->AddReference( ASSETCONVERTER::CAssetReference::KindDependsOn, vfsPath, worldPath );
            m_scene->AddDependency( vfsPath );
            world = new SWorld;
            world->package = new CUnrealPackage;
            world->ownsPackage = true;
            world->reader = new CUnrealLevelReader;
            Int32 worldExport = -1;
            if ( world->package->Open( vfsPath ) )
            {
                const CUnrealPackage::TExportVector& exports = world->package->GetExports();
                for ( size_t e=0; e<exports.size() && worldExport < 0; ++e )
                    if ( "World" == world->package->GetClassName( exports[ e ] ) && exports[ e ].outerIndex.IsNull() )
                        worldExport = (Int32) e;
            }
            else
                m_report->AddWarning( SourceName, packageName, "The world package cannot be opened: " + world->package->GetError() );
            if ( worldExport >= 0 && world->reader->Read( *world->package, (UInt32) worldExport, *m_resolver, world->level ) )
                ReportRead( *world );
            else
            {
                if ( worldExport < 0 )
                    m_report->AddWarning( SourceName, packageName, "The package holds no World export" );
                else
                    m_report->AddWarning( SourceName, packageName, "The world cannot be read: " + world->reader->GetError() );
                delete world;
                world = GUCEF_NULL;
            }
        }
        m_worlds[ packageName ] = world;
        return world;
    }

    /** Hangs the actors of a world below a node of the scene; for a world that is placed in a level: the node */
    Int32 AddSubWorld( const CORE::CString& worldPath, Int32 parentNode, const STrs& local, const STrs& parentWorld, UInt32 depth, const CORE::CString& nodeName, const CORE::CString& streaming )
    {GUCEF_TRACE;

        if ( depth > MaxLevelDepth )
        {
            ++m_tooDeep;
            return -1;
        }
        const CORE::CString packageName = CUnrealObjectPathResolver::PackageNameOf( worldPath );
        for ( size_t c=0; c<m_chain.size(); ++c )
            if ( m_chain[ c ] == packageName )
            {
                ++m_cycles;
                return -1;
            }
        SWorld* world = GetWorld( worldPath );
        if ( GUCEF_NULL == world )
        {
            ++m_failedWorlds[ worldPath ];
            return -1;
        }
        m_chain.push_back( packageName );
        const Int32 node = AddLevel( *world, parentNode, local, parentWorld, depth, nodeName, streaming, worldPath );
        m_chain.pop_back();
        return node;
    }

    Int32 AddLevel( SWorld& world, Int32 parentNode, const STrs& local, const STrs& parentWorld, UInt32 depth, const CORE::CString& nodeName, const CORE::CString& streaming, const CORE::CString& worldPath )
    {GUCEF_TRACE;

        const CUnrealLevel& level = world.level;
        SLevelState state;
        state.world = &world;
        state.levelNode = (Int32) m_scene->AddNode( nodeName, parentNode );
        CUnrealTransformMath::SetNodeTransform( m_scene->m_nodes[ (size_t) state.levelNode ], local.t, local.q, local.s );
        state.levelWorld = Compose( parentWorld, local );
        m_binder.AddWorld( level.packageName.IsNULLOrEmpty() ? level.name : level.packageName );

        CORE::CDataNode& extras = m_scene->m_nodes[ (size_t) state.levelNode ].extras;
        SetString( extras, "unrealPath", level.packageName );
        extras.SetAttribute( "worldPartition", level.partitioned );
        extras.SetAttribute( "worldToMeters", (Float32) CUnrealObjectProperties( level.worldSettings ).GetDouble( "WorldToMeters", 100.0 ) );
        if ( !streaming.IsNULLOrEmpty() )
            SetString( extras, "streaming", streaming );
        if ( !worldPath.IsNULLOrEmpty() )
            SetString( extras, "unrealWorld", worldPath );

        // the owner of every component, the nodes that are not made yet
        state.componentNode.assign( level.components.size(), -1 );
        state.componentWorld.assign( level.components.size(), STrs() );
        state.componentState.assign( level.components.size(), 0 );
        state.ownerOfComponent.assign( level.components.size(), -1 );
        state.actorNode.assign( level.actors.size(), -1 );
        state.actorWorld.assign( level.actors.size(), STrs() );
        state.depth = depth;
        state.actorState.assign( level.actors.size(), 0 );
        for ( size_t a=0; a<level.actors.size(); ++a )
            for ( size_t c=0; c<level.actors[ a ].components.size(); ++c )
                if ( level.actors[ a ].components[ c ] < level.components.size() )
                    state.ownerOfComponent[ level.actors[ a ].components[ c ] ] = (Int32) a;

        state.firstVolume = (UInt32) m_scene->m_runtimeVirtualTextureVolumes.size();
        for ( size_t a=0; a<level.actors.size(); ++a )
            BuildActor( state, (UInt32) a );
        state.endVolume = (UInt32) m_scene->m_runtimeVirtualTextureVolumes.size();
        AddLandscapes( state );
        AddBsp( state );

        for ( size_t s=0; s<level.streamingLevels.size(); ++s )
        {
            const CUnrealLevel::SStreamingLevel& streamingLevel = level.streamingLevels[ s ];
            if ( streamingLevel.worldPath.IsNULLOrEmpty() )
                continue;
            STrs placement;
            for ( UInt32 a=0; a<3; ++a )
            {
                placement.t[ a ] = streamingLevel.translation[ a ];
                placement.s[ a ] = streamingLevel.scale[ a ];
            }
            for ( UInt32 a=0; a<4; ++a )
                placement.q[ a ] = streamingLevel.rotation[ a ];
            ++state.counts.sublevels;
            AddSubWorld( streamingLevel.worldPath, state.levelNode, placement, state.levelWorld, depth + 1, ObjectNameOf( streamingLevel.worldPath ), StreamingKindOf( streamingLevel.className ) );
        }

        if ( !world.reported )
        {
            world.reported = true;
            CORE::CString text = "Level " + level.name + ": " + CORE::UInt32ToString( state.counts.actors ) + " actors: " + CORE::UInt32ToString( state.counts.meshComponents ) + " static mesh components, " +
                                 CORE::UInt32ToString( state.counts.blueprintActors ) + " Blueprint actors; " + CORE::UInt32ToString( state.counts.instances ) + " instances in " + CORE::UInt32ToString( state.counts.batches ) +
                                 " batches; " + CORE::UInt32ToString( state.counts.sublevels ) + " sublevels/level instances; " + CORE::UInt64ToString( state.counts.meshes.size() ) + " distinct meshes referenced; " +
                                 CORE::UInt32ToString( state.counts.lights ) + " lights, " + CORE::UInt32ToString( state.counts.environment ) + " environment components, " + CORE::UInt32ToString( state.counts.skeletalMeshes ) + " skeletal meshes, " +
                                 CORE::UInt32ToString( state.counts.particleSystems ) + " particle systems, " + CORE::UInt32ToString( state.counts.sounds ) + " sound emitters, " + CORE::UInt32ToString( state.counts.others ) + " other actors and components";
            m_report->AddInfo( SourceName, level.name, text );
        }
        return state.levelNode;
    }

    /** The BSP model of the level as meshes below a node "BSP" of the level node; the polygons of the model are in the space of the level */
    void AddBsp( SLevelState& state )
    {GUCEF_TRACE;

        CUnrealPackage& package = *state.world->package;
        const CUnrealPackage::TExportVector& exports = package.GetExports();
        Int32 modelExport = -1;
        for ( size_t e=0; e<exports.size() && modelExport < 0; ++e )
            if ( "Level" == package.GetClassName( exports[ e ] ) )
                modelExport = CUnrealModelReader::FindLevelModel( package, (UInt32) e );
        if ( modelExport < 0 )
            return;
        CUnrealModelReader reader;
        CUnrealModel model;
        if ( !reader.Read( package, (UInt32) modelExport, model ) )
        {
            m_report->AddSkipped( SourceName, state.world->level.name, "Class Model: the BSP geometry of the level is not converted: " + reader.GetError() );
            return;
        }
        for ( size_t n=0; n<reader.GetNotes().size(); ++n )
            m_report->AddInfo( SourceName, state.world->level.name, reader.GetNotes()[ n ] );
        model.name = state.world->level.name;
        if ( CUnrealModelConverter::AddToScene( model, (UInt32) state.levelNode, m_cache, *m_scene, *m_report ) )
            ++state.counts.others;
    }

    /** The terrains of the level and of its external actor packages, once per placement of the level */
    void AddLandscapes( SLevelState& state )
    {GUCEF_TRACE;

        const GUCEF::vector< CUnrealPackage* >& packages = state.world->reader->GetPackages();
        GUCEF::vector< CUnrealPackage* > holders;
        for ( size_t p=0; p<packages.size(); ++p )
            if ( CUnrealLandscapeConverter::HoldsLandscapeActor( *packages[ p ] ) )
                holders.push_back( packages[ p ] );
        if ( holders.empty() )
            return;
        if ( m_textureFolder.IsNULLOrEmpty() )
        {
            m_report->AddError( SourceName, state.world->level.name, "The landscapes of the level need an intermediate folder for their height and weight files" );
            return;
        }
        CUnrealLandscapeConverter::TTerrainLinkVector links;
        CUnrealLandscapeConverter::AddToScene( holders, *m_resolver, m_provider, ASSETCONVERTER::CVfsPaths::Join( m_textureFolder, "terrain" ), state.levelNode, *m_scene, *m_report, &links );
        for ( size_t l=0; l<links.size(); ++l )
        {
            links[ l ].firstVolume = state.firstVolume;
            links[ l ].endVolume = state.endVolume;
            m_terrainLinks.push_back( links[ l ] );
        }
    }

    /** The foliage of an InstancedFoliageActor: the batches go below the node of the level; the components of the actor are not read as instanced meshes */
    void AddFoliage( SLevelState& state, const CUnrealLevel::SActor& actor )
    {GUCEF_TRACE;

        const GUCEF::vector< CUnrealPackage* >& packages = state.world->reader->GetPackages();
        if ( actor.exportIndex < 0 || actor.packageSlot < 0 || (size_t) actor.packageSlot >= packages.size() )
        {
            m_report->AddWarning( SourceName, actor.name, "The foliage actor lies in a package that is not available: its instances are left out" );
            return;
        }
        ++m_foliageActors;
        const size_t before = m_scene->m_instanceBatches.size();
        CUnrealFoliageConverter::AddFoliageActor( *packages[ (size_t) actor.packageSlot ], (UInt32) actor.exportIndex, *m_resolver, m_properties, (UInt32) state.levelNode, *m_scene, *m_report );
        for ( size_t b=before; b<m_scene->m_instanceBatches.size(); ++b )
        {
            state.counts.instances += m_scene->m_instanceBatches[ b ].GetInstanceCount();
            ++state.counts.batches;
            ++m_foliageBatches;
        }
    }

    /** The transform of a component relative to its parent; absolute parts are converted with the world transform of the parent */
    STrs ReadLocal( const CUnrealObjectProperties& props, const STrs& parentWorld )
    {GUCEF_TRACE;

        const Float64 zero[ 3 ] = { 0.0, 0.0, 0.0 };
        const Float64 one[ 3 ] = { 1.0, 1.0, 1.0 };
        STrs local;
        CUnrealTransformMath::ReadVector( props, "RelativeLocation", local.t, zero );
        CUnrealTransformMath::ReadVector( props, "RelativeScale3D", local.s, one );
        CUnrealTransformMath::ReadRotatorAsQuat( props, "RelativeRotation", local.q );

        bool absolute = false;
        Float64 inverse[ 4 ];
        Conjugate( parentWorld.q, inverse );
        if ( props.GetBool( "bAbsoluteLocation", false ) )
        {
            const Float64 offset[ 3 ] = { local.t[ 0 ] - parentWorld.t[ 0 ], local.t[ 1 ] - parentWorld.t[ 1 ], local.t[ 2 ] - parentWorld.t[ 2 ] };
            Float64 rotated[ 3 ];
            RotateVector( inverse, offset, rotated );
            for ( UInt32 a=0; a<3; ++a )
                local.t[ a ] = SafeDivide( rotated[ a ], parentWorld.s[ a ] );
            absolute = true;
        }
        if ( props.GetBool( "bAbsoluteRotation", false ) )
        {
            CUnrealTransformMath::QuatMultiply( inverse, local.q, local.q );
            absolute = true;
        }
        if ( props.GetBool( "bAbsoluteScale", false ) )
        {
            for ( UInt32 a=0; a<3; ++a )
                local.s[ a ] = SafeDivide( local.s[ a ], parentWorld.s[ a ] );
            absolute = true;
        }
        if ( absolute )
            ++m_absoluteTransforms;
        return local;
    }

    void BuildActor( SLevelState& state, UInt32 actorIndex )
    {GUCEF_TRACE;

        if ( 0 != state.actorState[ actorIndex ] )
            return;
        state.actorState[ actorIndex ] = 1;
        const CUnrealLevel& level = state.world->level;
        const CUnrealLevel::SActor& actor = level.actors[ actorIndex ];

        if ( actor.editorOnly )
        {
            ++m_editorOnlyActors;
            state.actorState[ actorIndex ] = 2;
            return;
        }
        ++state.counts.actors;
        const bool isBlueprint = !actor.classPath.IsNULLOrEmpty();
        if ( isBlueprint )
            ++state.counts.blueprintActors;
        else
        {
            if ( "InstancedFoliageActor" == actor.className )
            {
                AddFoliage( state, actor );
                state.actorState[ actorIndex ] = 2;
                return;
            }
            if ( CUnrealLandscapeReader::IsLandscapeActorClass( actor.className ) )
            {
                ++m_landscapeActors;        // converted once per level by AddLandscapes()
                state.actorState[ actorIndex ] = 2;
                return;
            }
            if ( "ProceduralFoliageVolume" == actor.className )
                ++m_proceduralVolumes;
            const CORE::CString skipReason = GetActorSkipReason( actor.className );
            if ( !skipReason.IsNULLOrEmpty() )
            {
                CountSkip( m_skippedActors, actor.className, skipReason );
                state.actorState[ actorIndex ] = 2;
                return;
            }
        }
        if ( !isBlueprint && actor.rootComponent < 0 && actor.components.empty() && "LevelSequenceActor" != actor.className )
        {
            CountSkip( m_skippedActors, actor.className, "the actor holds no scene component" );
            state.actorState[ actorIndex ] = 2;
            return;
        }

        // the parent: the level, or the component of another actor that the root component attaches to
        Int32 parentNode = state.levelNode;
        STrs parentWorld = state.levelWorld;
        const Int32 rootComponent = actor.rootComponent;
        if ( rootComponent >= 0 && (size_t) rootComponent < level.components.size() && level.components[ (size_t) rootComponent ].parent >= 0 )
        {
            const UInt32 target = (UInt32) level.components[ (size_t) rootComponent ].parent;
            const Int32 owner = state.ownerOfComponent[ target ];
            if ( owner >= 0 && (UInt32) owner != actorIndex )
                BuildActor( state, (UInt32) owner );
            if ( state.componentNode[ target ] >= 0 )
            {
                parentNode = state.componentNode[ target ];
                parentWorld = state.componentWorld[ target ];
            }
            else
                ++m_unattached;
        }

        // an attachment to a socket: the actor goes below the bone of the socket, or at the socket of a static mesh
        STrs socketLocal;
        bool socketed = false;
        if ( rootComponent >= 0 && (size_t) rootComponent < level.components.size() && !level.components[ (size_t) rootComponent ].attachSocket.IsNULLOrEmpty() &&
             parentNode != state.levelNode && level.components[ (size_t) rootComponent ].parent >= 0 )
            socketed = AttachToSocket( level.components[ (size_t) rootComponent ].attachSocket, parentNode, parentNode, parentWorld, socketLocal );

        STrs local;
        if ( rootComponent >= 0 && (size_t) rootComponent < level.components.size() )
        {
            // the saved properties of the root component on top of those of its archetypes
            const CUnrealLevel::SComponent& root = level.components[ (size_t) rootComponent ];
            CORE::CDataNode merged( "properties" );
            if ( root.archetype.HasChildren() )
                Overlay( root.archetype, root.properties, merged );
            const CUnrealObjectProperties rootProps( root.archetype.HasChildren() ? merged : root.properties );
            local = ReadLocal( rootProps, parentWorld );
        }
        STrs nodeLocal = local;
        if ( socketed )
            nodeLocal = Compose( socketLocal, local );
        const CORE::CString nodeName = actor.label.IsNULLOrEmpty() ? actor.name : actor.label;

        // a Blueprint actor is a clone of the template of its Blueprint
        const CUnrealSceneAssetCache::SBlueprintTemplate* blueprint = GUCEF_NULL;
        UInt32 node = 0;
        bool placedBlueprint = false;
        const bool skySphere = isBlueprint && CUnrealSkyConverter::IsSkySphereClassPath( actor.classPath );
        if ( isBlueprint && !skySphere )
        {
            const Int32 templateRoot = m_cache.GetBlueprintTemplate( actor.classPath );
            blueprint = m_cache.GetBlueprintInfo( actor.classPath );
            if ( templateRoot >= 0 )
                placedBlueprint = PlaceBlueprint( (UInt32) templateRoot, parentNode, node );
        }
        if ( placedBlueprint )
            m_scene->m_nodes[ node ].name = nodeName;
        else
            node = m_scene->AddNode( nodeName, parentNode );
        CUnrealTransformMath::SetNodeTransform( m_scene->m_nodes[ node ], nodeLocal.t, nodeLocal.q, nodeLocal.s );
        CORE::CDataNode& extras = m_scene->m_nodes[ node ].extras;
        SetString( extras, "unrealName", actor.name );
        if ( rootComponent >= 0 && (size_t) rootComponent < level.components.size() && !level.components[ (size_t) rootComponent ].attachSocket.IsNULLOrEmpty() )
        {
            SetString( extras, "attachSocket", level.components[ (size_t) rootComponent ].attachSocket );
            if ( !socketed )
                ++m_socketAttachments;
        }
        SetString( extras, "unrealClass", actor.className );
        // the saved properties of the actor on top of those of its archetypes
        CORE::CDataNode actorMerged( "properties" );
        if ( actor.archetype.HasChildren() )
            Overlay( actor.archetype, actor.properties, actorMerged );
        const CUnrealObjectProperties actorProps( actor.archetype.HasChildren() ? actorMerged : actor.properties );
        if ( actorProps.GetBool( "bHidden", false ) )
            extras.SetAttribute( "hidden", true );
        const CORE::CString dataLayers = DataLayersOf( actorProps );
        if ( !dataLayers.IsNULLOrEmpty() )
            SetString( extras, "dataLayers", dataLayers );
        state.actorNode[ actorIndex ] = (Int32) node;
        state.actorWorld[ actorIndex ] = Compose( parentWorld, local );
        m_binder.AddActor( level.packageName.IsNULLOrEmpty() ? level.name : level.packageName, actor.name, node );

        if ( skySphere )
        {
            SetString( extras, "blueprint", actor.classPath );
            ++state.counts.environment;
            ++m_skySpheres;
            CORE::CString note;
            CUnrealEnvironmentConverter::AddSkySphere( actorProps, *m_scene, m_skySphereSun, note );
            if ( !note.IsNULLOrEmpty() )
                ++m_notes[ "BP_Sky_Sphere: " + note ];
            state.actorState[ actorIndex ] = 2;
            return;
        }

        if ( isBlueprint )
        {
            if ( placedBlueprint )
            {
                SetString( extras, "blueprint", blueprint->assetPath );
                BuildBlueprintActor( state, actorIndex, *blueprint, node );
            }
            else
                CountSkip( m_skippedActors, actor.className, GUCEF_NULL != blueprint ? "the Blueprint is not converted: " + blueprint->problem : CORE::CString( "the Blueprint is not converted" ) );
            state.actorState[ actorIndex ] = 2;
            return;
        }

        for ( size_t c=0; c<actor.components.size(); ++c )
            if ( actor.components[ c ] < level.components.size() )
                BuildComponent( state, actorIndex, actor.components[ c ] );

        if ( "LevelSequenceActor" == actor.className )
            AddLevelSequence( state, actorIndex, actorProps, node );
        else
        if ( "PostProcessVolume" == actor.className )
        {
            // a bound volume is a box of the size of its brush, scaled by the actor
            Float64 size[ 3 ];
            const Float64* volumeSize = GUCEF_NULL;
            if ( !actorProps.GetBool( "bUnbound", false ) && ReadBrushSize( state, actor, actorProps, size ) )
            {
                for ( UInt32 a=0; a<3; ++a )
                    size[ a ] *= fabs( state.actorWorld[ actorIndex ].s[ a ] );
                volumeSize = size;
            }
            AddEnvironment( state, actorProps, actor.className, state.actorWorld[ actorIndex ].t, node, volumeSize );
        }
        else
        if ( "RuntimeVirtualTextureVolume" == actor.className )
            AddRuntimeVirtualTextureVolume( state, actorIndex, node );
        else
        if ( EndsWithText( actor.className, "Volume" ) )
            AddVolume( state, actor, actorProps, node );

        if ( "LevelInstance" == actor.className || "PackedLevelActor" == actor.className )
        {
            bool packed = false;
            if ( "PackedLevelActor" == actor.className )
                for ( size_t c=0; c<actor.components.size() && !packed; ++c )
                    if ( actor.components[ c ] < level.components.size() )
                        packed = IsInstancedMeshClass( level.components[ actor.components[ c ] ].className );
            const CORE::CString worldPath = actorProps.GetString( "WorldAsset" );
            if ( packed )
                ++m_packedLevelActors;
            else
            if ( !worldPath.IsNULLOrEmpty() && "None" != worldPath )
            {
                ++state.counts.sublevels;
                AddSubWorld( worldPath, (Int32) node, STrs(), state.actorWorld[ actorIndex ], state.depth + 1, ObjectNameOf( worldPath ), "levelInstance" );
            }
        }
        state.actorState[ actorIndex ] = 2;
    }

    void BuildComponent( SLevelState& state, UInt32 actorIndex, UInt32 componentIndex )
    {GUCEF_TRACE;

        if ( 0 != state.componentState[ componentIndex ] )
            return;
        state.componentState[ componentIndex ] = 1;
        const CUnrealLevel& level = state.world->level;
        const CUnrealLevel::SActor& actor = level.actors[ actorIndex ];
        const CUnrealLevel::SComponent& component = level.components[ componentIndex ];

        // the saved properties on top of those of the archetypes of the component
        CORE::CDataNode merged( "properties" );
        if ( component.archetype.HasChildren() )
            Overlay( component.archetype, component.properties, merged );
        const CUnrealObjectProperties props( component.archetype.HasChildren() ? merged : component.properties );
        if ( "ProceduralFoliageComponent" == component.className )
            ++m_proceduralComponents;
        const bool isRoot = (Int32) componentIndex == actor.rootComponent;
        if ( !isRoot && !IsSceneComponentClass( component.className, props ) )
        {
            state.componentState[ componentIndex ] = 2;
            return;
        }

        Int32 parentNode = state.actorNode[ actorIndex ];
        STrs parentWorld = state.actorWorld[ actorIndex ];
        if ( !isRoot && component.parent >= 0 && (UInt32) component.parent != componentIndex )
        {
            const UInt32 target = (UInt32) component.parent;
            const Int32 owner = state.ownerOfComponent[ target ];
            if ( owner >= 0 && (UInt32) owner != actorIndex )
                BuildActor( state, (UInt32) owner );
            else
            if ( owner >= 0 )
                BuildComponent( state, actorIndex, target );
            if ( state.componentNode[ target ] >= 0 )
            {
                parentNode = state.componentNode[ target ];
                parentWorld = state.componentWorld[ target ];
            }
        }

        // an attachment to a socket: the component goes below the bone of the socket, or at the socket of a static mesh
        STrs socketLocal;
        bool socketed = false;
        if ( !isRoot && !component.attachSocket.IsNULLOrEmpty() && component.parent >= 0 && (UInt32) component.parent != componentIndex && state.componentNode[ (size_t) component.parent ] >= 0 )
            socketed = AttachToSocket( component.attachSocket, state.componentNode[ (size_t) component.parent ], parentNode, parentWorld, socketLocal );

        STrs local;
        if ( !isRoot )
            local = ReadLocal( props, parentWorld );
        STrs nodeLocal = local;
        if ( socketed )
            nodeLocal = Compose( socketLocal, local );
        const UInt32 node = m_scene->AddNode( component.name, parentNode );
        CUnrealTransformMath::SetNodeTransform( m_scene->m_nodes[ node ], nodeLocal.t, nodeLocal.q, nodeLocal.s );
        state.componentNode[ componentIndex ] = (Int32) node;
        state.componentWorld[ componentIndex ] = Compose( parentWorld, local );
        if ( state.actorNode[ actorIndex ] >= 0 )
            m_binder.AddComponent( (UInt32) state.actorNode[ actorIndex ], component.name, node );

        CORE::CDataNode& extras = m_scene->m_nodes[ node ].extras;
        SetString( extras, "unrealClass", component.className );
        if ( !component.attachSocket.IsNULLOrEmpty() )
        {
            SetString( extras, "attachSocket", component.attachSocket );
            if ( !socketed && !isRoot )
                ++m_socketAttachments;
        }
        if ( props.Has( "bVisible" ) && !props.GetBool( "bVisible", true ) )
            extras.SetAttribute( "visible", false );
        if ( props.GetBool( "bHiddenInGame", false ) )
            extras.SetAttribute( "hiddenInGame", true );
        if ( props.Has( "Mobility" ) )
            SetString( extras, "mobility", props.GetString( "Mobility" ) );
        if ( props.Has( "CastShadow" ) )
            extras.SetAttribute( "castShadows", props.GetBool( "CastShadow", true ) );

        const CORE::CString& className = component.className;
        if ( "StaticMeshComponent" == className )
            PlaceStaticMesh( state, props, node );
        else
        if ( IsInstancedMeshClass( className ) )
            AddInstanceBatch( state, component, props, node );
        else
        if ( IsLightClass( className ) )
            AddLightComponent( state, props, className, node );
        else
        if ( IsEnvironmentClass( className ) )
            AddEnvironment( state, props, className, state.componentWorld[ componentIndex ].t, (Int32) node );
        else
        if ( "NiagaraComponent" == className )
            AddParticleComponent( state, props, className, props.GetString( "Asset" ), false, node );
        else
        if ( "ParticleSystemComponent" == className )
            AddParticleComponent( state, props, className, props.GetString( "Template" ), true, node );
        else
        if ( "AudioComponent" == className )
            AddSoundComponent( state, props, node );
        else
        if ( "SkeletalMeshComponent" == className )
            AddSkeletalComponent( state, props, node );
        else
        if ( "DecalComponent" == className )
            AddDecal( state, componentIndex, props, node );
        else
        if ( "CameraComponent" == className || "CineCameraComponent" == className )
            AddCamera( state, props, className, node );
        else
        if ( "TextRenderComponent" == className )
            AddText( state, props, node );
        else
        if ( "WindDirectionalSourceComponent" == className )
            AddWindSource( state, props, node );
        else
        if ( className.HasSubstr( "ReflectionCaptureComponent" ) >= 0 )
            AddReflectionCapture( state, props, className, node );
        else
        if ( "SplineMeshComponent" == className )
            AddSplineMesh( state, actorIndex, component, props, node );
        else
        if ( "RuntimeVirtualTextureComponent" == className && "RuntimeVirtualTextureVolume" == state.world->level.actors[ actorIndex ].className )
            ;       // the volume of the actor is converted from this component by AddRuntimeVirtualTextureVolume()
        else
        if ( "BrushComponent" != className && "SceneComponent" != className )
            CountSkip( m_skippedComponents, className, GetComponentSkipReason( className ) );
        state.componentState[ componentIndex ] = 2;
    }

    /**
     *  Clones the template of a Blueprint below the parent node. The prefab instances that the copy of the nodes adds to the prefab of the
     *  Blueprint belong to the prefab of the level: they move there
     */
    bool PlaceBlueprint( UInt32 templateRoot, Int32 parentNode, UInt32& node )
    {GUCEF_TRACE;

        GUCEF::vector< size_t > sizes;
        sizes.reserve( m_scene->m_prefabs.size() );
        for ( size_t p=0; p<m_scene->m_prefabs.size(); ++p )
            sizes.push_back( m_scene->m_prefabs[ p ].instances.size() );
        if ( !m_cache.Place( templateRoot, (UInt32) parentNode, node ) )
            return false;

        ASSETCONVERTER::CAssetPrefab::TInstanceVector moved;
        for ( size_t p=0; p<sizes.size(); ++p )
        {
            ASSETCONVERTER::CAssetPrefab::TInstanceVector& instances = m_scene->m_prefabs[ p ].instances;
            if ( (Int32) p == m_prefab || instances.size() <= sizes[ p ] )
                continue;
            for ( size_t i=sizes[ p ]; i<instances.size(); ++i )
                moved.push_back( instances[ i ] );
            instances.erase( instances.begin() + sizes[ p ], instances.end() );
        }
        ASSETCONVERTER::CAssetPrefab::TInstanceVector& levelInstances = m_scene->m_prefabs[ (size_t) m_prefab ].instances;
        levelInstances.insert( levelInstances.end(), moved.begin(), moved.end() );
        return true;
    }

    static CORE::CString WithoutGenVariable( const CORE::CString& name )
    {GUCEF_TRACE;

        const CORE::CString suffix = "_GEN_VARIABLE";
        if ( name.Length() > suffix.Length() && name.EndsWith( suffix ) )
            return name.SubstrFromRange( 0, name.Length() - suffix.Length() );
        return name;
    }

    /** 'over' on top of 'base': a property of 'over' replaces the one of 'base' of the same name */
    static void Overlay( const CORE::CDataNode& base, const CORE::CDataNode& over, CORE::CDataNode& out )
    {GUCEF_TRACE;

        for ( CORE::CDataNode::const_iterator b = base.ConstBegin(); b != base.ConstEnd(); ++b )
            out.AddChild( **b );
        for ( CORE::CDataNode::const_iterator o = over.ConstBegin(); o != over.ConstEnd(); ++o )
        {
            const CORE::CString& name = (*o)->GetName();
            if ( !name.IsNULLOrEmpty() )
                out.DelChild( name );
            out.AddChild( **o );
        }
    }

    /** The node of the clone that carries the light of a light component: the component node, or its child named after the component */
    Int32 FindLightNode( UInt32 node, const CORE::CString& componentName ) const
    {GUCEF_TRACE;

        if ( m_scene->m_nodes[ node ].light >= 0 )
            return (Int32) node;
        const CORE::CString lightName = componentName + ".light";
        const ASSETCONVERTER::CAssetNode::TUInt32Vector& children = m_scene->m_nodes[ node ].children;
        for ( size_t c=0; c<children.size(); ++c )
            if ( m_scene->m_nodes[ children[ c ] ].light >= 0 && m_scene->m_nodes[ children[ c ] ].name == lightName )
                return (Int32) children[ c ];
        return -1;
    }

    static bool HoldsLightProperty( const CORE::CDataNode& saved )
    {GUCEF_TRACE;

        static const char* const names[] =
        {
            "Intensity", "IntensityUnits", "LightColor", "Temperature", "bUseTemperature", "AttenuationRadius", "InnerConeAngle", "OuterConeAngle",
            "bAffectsWorld", "SourceRadius", "SourceLength", "SourceWidth", "SourceHeight", "IESTexture", "LightFunctionMaterial"
        };
        for ( UInt32 n=0; n<sizeof( names ) / sizeof( names[ 0 ] ); ++n )
            if ( GUCEF_NULL != saved.FindChild( CORE::CString( names[ n ] ) ) )
                return true;
        return false;
    }

    /** Makes the light of a clone from the properties of the light component with the overrides of the level */
    void OverrideLight( SLevelState& state, const CUnrealSceneAssetCache::SBlueprintComponent& component, const CUnrealObjectProperties& props, UInt32 node )
    {GUCEF_TRACE;

        ASSETCONVERTER::CAssetScene scratch;
        scratch.AddNode( component.name );
        const Int32 made = CUnrealLightConverter::AddLight( props, component.className, m_ue5, 0, scratch, m_lightCounts );
        Int32 target = FindLightNode( node, component.name );
        if ( made < 0 || scratch.m_nodes[ (size_t) made ].light < 0 )
        {
            if ( target >= 0 )
                m_scene->m_nodes[ (size_t) target ].light = -1;
            return;
        }
        ASSETCONVERTER::CAssetLight light = scratch.m_lights[ (size_t) scratch.m_nodes[ (size_t) made ].light ];
        light.name = component.name + ".light";
        m_scene->m_lights.push_back( light );
        if ( target < 0 )
        {
            target = (Int32) m_scene->AddNode( light.name, (Int32) node );
            m_scene->m_nodes[ (size_t) target ].transform = scratch.m_nodes[ (size_t) made ].transform;
        }
        m_scene->m_nodes[ (size_t) target ].light = (Int32) m_scene->m_lights.size() - 1;
    }

    /** The instances of an instanced component of a placed Blueprint: those of the level when it saved them, else those of the template */
    void AddBlueprintBatch( SLevelState& state, const CUnrealSceneAssetCache::SBlueprintComponent& component, const CUnrealLevel::SComponent* saved, const CUnrealObjectProperties& props, UInt32 node )
    {GUCEF_TRACE;

        GUCEF::vector< Float32 > transforms;
        UInt32 customDataFloats = 0;
        bool found = false;
        if ( GUCEF_NULL != saved )
        {
            const GUCEF::vector< CUnrealPackage* >& packages = state.world->reader->GetPackages();
            if ( saved->exportIndex >= 0 && saved->packageSlot >= 0 && (size_t) saved->packageSlot < packages.size() )
            {
                CUnrealInstancedMeshReader::TInstanceVector instances;
                bool hasData = false;
                CORE::CString error;
                if ( CUnrealInstancedMeshReader::Read( *packages[ (size_t) saved->packageSlot ], (UInt32) saved->exportIndex, instances, hasData, customDataFloats, error ) )
                {
                    if ( hasData )
                    {
                        ToTransforms( instances, transforms );
                        found = true;
                    }
                }
                else
                {
                    ++m_unreadInstances;
                    if ( m_reportedErrors.insert( error ).second )
                        m_report->AddWarning( SourceName, saved->name, "The instances cannot be read: " + error );
                    return;
                }
            }
        }
        if ( !found && component.hasInstanceData )
        {
            transforms = component.transforms;
            customDataFloats = component.customDataFloats;
            found = true;
        }
        CORE::CDataNode& extras = m_scene->m_nodes[ node ].extras;
        if ( !found )
        {
            extras.SetAttribute( "instancesFromArchetype", true );
            CountSkip( m_withoutBlueprintInstances, component.className, "neither the level nor the template of the Blueprint holds the instances of the component" );
            return;
        }
        if ( transforms.empty() )
            return;

        const CORE::CString meshPath = props.GetString( "StaticMesh" );
        CORE::CString vfsPath;
        bool resolved = false;
        if ( !meshPath.IsNULLOrEmpty() && "None" != meshPath )
        {
            resolved = ResolveMesh( meshPath, vfsPath );
            SetString( extras, "staticMesh", meshPath );
            state.counts.meshes.insert( resolved ? vfsPath : meshPath );
        }
        AddBatch( state, component.name, component.className, props, node, meshPath, vfsPath, resolved, transforms, customDataFloats );
    }

    /**
     *  The components of a placed Blueprint actor: the clone of the template has the nodes, here the properties that the level saved for
     *  the components are applied (transform, mesh, materials, light, visibility), the instanced components get their batches, and the
     *  components that only the level knows are built like native components
     */
    void BuildBlueprintActor( SLevelState& state, UInt32 actorIndex, const CUnrealSceneAssetCache::SBlueprintTemplate& blueprint, UInt32 newRoot )
    {GUCEF_TRACE;

        const CUnrealLevel& level = state.world->level;
        const CUnrealLevel::SActor& actor = level.actors[ actorIndex ];
        const size_t count = blueprint.components.size();

        GUCEF::map< CORE::CString, UInt32 > savedByName;
        for ( size_t c=0; c<actor.components.size(); ++c )
            if ( actor.components[ c ] < level.components.size() )
                savedByName[ WithoutGenVariable( level.components[ actor.components[ c ] ].name ) ] = actor.components[ c ];

        GUCEF::vector< STrs > worlds( count );
        for ( size_t i=0; i<count; ++i )
        {
            const CUnrealSceneAssetCache::SBlueprintComponent& component = blueprint.components[ i ];
            const UInt32 node = newRoot + component.orderIndex;
            if ( (size_t) node >= m_scene->m_nodes.size() )
                continue;
            const STrs& parentWorld = component.parentIndex >= 0 && (size_t) component.parentIndex < i ? worlds[ (size_t) component.parentIndex ] : state.actorWorld[ actorIndex ];

            const CUnrealLevel::SComponent* saved = GUCEF_NULL;
            UInt32 savedIndex = 0;
            GUCEF::map< CORE::CString, UInt32 >::const_iterator found = savedByName.find( component.name );
            if ( found != savedByName.end() )
            {
                savedIndex = (*found).second;
                saved = &level.components[ savedIndex ];
            }

            // the properties of the template with the ones the level saved on top
            CORE::CDataNode merged( "properties" );
            if ( GUCEF_NULL != saved && saved->properties.HasChildren() )
                Overlay( component.properties, saved->properties, merged );
            const CUnrealObjectProperties props( GUCEF_NULL != saved && saved->properties.HasChildren() ? merged : component.properties );

            // the root component of the level is the actor: its transform is on the clone
            const bool isRoot = GUCEF_NULL != saved && (Int32) savedIndex == actor.rootComponent;
            STrs local;
            if ( !isRoot )
                local = ReadLocal( props, parentWorld );
            CUnrealTransformMath::SetNodeTransform( m_scene->m_nodes[ node ], local.t, local.q, local.s );
            worlds[ i ] = Compose( parentWorld, local );
            if ( GUCEF_NULL != saved )
            {
                state.componentNode[ savedIndex ] = (Int32) node;
                state.componentWorld[ savedIndex ] = worlds[ i ];
                state.componentState[ savedIndex ] = 2;
                if ( saved->properties.HasChildren() )
                {
                    CORE::CDataNode& extras = m_scene->m_nodes[ node ].extras;
                    if ( props.Has( "bVisible" ) )
                        extras.SetAttribute( "visible", props.GetBool( "bVisible", true ) );
                    if ( props.Has( "bHiddenInGame" ) )
                        extras.SetAttribute( "hiddenInGame", props.GetBool( "bHiddenInGame", false ) );
                    if ( props.Has( "Mobility" ) )
                        SetString( extras, "mobility", props.GetString( "Mobility" ) );
                    if ( props.Has( "CastShadow" ) )
                        extras.SetAttribute( "castShadows", props.GetBool( "CastShadow", true ) );
                }
            }

            const CORE::CString& className = component.className;
            if ( component.instanced )
                AddBlueprintBatch( state, component, saved, props, node );
            else
            if ( "StaticMeshComponent" == className || EndsWithText( className, "StaticMeshComponent" ) )
            {
                CORE::CString meshPath = component.meshPath;
                CORE::CString vfsPath = component.meshVfsPath;
                if ( GUCEF_NULL != saved && ( saved->properties.FindChild( CORE::CString( "StaticMesh" ) ) || saved->properties.FindChild( CORE::CString( "OverrideMaterials" ) ) ) )
                {
                    meshPath = props.GetString( "StaticMesh" );
                    if ( "None" == meshPath )
                        meshPath.Clear();
                    vfsPath.Clear();
                    if ( !meshPath.IsNULLOrEmpty() )
                        ResolveMesh( meshPath, vfsPath );
                    ASSETCONVERTER::CAssetNode& meshNode = m_scene->m_nodes[ node ];
                    meshNode.prefabInstance = vfsPath;
                    if ( !meshPath.IsNULLOrEmpty() )
                        SetString( meshNode.extras, "staticMesh", meshPath );

                    // the prefab instance of the template for this node gives way to the one of the saved materials
                    ASSETCONVERTER::CAssetPrefab::TInstanceVector& levelInstances = m_scene->m_prefabs[ (size_t) m_prefab ].instances;
                    for ( size_t n=levelInstances.size(); n>0; --n )
                        if ( levelInstances[ n-1 ].node == node )
                        {
                            levelInstances.erase( levelInstances.begin() + ( n - 1 ) );
                            break;
                        }
                    const CORE::CString::StringVector overrides = OverrideMaterialsOf( props );
                    if ( !overrides.empty() && !vfsPath.IsNULLOrEmpty() )
                    {
                        ASSETCONVERTER::CAssetPrefabInstance instance;
                        instance.node = node;
                        instance.sourcePrefab = vfsPath;
                        CORE::CString::StringVector names;
                        MaterialNamesOf( meshPath, true, overrides, names );
                        instance.overrides.SetValuesOfChildByName( "materials", names );
                        levelInstances.push_back( instance );
                    }
                }
                if ( !meshPath.IsNULLOrEmpty() )
                {
                    ++state.counts.meshComponents;
                    state.counts.meshes.insert( vfsPath.IsNULLOrEmpty() ? meshPath : vfsPath );
                }
            }
            else
            if ( IsLightClass( className ) )
            {
                if ( GUCEF_NULL != saved && HoldsLightProperty( saved->properties ) )
                    OverrideLight( state, component, props, node );
                if ( FindLightNode( node, component.name ) >= 0 )
                    ++state.counts.lights;
            }
        }

        // what only the level knows: components that the construction script made and components that were added to the actor
        for ( size_t c=0; c<actor.components.size(); ++c )
        {
            const UInt32 componentIndex = actor.components[ c ];
            if ( componentIndex >= level.components.size() || 0 != state.componentState[ componentIndex ] )
                continue;
            const CORE::CString creation = CUnrealObjectProperties( level.components[ componentIndex ].properties ).GetString( "CreationMethod" );
            if ( creation.HasSubstr( "UserConstructionScript" ) >= 0 )
                ++m_constructionScriptComponents;
            else
            if ( creation.HasSubstr( "Instance" ) >= 0 )
                ++m_addedComponents;
            BuildComponent( state, actorIndex, componentIndex );
        }
    }

    /**
     *  A spline mesh component: the mesh of the component deformed along its spline (the deformation of the vertex shader of the engine,
     *  baked into a template per mesh, spline and material overrides) and placed below the node. The node keeps the unreal name of the
     *  mesh in its extras. The component stays a node without a mesh when the mesh is not in the pack or cannot be deformed.
     */
    void AddSplineMesh( SLevelState& state, UInt32 actorIndex, const CUnrealLevel::SComponent& component, const CUnrealObjectProperties& props, UInt32 node )
    {GUCEF_TRACE;

        CORE::CDataNode& extras = m_scene->m_nodes[ node ].extras;
        extras.SetAttribute( "splineMesh", true );
        const CORE::CString meshPath = props.GetString( "StaticMesh" );
        const CUnrealLevel::SActor& actor = state.world->level.actors[ actorIndex ];
        if ( actor.className.Length() >= 9 && actor.className.SubstrFromRange( 0, 9 ) == "Landscape" )
        {
            ++m_landscapeSplineMeshes;
            return;
        }
        if ( meshPath.IsNULLOrEmpty() || "None" == meshPath )
        {
            ++m_splineWithoutMesh;
            return;
        }
        SetString( extras, "staticMesh", meshPath );
        if ( props.Has( "BodySetup" ) )
            ++m_splineBodySetups;

        const GUCEF::vector< CUnrealPackage* >& packages = state.world->reader->GetPackages();
        Int32 ue4Version = 0;
        if ( component.packageSlot >= 0 && (size_t) component.packageSlot < packages.size() )
            ue4Version = packages[ (size_t) component.packageSlot ]->GetVersions().GetUe4Version();
        CUnrealSplineMeshParams params;
        if ( !params.Read( props, (UInt32) ue4Version ) )
        {
            CountSkip( m_skippedComponents, component.className, "the spline parameters hold a value that is not a finite number or a forward axis that is not X, Y or Z: the mesh is left out and the node kept" );
            return;
        }
        const Int32 splineTemplate = m_cache.GetSplineMesh( meshPath, params, OverrideMaterialsOf( props ) );
        UInt32 clone = 0;
        if ( splineTemplate < 0 || !m_cache.Place( (UInt32) splineTemplate, node, clone ) )
        {
            ++m_unresolvedSplineMeshes;
            CountSkip( m_skippedComponents, component.className, "the mesh of the component is not in the pack or cannot be deformed along its spline: the mesh is left out and the node kept" );
            return;
        }
        ++m_splineComponents;
        ++state.counts.meshComponents;
        state.counts.meshes.insert( meshPath );
    }

    /** Records the relation of the asset to the file of an object path once per kind and path; true when the path is in the pack */
    bool RecordRelation( const CORE::CString& kind, const CORE::CString& objectPath )
    {GUCEF_TRACE;

        if ( objectPath.IsNULLOrEmpty() || "None" == objectPath )
            return false;
        CORE::CString vfsPath;
        const bool resolved = m_resolver->Resolve( objectPath, vfsPath );
        if ( m_relations.insert( kind + "|" + objectPath ).second )
        {
            if ( resolved )
                m_scene->AddReference( kind, vfsPath, objectPath );
            else
                m_scene->AddUnresolvedReference( kind, objectPath );
        }
        return resolved;
    }

    void AddLightComponent( SLevelState& state, const CUnrealObjectProperties& props, const CORE::CString& className, UInt32 node )
    {GUCEF_TRACE;

        if ( CUnrealLightConverter::AddLight( props, className, m_ue5, node, *m_scene, m_lightCounts ) >= 0 )
            ++state.counts.lights;
    }

    void AddEnvironment( SLevelState& state, const CUnrealObjectProperties& props, const CORE::CString& className, const Float64 worldTranslation[ 3 ], Int32 node, const Float64* volumeSize = GUCEF_NULL )
    {GUCEF_TRACE;

        ++state.counts.environment;
        CORE::CString note;
        CORE::CString::StringVector notConverted;
        CUnrealEnvironmentConverter::Add( props, className, worldTranslation, node, *m_scene, note, m_ue5, volumeSize, &notConverted );
        if ( !note.IsNULLOrEmpty() )
            ++m_notes[ className + ": " + note ];
        for ( size_t n=0; n<notConverted.size(); ++n )
            ++m_notConverted[ notConverted[ n ] ];
    }

    void AddParticleComponent( SLevelState& state, const CUnrealObjectProperties& props, const CORE::CString& className, const CORE::CString& systemPath, bool cascade, UInt32 node )
    {GUCEF_TRACE;

        if ( systemPath.IsNULLOrEmpty() || "None" == systemPath )
        {
            CountSkip( m_skippedComponents, className, "the component names no particle system" );
            return;
        }
        CORE::CDataNode& extras = m_scene->m_nodes[ node ].extras;
        SetString( extras, "particleSystem", systemPath );
        if ( props.Has( "bAutoActivate" ) && !props.GetBool( "bAutoActivate", true ) )
            extras.SetAttribute( "autoActivate", false );
        const Int32 templateRoot = m_cache.GetParticleTemplate( systemPath, cascade );
        UInt32 placed = 0;
        if ( templateRoot < 0 || !m_cache.Place( (UInt32) templateRoot, node, placed ) )
        {
            ++m_unconvertedParticles[ systemPath ];
            return;
        }
        ++state.counts.particleSystems;
    }

    void AddSoundComponent( SLevelState& state, const CUnrealObjectProperties& props, UInt32 node )
    {GUCEF_TRACE;

        const CORE::CString soundPath = props.GetString( "Sound" );
        if ( soundPath.IsNULLOrEmpty() || "None" == soundPath )
        {
            CountSkip( m_skippedComponents, "AudioComponent", "the component names no sound" );
            return;
        }
        CORE::CDataNode& extras = m_scene->m_nodes[ node ].extras;
        SetString( extras, "sound", soundPath );
        if ( props.Has( "bAutoActivate" ) && !props.GetBool( "bAutoActivate", true ) )
            extras.SetAttribute( "autoActivate", false );
        const Int32 effect = m_cache.GetAudioEffect( soundPath );
        if ( effect < 0 )
        {
            ++m_unconvertedSounds[ soundPath ];
            return;
        }

        ASSETCONVERTER::CAssetSoundEmitter emitter;
        emitter.name = m_scene->m_nodes[ node ].name + ".sound." + CORE::UInt32ToString( node );
        emitter.node = (Int32) node;
        emitter.audioEffect = (UInt32) effect;
        emitter.trigger = ASSETCONVERTER::SOUNDEMITTERTRIGGER_START;
        emitter.volume = (Float32) props.GetDouble( "VolumeMultiplier", 1.0 );
        emitter.pitch = (Float32) props.GetDouble( "PitchMultiplier", 1.0 );
        emitter.follow = true;

        // the attenuation of the component replaces that of the sound
        CORE::CString::StringVector notes;
        const CORE::CDataNode* attenuation = GUCEF_NULL;
        CORE::CDataNode assetProperties( "root" );
        if ( props.GetBool( "bOverrideAttenuation", false ) )
            attenuation = props.Find( "AttenuationOverrides" );
        else
        {
            const CORE::CString attenuationPath = props.GetString( "AttenuationSettings" );
            if ( !attenuationPath.IsNULLOrEmpty() && "None" != attenuationPath &&
                 CUnrealSoundConverter::ReadAssetProperties( *m_resolver, attenuationPath, "SoundAttenuation", assetProperties ) )
                attenuation = assetProperties.FindChild( "Attenuation" );
        }
        if ( GUCEF_NULL != attenuation )
        {
            CUnrealSoundConverter::ReadAttenuation( *attenuation, emitter.attenuation, notes );
            emitter.overrideAttenuation = true;
        }
        for ( size_t n=0; n<notes.size(); ++n )
            ++m_notes[ "AudioComponent: " + notes[ n ] ];
        m_scene->m_soundEmitters.push_back( emitter );
        ++state.counts.sounds;
    }

    void AddSkeletalComponent( SLevelState& state, const CUnrealObjectProperties& props, UInt32 node )
    {GUCEF_TRACE;

        CORE::CString meshPath = props.GetString( "SkeletalMeshAsset" );
        if ( meshPath.IsNULLOrEmpty() || "None" == meshPath )
            meshPath = props.GetString( "SkeletalMesh" );
        if ( meshPath.IsNULLOrEmpty() || "None" == meshPath )
        {
            CountSkip( m_skippedComponents, "SkeletalMeshComponent", "the component names no skeletal mesh" );
            return;
        }
        CORE::CDataNode& extras = m_scene->m_nodes[ node ].extras;
        SetString( extras, "skeletalMesh", meshPath );
        const CORE::CString animation = props.GetString( "AnimationData/AnimToPlay" );
        if ( !animation.IsNULLOrEmpty() && "None" != animation )
        {
            SetString( extras, "animation", animation );
            RecordRelation( ASSETCONVERTER::CAssetReference::KindUsesAnimation, animation );
        }
        const CORE::CString animClass = props.GetString( "AnimClass" );
        if ( !animClass.IsNULLOrEmpty() && "None" != animClass )
            SetString( extras, "animClass", animClass );
        if ( props.Has( "AnimationData/AnimationMode" ) )
            SetString( extras, "animationMode", props.GetString( "AnimationData/AnimationMode" ) );
        else
        if ( props.Has( "AnimationMode" ) )
            SetString( extras, "animationMode", props.GetString( "AnimationMode" ) );

        UInt32 meshRoot = 0;
        if ( m_cache.PlaceSkeletalMesh( meshPath, OverrideMaterialsOf( props ), node, meshRoot ) )
            ++state.counts.skeletalMeshes;
        else
            ++m_unplacedSkeletal[ meshPath ];
    }

    void AddDecal( SLevelState& state, UInt32 componentIndex, const CUnrealObjectProperties& props, UInt32 node )
    {GUCEF_TRACE;

        ++state.counts.others;
        Int32 material = -1;
        const CORE::CString materialPath = props.GetString( "DecalMaterial" );
        if ( !materialPath.IsNULLOrEmpty() && "None" != materialPath )
        {
            SetString( m_scene->m_nodes[ node ].extras, "decalMaterial", materialPath );
            RecordRelation( ASSETCONVERTER::CAssetReference::KindUsesMaterial, materialPath );
            material = m_cache.GetMaterial( materialPath );
        }
        if ( CUnrealDecalConverter::AddToScene( props, node, state.componentWorld[ componentIndex ].s, material, *m_scene ) >= 0 )
            ++m_decals;
    }

    void AddCamera( SLevelState& state, const CUnrealObjectProperties& props, const CORE::CString& className, UInt32 node )
    {GUCEF_TRACE;

        ++state.counts.others;
        CUnrealCameraConverter::AddCamera( props, className, m_ue5, m_ue4, node, *m_scene );
        const ASSETCONVERTER::CAssetCamera& made = m_scene->m_cameras.back();
        CORE::CDataNode* camera = m_scene->m_nodes[ node ].extras.FindOrAddChild( "camera" );
        if ( GUCEF_NULL == camera )
            return;
        const bool cine = "CineCameraComponent" == className;
        SetString( *camera, "kind", cine ? "cine" : "perspective" );
        camera->SetAttribute( "fieldOfView", (Float32) props.GetDouble( "FieldOfView", 90.0 ) );
        camera->SetAttribute( "aspectRatio", (Float32) props.GetDouble( "AspectRatio", 1.777778 ) );
        SetString( *camera, "projectionMode", props.GetString( "ProjectionMode", "Perspective" ) );
        if ( props.Has( "OrthoWidth" ) )
            camera->SetAttribute( "orthoWidth", (Float32) props.GetDouble( "OrthoWidth", 512.0 ) );
        if ( cine )
        {
            camera->SetAttribute( "focalLength", (Float32) props.GetDouble( "CurrentFocalLength", 35.0 ) );
            camera->SetAttribute( "sensorWidth", made.sensorWidth );
            camera->SetAttribute( "sensorHeight", made.sensorHeight );
            camera->SetAttribute( "aperture", (Float32) props.GetDouble( "CurrentAperture", 2.8 ) );
            SetString( *camera, "focusMethod", props.GetString( "FocusSettings/FocusMethod", "Manual" ) );
            camera->SetAttribute( "focusDistance", (Float32) props.GetDouble( "FocusSettings/ManualFocusDistance", 100000.0 ) );
        }
    }

    /**
     *  A wind directional source: one object of the array "wind" in the extras of the scene, as the wind source cook reads it. The wind blows
     *  along the forward axis of the node. The defaults are those of UWindDirectionalSourceComponent; the radius only counts for a point wind.
     */
    void AddWindSource( SLevelState& state, const CUnrealObjectProperties& props, UInt32 node )
    {GUCEF_TRACE;

        ++state.counts.others;
        CORE::CDataNode* sources = m_scene->m_extras.FindOrAddChild( "wind" );
        if ( GUCEF_NULL == sources )
            return;
        CORE::CDataNode source( "source" );
        const bool pointWind = props.GetBool( "bPointWind", false );
        source.SetAttribute( "node", (Int32) node );
        source.SetAttribute( "strength", (Float32) props.GetDouble( "Strength", 1.0 ) );
        source.SetAttribute( "speed", (Float32) props.GetDouble( "Speed", 1.0 ) );
        source.SetAttribute( "minGust", (Float32) props.GetDouble( "MinGustAmount", 1.0 ) );
        source.SetAttribute( "maxGust", (Float32) props.GetDouble( "MaxGustAmount", 2.0 ) );
        source.SetAttribute( "radius", pointWind ? (Float32) props.GetDouble( "Radius", 1000.0 ) : 0.0f );
        source.SetAttribute( "pointWind", pointWind );
        sources->AddChild( source );
        ++m_windSources;
        if ( !props.Has( "Strength" ) || !props.Has( "Speed" ) || !props.Has( "MinGustAmount" ) || !props.Has( "MaxGustAmount" ) )
            ++m_windDefaulted;
    }

    void AddText( SLevelState& state, const CUnrealObjectProperties& props, UInt32 node )
    {GUCEF_TRACE;

        ++state.counts.others;
        CORE::CDataNode* text = m_scene->m_nodes[ node ].extras.FindOrAddChild( "text" );
        if ( GUCEF_NULL == text )
            return;
        SetString( *text, "text", props.GetString( "Text" ) );
        text->SetAttribute( "worldSize", (Float32) props.GetDouble( "WorldSize", 26.0 ) );
        text->SetAttribute( "colourR", (Float32) props.GetComponent( "TextRenderColor", "r", 255.0 ) / 255.0f );
        text->SetAttribute( "colourG", (Float32) props.GetComponent( "TextRenderColor", "g", 255.0 ) / 255.0f );
        text->SetAttribute( "colourB", (Float32) props.GetComponent( "TextRenderColor", "b", 255.0 ) / 255.0f );
    }

    void AddReflectionCapture( SLevelState& state, const CUnrealObjectProperties& props, const CORE::CString& className, UInt32 node )
    {GUCEF_TRACE;

        ++state.counts.others;
        CORE::CDataNode* capture = m_scene->m_nodes[ node ].extras.FindOrAddChild( "reflectionCapture" );
        if ( GUCEF_NULL == capture )
            return;
        SetString( *capture, "unrealClass", className );
        capture->SetAttribute( "influenceRadius", (Float32) props.GetDouble( "InfluenceRadius", 3000.0 ) );
        capture->SetAttribute( "brightness", (Float32) props.GetDouble( "Brightness", 1.0 ) );
        if ( props.Has( "BoxTransitionDistance" ) )
            capture->SetAttribute( "boxTransitionDistance", (Float32) props.GetDouble( "BoxTransitionDistance", 100.0 ) );
    }

    void AddLevelSequence( SLevelState& state, UInt32 actorIndex, const CUnrealObjectProperties& props, UInt32 node )
    {GUCEF_TRACE;

        ++state.counts.others;
        CORE::CString path = props.GetString( "LevelSequenceAsset" );
        if ( path.IsNULLOrEmpty() || "None" == path )
            path = props.GetString( "LevelSequence" );
        if ( path.IsNULLOrEmpty() || "None" == path )
            return;
        SetString( m_scene->m_nodes[ node ].extras, "levelSequence", path );
        RecordRelation( ASSETCONVERTER::CAssetReference::KindDependsOn, path );

        // the sequence is converted once every level is built: the binder knows all actors by then
        const CUnrealLevel::SActor& actor = state.world->level.actors[ actorIndex ];
        SPendingSequence pending;
        pending.node = node;
        pending.path = path;
        Overlay( actor.archetype, actor.properties, pending.properties );
        pending.actorName = actor.name;
        const GUCEF::vector< CUnrealPackage* >& packages = state.world->reader->GetPackages();
        pending.package = actor.packageSlot >= 0 && (size_t) actor.packageSlot < packages.size() ? packages[ (size_t) actor.packageSlot ] : state.world->package;
        m_pendingSequences.push_back( pending );
    }

    public:

    /** Converts the sequences of the LevelSequenceActors that the levels hold, bound to the nodes of the converted levels */
    void ConvertSequences( void )
    {GUCEF_TRACE;

        for ( size_t s=0; s<m_pendingSequences.size(); ++s )
        {
            SPendingSequence& pending = m_pendingSequences[ s ];
            if ( GUCEF_NULL != pending.package )
            {
                // the BindingOverrides object of the actor
                const CUnrealObjectProperties actorProps( pending.properties );
                const Int32 reference = actorProps.GetInt32( "BindingOverrides", 0 );
                if ( reference > 0 && (size_t) reference <= pending.package->GetExports().size() )
                {
                    CUnrealExportPropertyCache cache;
                    const CORE::CDataNode* overrides = cache.Get( *pending.package, reference - 1 );
                    if ( GUCEF_NULL != overrides )
                        m_binder.ReadBindingOverrides( *overrides, *pending.package );
                }
            }
            const size_t before = m_scene->m_sequences.size();
            const Int32 index = CUnrealLevelSequenceConverter::AddAssetToLevel( pending.path, *m_resolver, m_binder, pending.node, pending.properties, *m_scene, *m_report, m_provider, &m_cache );
            if ( index < 0 )
                continue;
            for ( size_t q=before; q<m_scene->m_sequences.size(); ++q )
            {
                ++m_sequences;
                m_sequencesBound += m_scene->m_sequences[ q ].m_extras.GetAttributeValue( "boundBindings" ).AsUInt32();
                m_sequencesUnbound += m_scene->m_sequences[ q ].m_extras.GetAttributeValue( "unresolvedBindings" ).AsUInt32();
            }
            SetString( m_scene->m_nodes[ pending.node ].extras, "sequence", m_scene->m_sequences[ (size_t) index ].m_name );
        }
        if ( m_sequences > 0 )
            m_report->AddInfo( SourceName, m_levelName, CORE::UInt32ToString( m_sequences ) + " sequences, " + CORE::UInt32ToString( m_sequencesBound ) + " bound, " + CORE::UInt32ToString( m_sequencesUnbound ) + " unresolved bindings" );
    }

    private:

    /** The full sizes of the brush of a volume: the CubeBuilder its BrushBuilder names, 200 when the volume names none; false for another kind of builder */
    bool ReadBrushSize( SLevelState& state, const CUnrealLevel::SActor& actor, const CUnrealObjectProperties& props, Float64 size[ 3 ] )
    {GUCEF_TRACE;

        size[ 0 ] = size[ 1 ] = size[ 2 ] = 200.0;
        const Int32 reference = props.GetInt32( "BrushBuilder", 0 );
        const GUCEF::vector< CUnrealPackage* >& packages = state.world->reader->GetPackages();
        if ( reference <= 0 || actor.packageSlot < 0 || (size_t) actor.packageSlot >= packages.size() )
            return true;
        CUnrealPackage& package = *packages[ (size_t) actor.packageSlot ];
        if ( (size_t) reference > package.GetExports().size() )
            return true;
        const CORE::CString builderClass = package.GetClassName( package.GetExports()[ (size_t) reference - 1 ] );
        if ( "CubeBuilder" != builderClass )
            return false;
        CUnrealArchiveReader reader;
        CORE::CDataNode root( "root" );
        CUnrealPropertyReader properties( package );
        if ( !package.OpenPropertyRange( (UInt32) reference - 1, reader ) || !properties.ReadExport( reader, root, builderClass ) )
            return true;
        const CUnrealObjectProperties builder( root );
        size[ 0 ] = builder.GetDouble( "X", 200.0 );
        size[ 1 ] = builder.GetDouble( "Y", 200.0 );
        size[ 2 ] = builder.GetDouble( "Z", 200.0 );
        return true;
    }

    /** A RuntimeVirtualTextureVolume: the volume of its RuntimeVirtualTextureComponent, with the saved properties on top of those of the archetypes */
    void AddRuntimeVirtualTextureVolume( SLevelState& state, UInt32 actorIndex, UInt32 node )
    {GUCEF_TRACE;

        const CUnrealLevel& level = state.world->level;
        const CUnrealLevel::SActor& actor = level.actors[ actorIndex ];
        ++state.counts.others;
        SetString( m_scene->m_nodes[ node ].extras, "volume", actor.className );
        for ( size_t c=0; c<actor.components.size(); ++c )
        {
            if ( actor.components[ c ] >= level.components.size() )
                continue;
            const CUnrealLevel::SComponent& component = level.components[ actor.components[ c ] ];
            if ( "RuntimeVirtualTextureComponent" != component.className )
                continue;
            CORE::CDataNode merged( "properties" );
            if ( component.archetype.HasChildren() )
                Overlay( component.archetype, component.properties, merged );
            const CUnrealObjectProperties props( component.archetype.HasChildren() ? merged : component.properties );
            CUnrealRuntimeVirtualTextureConverter::AddToScene( props, *m_resolver, node, *m_scene, *m_report );
            return;
        }
        m_report->AddSkipped( SourceName, actor.name, "Class RuntimeVirtualTextureVolume: the volume is not converted: it has no RuntimeVirtualTextureComponent" );
    }

    void AddVolume( SLevelState& state, const CUnrealLevel::SActor& actor, const CUnrealObjectProperties& props, UInt32 node )
    {GUCEF_TRACE;

        ++state.counts.others;
        SetString( m_scene->m_nodes[ node ].extras, "volume", actor.className );
        if ( "BlockingVolume" != actor.className )
        {
            ++m_volumes[ actor.className ];
            return;
        }
        Float64 size[ 3 ];
        if ( !ReadBrushSize( state, actor, props, size ) )
        {
            ++m_unboxedVolumes;
            return;
        }
        ASSETCONVERTER::CAssetCollider collider;
        collider.name = m_scene->m_nodes[ node ].name + ".collider";
        collider.shape = ASSETCONVERTER::COLLIDERSHAPE_BOX;
        for ( UInt32 a=0; a<3; ++a )
            collider.halfExtents[ a ] = (Float32) ( size[ a ] * 0.5 );
        m_scene->m_nodes[ node ].colliders.push_back( collider );
        ++m_boxedVolumes;
    }

    /** Resolves the package of a mesh; the relation is recorded the first time a path is seen. False when the mesh is not in the pack */
    bool ResolveMesh( const CORE::CString& meshPath, CORE::CString& vfsPath )
    {GUCEF_TRACE;

        TPathMap::const_iterator known = m_meshPaths.find( meshPath );
        if ( known == m_meshPaths.end() )
        {
            CORE::CString resolved;
            if ( m_resolver->Resolve( meshPath, resolved ) )
                m_scene->AddReference( ASSETCONVERTER::CAssetReference::KindUsesMesh, resolved, meshPath );
            else
            {
                resolved.Clear();
                m_scene->AddUnresolvedReference( ASSETCONVERTER::CAssetReference::KindUsesMesh, meshPath );
            }
            known = m_meshPaths.insert( TPathMap::value_type( meshPath, resolved ) ).first;
        }
        vfsPath = (*known).second;
        if ( vfsPath.IsNULLOrEmpty() )
        {
            ++m_unresolvedMeshes[ meshPath ];
            return false;
        }
        return true;
    }

    /** The level material name per slot of a mesh that a component overrides; an empty name keeps the material of the slot */
    void MaterialNamesOf( const CORE::CString& meshPath, bool meshResolved, const CORE::CString::StringVector& overrides, CORE::CString::StringVector& names )
    {GUCEF_TRACE;

        bool beyondSlots = false;
        m_cache.GetOverrideMaterialNames( meshPath, meshResolved, overrides, names, beyondSlots );
        if ( beyondSlots )
            ++m_extraOverrides;
    }

    /**
     *  Marks the node of a static mesh component as sky mesh (extras skyMesh) when the world radius of the bounds of the mesh is above
     *  CUnrealSkyConverter::SkyMeshMinRadius and every material of every slot, with the overrides of the component applied, is unlit
     */
    void MarkSkyMesh( const CORE::CString& meshPath, const CUnrealObjectProperties& props, UInt32 node )
    {GUCEF_TRACE;

        Float64 origin[ 3 ], extent[ 3 ];
        if ( !m_cache.GetMeshBounds( meshPath, origin, extent ) )
            return;
        Float64 worldScale = 1.0;
        for ( Int32 n = (Int32) node; n >= 0 && (size_t) n < m_scene->m_nodes.size(); n = m_scene->m_nodes[ (size_t) n ].parent )
            worldScale *= (Float64) m_scene->m_nodes[ (size_t) n ].transform.scale.GetChebyshevLength();
        if ( !CUnrealSkyConverter::IsSkyMesh( extent, worldScale, true ) )
            return;

        CORE::CString::StringVector slotNames, defaults;
        if ( !m_cache.GetMeshSlots( meshPath, slotNames, defaults ) || defaults.empty() )
            return;
        const CORE::CString::StringVector overrides = OverrideMaterialsOf( props );
        bool allUnlit = true;
        for ( size_t s=0; s<defaults.size() && allUnlit; ++s )
        {
            const CORE::CString& path = s < overrides.size() && !overrides[ s ].IsNULLOrEmpty() ? overrides[ s ] : defaults[ s ];
            const Int32 material = m_cache.GetMaterial( path );
            allUnlit = material >= 0 && (size_t) material < m_scene->m_materials.size() && m_scene->m_materials[ (size_t) material ].m_unlit;
        }
        if ( !CUnrealSkyConverter::IsSkyMesh( extent, worldScale, allUnlit ) )
            return;
        m_scene->m_nodes[ node ].extras.SetAttribute( "skyMesh", true );
        ++m_skyMeshes;
    }

    /** The nodes of the subtree below the root (the root included) that hold a mesh */
    void CollectMeshNodes( UInt32 root, GUCEF::vector< UInt32 >& nodes ) const
    {GUCEF_TRACE;

        GUCEF::vector< UInt32 > open;
        open.push_back( root );
        for ( size_t o=0; o<open.size() && o<1000000; ++o )
        {
            if ( open[ o ] >= m_scene->m_nodes.size() )
                continue;
            const ASSETCONVERTER::CAssetNode& current = m_scene->m_nodes[ open[ o ] ];
            if ( current.mesh >= 0 )
                nodes.push_back( open[ o ] );
            for ( size_t c=0; c<current.children.size(); ++c )
                open.push_back( current.children[ c ] );
        }
    }

    /** Sets the boolean extras attribute on every node of the subtree that holds a mesh */
    void MarkMeshNodes( UInt32 root, const char* attribute )
    {GUCEF_TRACE;

        GUCEF::vector< UInt32 > nodes;
        CollectMeshNodes( root, nodes );
        for ( size_t n=0; n<nodes.size(); ++n )
            m_scene->m_nodes[ nodes[ n ] ].extras.SetAttribute( attribute, true );
    }

    /**
     *  The embedded form of a static mesh component (pack rule levelMeshes embedded): a clone of the mesh template of the scene below the
     *  node of the component, with the meshes, materials and simple colliders of the mesh asset in this scene. The material overrides of
     *  the component become overrides of the level prefab on every node of the clone that holds a mesh. False when the mesh cannot be
     *  embedded (the report says why): the node then refers to the mesh asset
     */
    bool PlaceEmbeddedMesh( const CORE::CString& meshPath, const CORE::CString::StringVector& overrides, UInt32 node, UInt32& cloneRoot )
    {GUCEF_TRACE;

        CORE::CString prefabName;
        const Int32 templateRoot = m_cache.GetEmbeddedMeshPrefab( meshPath, prefabName );
        if ( templateRoot < 0 || !m_cache.Place( (UInt32) templateRoot, node, cloneRoot ) )
        {
            ++m_notEmbedded;
            return false;
        }
        ++m_embeddedPlaced;
        SetString( m_scene->m_nodes[ cloneRoot ].extras, "embeddedMesh", prefabName );
        if ( !overrides.empty() )
        {
            CORE::CString::StringVector names;
            MaterialNamesOf( meshPath, true, overrides, names );
            GUCEF::vector< UInt32 > meshNodes;
            CollectMeshNodes( cloneRoot, meshNodes );
            for ( size_t n=0; n<meshNodes.size(); ++n )
            {
                ASSETCONVERTER::CAssetPrefabInstance instance;
                instance.node = meshNodes[ n ];
                instance.overrides.SetValuesOfChildByName( "materials", names );
                m_scene->m_prefabs[ (size_t) m_prefab ].instances.push_back( instance );
            }
        }
        return true;
    }

    void PlaceStaticMesh( SLevelState& state, const CUnrealObjectProperties& props, UInt32 node )
    {GUCEF_TRACE;

        const CORE::CString meshPath = props.GetString( "StaticMesh" );
        if ( meshPath.IsNULLOrEmpty() || "None" == meshPath )
            return;
        ++state.counts.meshComponents;

        CORE::CString vfsPath;
        const bool resolved = ResolveMesh( meshPath, vfsPath );
        CORE::CDataNode& extras = m_scene->m_nodes[ node ].extras;
        SetString( extras, "staticMesh", meshPath );
        if ( !props.GetBool( "bReceivesDecals", true ) )
            extras.SetAttribute( "receivesDecals", false );
        const CORE::CString::StringVector overrides = OverrideMaterialsOf( props );
        UInt32 embeddedRoot = 0;
        const bool embedded = resolved && m_embedMeshes && PlaceEmbeddedMesh( meshPath, overrides, node, embeddedRoot );
        if ( resolved && !embedded )
            m_scene->m_nodes[ node ].prefabInstance = vfsPath;
        state.counts.meshes.insert( resolved ? vfsPath : meshPath );
        if ( resolved )
        {
            MarkSkyMesh( meshPath, props, node );
            if ( embedded && m_scene->m_nodes[ node ].extras.IsAttribute( "skyMesh" ) )
                MarkMeshNodes( embeddedRoot, "skyMesh" );
        }
        if ( embedded || overrides.empty() )
            return;
        CORE::CString::StringVector names;
        MaterialNamesOf( meshPath, resolved, overrides, names );
        ASSETCONVERTER::CAssetPrefabInstance instance;
        instance.node = node;
        instance.sourcePrefab = resolved ? vfsPath : meshPath;
        instance.overrides.SetValuesOfChildByName( "materials", names );
        m_scene->m_prefabs[ (size_t) m_prefab ].instances.push_back( instance );
    }

    void AddInstanceBatch( SLevelState& state, const CUnrealLevel::SComponent& component, const CUnrealObjectProperties& props, UInt32 node )
    {GUCEF_TRACE;

        const GUCEF::vector< CUnrealPackage* >& packages = state.world->reader->GetPackages();
        if ( component.exportIndex < 0 || component.packageSlot < 0 || (size_t) component.packageSlot >= packages.size() )
        {
            ++m_unreadInstances;
            return;
        }
        CUnrealInstancedMeshReader::TInstanceVector instances;
        bool hasData = false;
        UInt32 customDataFloats = 0;
        CORE::CString error;
        if ( !CUnrealInstancedMeshReader::Read( *packages[ (size_t) component.packageSlot ], (UInt32) component.exportIndex, instances, hasData, customDataFloats, error ) )
        {
            ++m_unreadInstances;
            if ( m_reportedErrors.insert( error ).second )
                m_report->AddWarning( SourceName, component.name, "The instances cannot be read: " + error );
            return;
        }
        CORE::CDataNode& extras = m_scene->m_nodes[ node ].extras;
        if ( !hasData )
        {
            extras.SetAttribute( "instancesFromArchetype", true );
            CountSkip( m_withoutInstanceData, component.className, "the component holds no instance data: its instances are those of its Blueprint template" );
            return;
        }

        const CORE::CString meshPath = props.GetString( "StaticMesh" );
        CORE::CString vfsPath;
        bool resolved = false;
        if ( !meshPath.IsNULLOrEmpty() && "None" != meshPath )
        {
            resolved = ResolveMesh( meshPath, vfsPath );
            SetString( extras, "staticMesh", meshPath );
            state.counts.meshes.insert( resolved ? vfsPath : meshPath );
        }

        GUCEF::vector< Float32 > transforms;
        ToTransforms( instances, transforms );
        AddBatch( state, component.name, component.className, props, node, meshPath, vfsPath, resolved, transforms, customDataFloats );
    }

    /** The ten floats per instance of the instances read from a component */
    static void ToTransforms( const CUnrealInstancedMeshReader::TInstanceVector& instances, GUCEF::vector< Float32 >& transforms )
    {GUCEF_TRACE;

        transforms.clear();
        transforms.reserve( instances.size() * ASSETCONVERTER::CAssetInstanceBatch::FloatsPerInstance );
        for ( size_t i=0; i<instances.size(); ++i )
        {
            const CUnrealInstancedMeshReader::SInstance& source = instances[ i ];
            for ( UInt32 a=0; a<3; ++a )
                transforms.push_back( (Float32) source.translation[ a ] );
            for ( UInt32 a=0; a<4; ++a )
                transforms.push_back( (Float32) source.rotation[ a ] );
            for ( UInt32 a=0; a<3; ++a )
                transforms.push_back( (Float32) source.scale[ a ] );
        }
    }

    /** Makes the batch of an instanced component; 'transforms' are swapped into it */
    void AddBatch( SLevelState& state, const CORE::CString& name, const CORE::CString& className, const CUnrealObjectProperties& props, UInt32 node, const CORE::CString& meshPath, const CORE::CString& vfsPath, bool resolved, GUCEF::vector< Float32 >& transforms, UInt32 customDataFloats )
    {GUCEF_TRACE;

        ASSETCONVERTER::CAssetInstanceBatch batch;
        batch.name = name;
        batch.node = node;
        batch.source = vfsPath;
        if ( m_embedMeshes && resolved )
        {
            CORE::CString prefabName;
            if ( m_cache.GetEmbeddedMeshPrefab( meshPath, prefabName ) >= 0 )
            {
                batch.prefab = prefabName;
                ++m_embeddedBatches;
            }
            else
                ++m_notEmbedded;
        }
        MaterialNamesOf( meshPath, resolved, OverrideMaterialsOf( props ), batch.overrideMaterials );
        batch.cullStart = (Float32) props.GetDouble( "InstanceStartCullDistance", 0.0 );
        batch.cullEnd = (Float32) props.GetDouble( "InstanceEndCullDistance", 0.0 );
        batch.castShadows = props.GetBool( "CastShadow", true );
        batch.transforms.swap( transforms );
        SetString( batch.extras, "component", className );
        if ( customDataFloats > 0 )
            batch.extras.SetAttribute( "customDataFloats", customDataFloats );
        state.counts.instances += batch.GetInstanceCount();
        ++state.counts.batches;
        m_scene->m_instanceBatches.push_back( batch );
    }

    private:

    const CUnrealObjectPathResolver* m_resolver;
    CIUnrealOodleProvider* m_provider;
    CORE::CString m_textureFolder;
    ASSETCONVERTER::CAssetScene* m_scene;
    ASSETCONVERTER::CConversionReport* m_report;
    CUnrealSceneAssetCache m_cache;
    CUnrealExportPropertyCache m_properties;    /**< the properties of foliage types and components */
    UInt32 m_landscapeActors;
    CUnrealLandscapeConverter::TTerrainLinkVector m_terrainLinks;     /**< the terrains of all placements with their virtual textures, for the world height volumes */
    UInt32 m_foliageActors;
    UInt32 m_foliageBatches;
    UInt32 m_proceduralVolumes;
    UInt32 m_proceduralComponents;
    Int32 m_prefab;
    TWorldMap m_worlds;
    TPathMap m_meshPaths;
    CORE::CString::StringVector m_chain;
    CORE::CString m_levelName;
    TSkipMap m_skippedActors;
    TSkipMap m_skippedComponents;
    TSkipMap m_withoutInstanceData;
    TSkipMap m_withoutBlueprintInstances;
    UInt32 m_constructionScriptComponents;
    UInt32 m_addedComponents;
    GUCEF::map< CORE::CString, UInt32 > m_unresolvedMeshes;
    GUCEF::map< CORE::CString, UInt32 > m_failedWorlds;
    GUCEF::set< CORE::CString > m_reportedErrors;
    UInt32 m_editorOnlyActors;
    UInt32 m_absoluteTransforms;
    UInt32 m_skyMeshes;                          /**< the static mesh components marked as sky mesh */
    bool m_embedMeshes;                          /**< the pack rule levelMeshes is "embedded": the meshes of the level are in its scene */
    UInt32 m_embeddedPlaced;                     /**< the static mesh components that got an embedded mesh */
    UInt32 m_embeddedBatches;                    /**< the instance batches that name an embedded mesh template */
    UInt32 m_notEmbedded;                        /**< the meshes that stay references although the level is embedded: not in the pack or cannot be converted */
    UInt32 m_socketAttachments;
    UInt32 m_unattached;
    UInt32 m_cycles;
    UInt32 m_tooDeep;
    UInt32 m_extraOverrides;
    UInt32 m_packedLevelActors;
    UInt32 m_unreadInstances;
    CORE::CDataNode m_lightCounts;
    GUCEF::map< CORE::CString, UInt32 > m_notes;                /**< what was approximated, with the number of times */
    GUCEF::map< CORE::CString, UInt32 > m_unconvertedParticles;
    GUCEF::map< CORE::CString, UInt32 > m_unplacedSkeletal;
    GUCEF::map< CORE::CString, UInt32 > m_unconvertedSounds;
    GUCEF::set< CORE::CString > m_relations;
    GUCEF::map< CORE::CString, UInt32 > m_volumes;
    UInt32 m_boxedVolumes;
    UInt32 m_unboxedVolumes;
    typedef GUCEF::map< CORE::CString, ASSETCONVERTER::CAssetSocket::TSocketVector > TSocketMap;
    TSocketMap m_staticSockets;                                 /**< the sockets of the static meshes that components attach to, by mesh path */
    UInt32 m_socketPlaced;
    UInt32 m_socketBones;
    GUCEF::map< CORE::CString, UInt32 > m_notConverted;         /**< the post process settings that nothing applies, with the number of times */
    CORE::CString m_skySphereSun;                               /**< the directional light actor that the sky sphere names */
    UInt32 m_skySpheres;
    UInt32 m_decals;
    UInt32 m_windSources;
    UInt32 m_windDefaulted;     /**< wind sources of which a stored value is missing and the class default of the engine is used */
    UInt32 m_splineComponents;
    UInt32 m_splineWithoutMesh;
    UInt32 m_landscapeSplineMeshes;
    UInt32 m_unresolvedSplineMeshes;
    UInt32 m_splineBodySetups;
    CUnrealLevelSequenceBinder m_binder;
    GUCEF::vector< SPendingSequence > m_pendingSequences;
    UInt32 m_sequences;
    UInt32 m_sequencesBound;
    UInt32 m_sequencesUnbound;
    bool m_ue5;
    Int32 m_ue4;
};

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CUnrealLevelConverter::AddToScene( CUnrealPackage& worldPackage, UInt32 worldExport, const CUnrealObjectPathResolver& resolver, CIUnrealOodleProvider* provider, const CORE::CString& textureFolder, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, UInt32& rootNode )
{GUCEF_TRACE;

    rootNode = 0;
    const bool emptyScene = scene.m_nodes.empty();
    CLevelBuilder builder( resolver, provider, textureFolder, scene, report );
    const Int32 node = builder.AddTopLevel( worldPackage, worldExport );
    if ( node < 0 )
        return false;
    builder.ConvertSequences();
    builder.Finish();
    if ( emptyScene )
        scene.m_coordinateSystem = CUnrealStaticMeshConverter::GetCoordinateSystem();
    rootNode = (UInt32) node;
    return true;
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
