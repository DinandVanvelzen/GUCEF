/*
 *  assetpluginUNREAL: Puts a LevelSequence into the scene as node animation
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELSEQUENCECONVERTER_H
#include "assetpluginUNREAL_CUnrealLevelSequenceConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELSEQUENCECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELSEQUENCECONVERTER_H ? */

#include <math.h>

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#include "assetpluginUNREAL_CUnrealExportPropertyCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELSEQUENCEBINDER_H
#include "assetpluginUNREAL_CUnrealLevelSequenceBinder.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELSEQUENCEBINDER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELSEQUENCEBINDER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCAMERACONVERTER_H
#include "assetpluginUNREAL_CUnrealCameraConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCAMERACONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCAMERACONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSCENEASSETCACHE_H
#include "assetpluginUNREAL_CUnrealSceneAssetCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSCENEASSETCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSCENEASSETCACHE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENEREADER_H
#include "assetpluginUNREAL_CUnrealMovieSceneReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCOLLISIONCONVERTER_H
#include "assetpluginUNREAL_CUnrealCollisionConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCOLLISIONCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCOLLISIONCONVERTER_H ? */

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

static const char* const SourceName = "unreal";

/** The frames of one sampling are limited by the memory only; more than this many are refused as not being an animation */
static const Float64 MaxFrames = 1.0e7;

static const char* const TransformChannelNames[ 9 ] = { "Translation.0", "Translation.1", "Translation.2", "Rotation.0", "Rotation.1", "Rotation.2", "Scale.0", "Scale.1", "Scale.2" };

/** A section with its range in ticks of the movie scene, open sides closed */
struct SRangedSection
{
    const CUnrealMovieScene::SSection* section;
    Int64 start;
    Int64 end;

    SRangedSection( void ) : section( GUCEF_NULL ), start( 0 ), end( 0 ) {}
};

typedef GUCEF::vector< SRangedSection > TRangedSectionVector;

/*-------------------------------------------------------------------------*/

static void
SetString( CORE::CDataNode& node, const char* name, const CORE::CString& value )
{GUCEF_TRACE;

    node.SetAttribute( CORE::CString( name ), CORE::CVariant( value ) );
}

/*-------------------------------------------------------------------------*/

static void
SetNumber( CORE::CDataNode& node, const char* name, Float64 value )
{GUCEF_TRACE;

    node.SetAttribute( CORE::CString( name ), CORE::CVariant( value ) );
}

/*-------------------------------------------------------------------------*/

/** The name of the object in an object path: the text behind the first dot, the whole text when there is no dot */
static CORE::CString
ObjectNameOf( const CORE::CString& objectPath )
{GUCEF_TRACE;

    const Int32 dot = objectPath.HasChar( '.' );
    return dot >= 0 ? objectPath.SubstrFromRange( (UInt32) dot + 1, objectPath.Length() ) : objectPath;
}

/*-------------------------------------------------------------------------*/

/** Takes the node out of the list of root nodes and hangs it below the parent */
static void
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

/** Reads the static mesh of the object path from the pack and puts it below the node */
static bool
PlaceStaticMesh( const CORE::CString& meshObjectPath, UInt32 parentNode, const CUnrealObjectPathResolver& resolver, CIUnrealOodleProvider* provider, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    CORE::CString vfsPath;
    if ( !resolver.ResolveReference( meshObjectPath, ASSETCONVERTER::CAssetReference::KindUsesMesh, vfsPath, true ) )
    {
        report.AddWarning( SourceName, meshObjectPath, "The static mesh " + meshObjectPath + " is not in the pack: the component keeps its node without a mesh" );
        return false;
    }
    CUnrealPackage meshPackage;
    if ( !meshPackage.Open( vfsPath ) )
    {
        report.AddWarning( SourceName, meshObjectPath, "The package of the static mesh " + meshObjectPath + " cannot be opened: " + meshPackage.GetError() );
        return false;
    }
    scene.AddDependency( vfsPath );

    Int32 meshExport = meshPackage.FindExport( ObjectNameOf( meshObjectPath ) );
    if ( meshExport < 0 || "StaticMesh" != meshPackage.GetClassName( meshPackage.GetExports()[ (size_t) meshExport ] ) )
    {
        meshExport = -1;
        for ( size_t e=0; e<meshPackage.GetExports().size() && meshExport < 0; ++e )
            if ( "StaticMesh" == meshPackage.GetClassName( meshPackage.GetExports()[ e ] ) )
                meshExport = (Int32) e;
    }
    if ( meshExport < 0 )
    {
        report.AddWarning( SourceName, meshObjectPath, "The package of " + meshObjectPath + " holds no StaticMesh" );
        return false;
    }

    CUnrealStaticMesh mesh;
    CUnrealStaticMeshReader reader;
    if ( !reader.Read( meshPackage, (UInt32) meshExport, provider, &report, mesh ) )
    {
        if ( reader.IsProviderMissing() || reader.IsWithoutGeometry() )
            report.AddSkipped( SourceName, meshObjectPath, "Class StaticMesh: " + reader.GetError() );
        else
            report.AddError( SourceName, meshObjectPath, reader.GetError() );
        return false;
    }
    for ( size_t n=0; n<reader.GetNotes().size(); ++n )
        report.AddInfo( SourceName, meshObjectPath, reader.GetNotes()[ n ] );

    GUCEF::vector< Int32 > slotMaterials;
    CUnrealMaterialImporter::AddMaterialsOfSlots( meshPackage, mesh.materialSlots, resolver, scene, report, slotMaterials );
    UInt32 meshRoot = 0;
    if ( !CUnrealStaticMeshConverter::AddToScene( mesh, slotMaterials, scene, report, meshRoot ) )
        return false;
    CUnrealCollisionConverter::AddStaticMeshColliders( meshPackage, (UInt32) meshExport, meshRoot, resolver, scene, report );
    Reparent( scene, meshRoot, parentNode );
    return true;
}

/*-------------------------------------------------------------------------*/

/**
 *  The components of the object template of a spawnable: a child node per static mesh component with its mesh, the camera components as
 *  extras of the node of the binding. The classes of the other components are named in the report.
 */
static void
AddTemplateComponents( CUnrealPackage& package, Int32 templateExport, UInt32 bindingNode, const CUnrealObjectPathResolver& resolver, CIUnrealOodleProvider* provider, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, GUCEF::map< CORE::CString, UInt32 >* componentNodes = GUCEF_NULL )
{GUCEF_TRACE;

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    SetString( scene.m_nodes[ bindingNode ].extras, "unrealClass", package.GetClassName( exports[ (size_t) templateExport ] ) );

    CUnrealExportPropertyCache cache;
    CORE::CString others;
    for ( size_t e=0; e<exports.size(); ++e )
    {
        if ( !exports[ e ].outerIndex.IsExport() || (Int32) exports[ e ].outerIndex.ToExportIndex() != templateExport )
            continue;
        const CORE::CString className = package.GetClassName( exports[ e ] );
        const CORE::CDataNode* node = cache.Get( package, (Int32) e );
        if ( GUCEF_NULL == node )
            continue;
        const CUnrealObjectProperties props( *node );

        if ( className.HasSubstr( "StaticMeshComponent" ) >= 0 )
        {
            const UInt32 componentNode = scene.AddNode( exports[ e ].objectName, (Int32) bindingNode );
            const Float64 zero[ 3 ] = { 0.0, 0.0, 0.0 };
            const Float64 one[ 3 ] = { 1.0, 1.0, 1.0 };
            Float64 translation[ 3 ];
            Float64 scale[ 3 ];
            Float64 rotation[ 4 ];
            CUnrealTransformMath::ReadVector( props, "RelativeLocation", translation, zero );
            CUnrealTransformMath::ReadVector( props, "RelativeScale3D", scale, one );
            CUnrealTransformMath::ReadRotatorAsQuat( props, "RelativeRotation", rotation );
            CUnrealTransformMath::SetNodeTransform( scene.m_nodes[ componentNode ], translation, rotation, scale );
            SetString( scene.m_nodes[ componentNode ].extras, "unrealClass", className );
            const CORE::CString meshPath = props.GetString( "StaticMesh" );
            if ( GUCEF_NULL != componentNodes )
                (*componentNodes)[ exports[ e ].objectName ] = componentNode;
            if ( meshPath.IsNULLOrEmpty() )
                report.AddInfo( SourceName, exports[ e ].objectName, "The static mesh component names no mesh" );
            else
                PlaceStaticMesh( meshPath, componentNode, resolver, provider, scene, report );
        }
        else
        if ( GUCEF_NULL != componentNodes && CUnrealCameraConverter::IsCameraComponentClass( className ) )
        {
            // in a level the camera is a camera of the scene on a node of its own
            const UInt32 componentNode = scene.AddNode( exports[ e ].objectName, (Int32) bindingNode );
            const Float64 zero[ 3 ] = { 0.0, 0.0, 0.0 };
            const Float64 one[ 3 ] = { 1.0, 1.0, 1.0 };
            Float64 translation[ 3 ];
            Float64 scale[ 3 ];
            Float64 rotation[ 4 ];
            CUnrealTransformMath::ReadVector( props, "RelativeLocation", translation, zero );
            CUnrealTransformMath::ReadVector( props, "RelativeScale3D", scale, one );
            CUnrealTransformMath::ReadRotatorAsQuat( props, "RelativeRotation", rotation );
            CUnrealTransformMath::SetNodeTransform( scene.m_nodes[ componentNode ], translation, rotation, scale );
            SetString( scene.m_nodes[ componentNode ].extras, "unrealClass", className );
            CUnrealCameraConverter::AddCamera( props, className, package.GetVersions().GetUe5Version() > 0, package.GetVersions().GetUe4Version(), componentNode, scene );
            (*componentNodes)[ exports[ e ].objectName ] = componentNode;
        }
        else
        if ( className.HasSubstr( "CameraComponent" ) >= 0 )
        {
            CORE::CDataNode* camera = scene.m_nodes[ bindingNode ].extras.FindOrAddChild( "camera" );
            SetString( *camera, "unrealClass", className );
            static const char* const settings[] = { "FieldOfView", "CurrentFocalLength", "CurrentAperture", "AspectRatio", "OrthoWidth" };
            for ( UInt32 i=0; i<5; ++i )
                if ( props.Has( settings[ i ] ) )
                    SetNumber( *camera, settings[ i ], props.GetDouble( settings[ i ], 0.0 ) );
        }
        else
            others += ( others.IsNULLOrEmpty() ? "" : ", " ) + className;
    }
    if ( !others.IsNULLOrEmpty() )
        report.AddInfo( SourceName, exports[ (size_t) templateExport ].objectName, "Components of the object template that are not converted: " + others );
}

/*-------------------------------------------------------------------------*/

/** The ranges of the sections in ticks of the movie scene: an open side takes the playback range, or the keys when the playback range is empty */
static void
RangeSections( const CUnrealMovieScene& movieScene, const CUnrealMovieScene::TSectionVector& sections, TRangedSectionVector& out )
{GUCEF_TRACE;

    const Float64 sceneTicks = (Float64) movieScene.tickNumerator / (Float64) movieScene.tickDenominator;
    for ( size_t s=0; s<sections.size(); ++s )
    {
        const CUnrealMovieScene::SSection& section = sections[ s ];
        SRangedSection ranged;
        ranged.section = &section;
        ranged.start = section.rangeStart;
        ranged.end = section.rangeEnd;

        if ( section.rangeStartOpen || section.rangeEndOpen )
        {
            // the extent of the keys in ticks of the movie scene
            bool keyed = false;
            Int64 first = 0, last = 0;
            for ( GUCEF::map< CORE::CString, CUnrealMovieSceneChannel >::const_iterator c = section.channels.begin(); c != section.channels.end(); ++c )
            {
                const CUnrealMovieSceneChannel& channel = (*c).second;
                if ( channel.times.empty() )
                    continue;
                const Int64 lo = (Int64) floor( channel.TickToSeconds( channel.times.front() ) * sceneTicks + 0.5 );
                const Int64 hi = (Int64) floor( channel.TickToSeconds( channel.times.back() ) * sceneTicks + 0.5 );
                if ( !keyed || lo < first ) first = lo;
                if ( !keyed || hi > last ) last = hi;
                keyed = true;
            }
            const bool playbackEmpty = movieScene.playbackEnd <= movieScene.playbackStart;
            if ( section.rangeStartOpen )
                ranged.start = playbackEmpty && keyed ? first : movieScene.playbackStart;
            if ( section.rangeEndOpen )
                ranged.end = playbackEmpty && keyed ? last : movieScene.playbackEnd;
        }
        if ( ranged.end < ranged.start )
            ranged.end = ranged.start;

        // in order of start; sections that start together keep their order
        size_t at = out.size();
        out.push_back( ranged );
        while ( at > 0 && out[ at - 1 ].start > out[ at ].start )
        {
            const SRangedSection swap = out[ at ];
            out[ at ] = out[ at - 1 ];
            out[ at - 1 ] = swap;
            --at;
        }
    }
}

/*-------------------------------------------------------------------------*/

/** The value of a channel of the sections at a tick of the movie scene: the last section that started holds its edge values outside its range */
static Float64
SampleTransformChannel( const TRangedSectionVector& sections, const CORE::CString& name, Float64 tick, Float64 sceneTicks, Float64 defaultValue )
{GUCEF_TRACE;

    size_t pick = 0;
    for ( size_t s=0; s<sections.size(); ++s )
        if ( (Float64) sections[ s ].start <= tick )
            pick = s;
    const SRangedSection& ranged = sections[ pick ];
    GUCEF::map< CORE::CString, CUnrealMovieSceneChannel >::const_iterator found = ranged.section->channels.find( name );
    if ( found == ranged.section->channels.end() )
        return defaultValue;
    const CUnrealMovieSceneChannel& channel = (*found).second;
    if ( channel.times.empty() && !channel.hasDefaultValue )
        return defaultValue;
    Float64 clamped = tick;
    if ( clamped < (Float64) ranged.start ) clamped = (Float64) ranged.start;
    if ( clamped > (Float64) ranged.end ) clamped = (Float64) ranged.end;
    const Float64 perSecond = (Float64) channel.tickNumerator / (Float64) channel.tickDenominator;
    return channel.Evaluate( (Int64) floor( clamped / sceneTicks * perSecond + 0.5 ) );
}

/*-------------------------------------------------------------------------*/

/**
 *  Samples the transform tracks of a binding at the display rate over the union of their sections and adds the channels to the animation.
 *  Returns false when there was nothing to sample or the sampling was refused (reported).
 */
static bool
SampleTransforms( const CUnrealMovieScene& movieScene, const CUnrealMovieScene::SBinding& binding, UInt32 node, ASSETCONVERTER::CAssetAnimation& animation, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    TRangedSectionVector sections;
    for ( size_t t=0; t<binding.tracks.size(); ++t )
        if ( binding.tracks[ t ].className.HasSubstr( "3DTransformTrack" ) >= 0 )
            RangeSections( movieScene, binding.tracks[ t ].sections, sections );
    if ( sections.empty() )
        return false;

    bool present[ 9 ];
    bool anyPresent = false;
    bool stepped = false;
    bool weighted = false;
    for ( UInt32 c=0; c<9; ++c )
    {
        present[ c ] = false;
        for ( size_t s=0; s<sections.size(); ++s )
        {
            GUCEF::map< CORE::CString, CUnrealMovieSceneChannel >::const_iterator found = sections[ s ].section->channels.find( TransformChannelNames[ c ] );
            if ( found == sections[ s ].section->channels.end() )
                continue;
            const CUnrealMovieSceneChannel& channel = (*found).second;
            if ( !channel.times.empty() || channel.hasDefaultValue )
                present[ c ] = true;
            weighted = weighted || channel.HasWeightedTangents();
            for ( size_t k=0; k<channel.values.size(); ++k )
                stepped = stepped || 1 == channel.values[ k ].interpMode;
        }
        anyPresent = anyPresent || present[ c ];
    }
    if ( !anyPresent )
        return false;

    Int64 start = sections[ 0 ].start;
    Int64 end = sections[ 0 ].end;
    for ( size_t s=1; s<sections.size(); ++s )
    {
        if ( sections[ s ].start < start ) start = sections[ s ].start;
        if ( sections[ s ].end > end ) end = sections[ s ].end;
    }

    const Float64 sceneTicks = (Float64) movieScene.tickNumerator / (Float64) movieScene.tickDenominator;
    const Float64 framesPerSecond = (Float64) movieScene.displayNumerator / (Float64) movieScene.displayDenominator;
    const Float64 frameTicks = sceneTicks / framesPerSecond;
    const Float64 frames = floor( (Float64) ( end - start ) / frameTicks + 1.0e-6 );
    if ( frames > MaxFrames )
    {
        report.AddSkipped( SourceName, binding.name, "The transform animation spans " + CORE::DoubleToString( frames ) + " frames, which is not a valid animation" );
        return false;
    }

    GUCEF::vector< Float64 > ticks;
    for ( Int64 f=0; f<=(Int64) frames; ++f )
        ticks.push_back( (Float64) start + (Float64) f * frameTicks );
    if ( ticks.back() < (Float64) end - 0.5 )
        ticks.push_back( (Float64) end );

    ASSETCONVERTER::CAssetAnimationChannel translation, rotation, scale;
    translation.targetNode = rotation.targetNode = scale.targetNode = node;
    translation.path = ASSETCONVERTER::ANIMATIONPATH_TRANSLATION;
    rotation.path = ASSETCONVERTER::ANIMATIONPATH_ROTATION;
    scale.path = ASSETCONVERTER::ANIMATIONPATH_SCALE;
    translation.interpolation = rotation.interpolation = scale.interpolation = ASSETCONVERTER::ANIMATIONINTERPOLATION_LINEAR;

    const bool hasTranslation = present[ 0 ] || present[ 1 ] || present[ 2 ];
    const bool hasRotation = present[ 3 ] || present[ 4 ] || present[ 5 ];
    const bool hasScale = present[ 6 ] || present[ 7 ] || present[ 8 ];
    Float64 previous[ 4 ] = { 0.0, 0.0, 0.0, 1.0 };

    // axes that no section keys keep the value of the node
    const Float64 axisDefaults[ 9 ] = { scene.m_nodes[ node ].transform.position.x, scene.m_nodes[ node ].transform.position.y, scene.m_nodes[ node ].transform.position.z, 0.0, 0.0, 0.0,
                                        scene.m_nodes[ node ].transform.scale.x, scene.m_nodes[ node ].transform.scale.y, scene.m_nodes[ node ].transform.scale.z };
    for ( size_t k=0; k<ticks.size(); ++k )
    {
        const Float64 seconds = ticks[ k ] / sceneTicks;
        Float64 v[ 9 ];
        for ( UInt32 c=0; c<9; ++c )
            v[ c ] = present[ c ] ? SampleTransformChannel( sections, TransformChannelNames[ c ], ticks[ k ], sceneTicks, axisDefaults[ c ] ) : axisDefaults[ c ];
        if ( hasTranslation )
        {
            translation.times.push_back( (Float32) seconds );
            for ( UInt32 a=0; a<3; ++a )
                translation.values.push_back( (Float32) v[ a ] );
        }
        if ( hasRotation )
        {
            // the rotation channels are roll, pitch, yaw; neighbouring keys take the same hemisphere so that they interpolate the short way
            Float64 quat[ 4 ];
            CUnrealTransformMath::RotatorToQuat( v[ 4 ], v[ 5 ], v[ 3 ], quat );
            if ( k > 0 && quat[ 0 ] * previous[ 0 ] + quat[ 1 ] * previous[ 1 ] + quat[ 2 ] * previous[ 2 ] + quat[ 3 ] * previous[ 3 ] < 0.0 )
                for ( UInt32 q=0; q<4; ++q )
                    quat[ q ] = -quat[ q ];
            for ( UInt32 q=0; q<4; ++q )
            {
                previous[ q ] = quat[ q ];
                rotation.values.push_back( (Float32) quat[ q ] );
            }
            rotation.times.push_back( (Float32) seconds );
        }
        if ( hasScale )
        {
            scale.times.push_back( (Float32) seconds );
            for ( UInt32 a=0; a<3; ++a )
                scale.values.push_back( (Float32) v[ 6 + a ] );
        }
    }

    // the node stands at the first key
    Float64 rest[ 3 ] = { axisDefaults[ 0 ], axisDefaults[ 1 ], axisDefaults[ 2 ] };
    Float64 restScale[ 3 ] = { axisDefaults[ 6 ], axisDefaults[ 7 ], axisDefaults[ 8 ] };
    Float64 restQuat[ 4 ] = { scene.m_nodes[ node ].transform.rotation.x, scene.m_nodes[ node ].transform.rotation.y, scene.m_nodes[ node ].transform.rotation.z, scene.m_nodes[ node ].transform.rotation.w };
    for ( UInt32 a=0; a<3; ++a )
    {
        if ( hasTranslation ) rest[ a ] = translation.values[ a ];
        if ( hasScale ) restScale[ a ] = scale.values[ a ];
    }
    if ( hasRotation )
        for ( UInt32 q=0; q<4; ++q )
            restQuat[ q ] = rotation.values[ q ];
    CUnrealTransformMath::SetNodeTransform( scene.m_nodes[ node ], rest, restQuat, restScale );

    if ( hasTranslation ) animation.channels.push_back( translation );
    if ( hasRotation ) animation.channels.push_back( rotation );
    if ( hasScale ) animation.channels.push_back( scale );

    if ( stepped )
        report.AddApproximation( SourceName, binding.name, "Constant (stepped) keys of the transform channels are sampled with linear interpolation at the display rate" );
    if ( weighted )
        report.AddApproximation( SourceName, binding.name, "Weighted tangents of the transform channels are evaluated without their weights" );
    return true;
}

/*-------------------------------------------------------------------------*/

/** Keeps the keys of the float and double property tracks of a binding in the extras "propertyCurves" of its node */
static UInt32
AddPropertyCurves( const CUnrealMovieScene& movieScene, const CUnrealMovieScene::SBinding& binding, UInt32 node, ASSETCONVERTER::CAssetScene& scene )
{GUCEF_TRACE;

    static const char* const interpolations[] = { "linear", "constant", "cubic", "none" };
    UInt32 curves = 0;
    const Float64 sceneTicks = (Float64) movieScene.tickNumerator / (Float64) movieScene.tickDenominator;
    for ( size_t t=0; t<binding.tracks.size(); ++t )
    {
        const CUnrealMovieScene::STrack& track = binding.tracks[ t ];
        if ( track.propertyName.IsNULLOrEmpty() || ( track.className.HasSubstr( "FloatTrack" ) < 0 && track.className.HasSubstr( "DoubleTrack" ) < 0 ) )
            continue;
        TRangedSectionVector sections;
        RangeSections( movieScene, track.sections, sections );
        CORE::CDataNode* curve = GUCEF_NULL;
        for ( size_t s=0; s<sections.size(); ++s )
        {
            GUCEF::map< CORE::CString, CUnrealMovieSceneChannel >::const_iterator found = sections[ s ].section->channels.find( track.propertyName );
            if ( found == sections[ s ].section->channels.end() )
                continue;
            const CUnrealMovieSceneChannel& channel = (*found).second;
            if ( GUCEF_NULL == curve )
                curve = scene.m_nodes[ node ].extras.FindOrAddChild( "propertyCurves" )->FindOrAddChild( track.propertyName );
            if ( channel.times.empty() )
            {
                if ( channel.hasDefaultValue )
                {
                    CORE::CDataNode* key = curve->AddChild( "key" );
                    SetNumber( *key, "time", (Float64) sections[ s ].start / sceneTicks );
                    SetNumber( *key, "value", channel.defaultValue );
                    SetString( *key, "interpolation", "constant" );
                }
                continue;
            }
            for ( size_t k=0; k<channel.times.size() && k<channel.values.size(); ++k )
            {
                CORE::CDataNode* key = curve->AddChild( "key" );
                SetNumber( *key, "time", channel.TickToSeconds( channel.times[ k ] ) );
                SetNumber( *key, "value", channel.values[ k ].value );
                SetString( *key, "interpolation", channel.values[ k ].interpMode < 4 ? interpolations[ channel.values[ k ].interpMode ] : "linear" );
            }
        }
        if ( GUCEF_NULL != curve )
            ++curves;
    }
    return curves;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      LEVEL SEQUENCES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The sequences that are being converted (depth limit and cycle check) and the counters of the whole conversion */
struct SLevelSequenceContext
{
    const CUnrealObjectPathResolver* resolver;
    CIUnrealSequenceBinder* binder;
    ASSETCONVERTER::CAssetScene* scene;
    ASSETCONVERTER::CConversionReport* report;
    CIUnrealOodleProvider* provider;
    CUnrealSceneAssetCache* cache;
    GUCEF::vector< CORE::CString > chain;
    GUCEF::map< CORE::CString, UInt32 > reportedClasses;

    SLevelSequenceContext( void ) : resolver( GUCEF_NULL ), binder( GUCEF_NULL ), scene( GUCEF_NULL ), report( GUCEF_NULL ), provider( GUCEF_NULL ), cache( GUCEF_NULL ), chain(), reportedClasses() {}
};

/** The sequence with a seconds of the section ranges: the sections in seconds */
static Float32
TickSeconds( const CUnrealMovieScene& movieScene, Int64 tick )
{GUCEF_TRACE;

    return (Float32) ( (Float64) tick * (Float64) movieScene.tickDenominator / (Float64) movieScene.tickNumerator );
}

/*-------------------------------------------------------------------------*/

/** The camera node of a bound node: the node itself when it holds a camera, else the first camera below it */
static Int32
FindCameraNode( const ASSETCONVERTER::CAssetScene& scene, UInt32 node )
{GUCEF_TRACE;

    GUCEF::vector< UInt32 > open;
    open.push_back( node );
    for ( size_t o=0; o<open.size() && o<100000; ++o )
    {
        if ( open[ o ] >= scene.m_nodes.size() )
            continue;
        if ( scene.m_nodes[ open[ o ] ].camera >= 0 )
            return (Int32) open[ o ];
        const ASSETCONVERTER::CAssetNode::TUInt32Vector& children = scene.m_nodes[ open[ o ] ].children;
        for ( size_t c=0; c<children.size(); ++c )
            open.push_back( children[ c ] );
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

/** The keys of a float channel in seconds with the tangents of the channel converted from ticks to seconds; the value is scaled */
static void
AddKeys( const CUnrealMovieScene& movieScene, const CUnrealMovieSceneChannel& channel, Float64 valueScale, ASSETCONVERTER::CAssetSequence::TKeyVector& keys )
{GUCEF_TRACE;

    const Float64 perSecond = (Float64) channel.tickNumerator / (Float64) channel.tickDenominator;
    (void) movieScene;
    for ( size_t k=0; k<channel.times.size() && k<channel.values.size(); ++k )
    {
        ASSETCONVERTER::CAssetSequence::SKey key;
        key.time = (Float32) channel.TickToSeconds( channel.times[ k ] );
        key.value = (Float32) ( channel.values[ k ].value * valueScale );
        key.inTangent = (Float32) ( channel.values[ k ].arriveTangent * perSecond * valueScale );
        key.outTangent = (Float32) ( channel.values[ k ].leaveTangent * perSecond * valueScale );
        // interpolation modes of the engine: 0 linear, 1 constant, 2 cubic
        switch ( channel.values[ k ].interpMode )
        {
            case 1: key.interpolation = (UInt8) ASSETCONVERTER::CAssetSequence::INTERPOLATION_STEP; break;
            case 2: key.interpolation = (UInt8) ASSETCONVERTER::CAssetSequence::INTERPOLATION_CUBIC; break;
            default: key.interpolation = (UInt8) ASSETCONVERTER::CAssetSequence::INTERPOLATION_LINEAR; break;
        }
        keys.push_back( key );
    }
}

/*-------------------------------------------------------------------------*/

/** The keys of the channels of the sections of a track: a channel without keys becomes one key at the start of its section */
static void
CollectKeys( const CUnrealMovieScene& movieScene, const CUnrealMovieScene::STrack& track, const CORE::CString& channelName, Float64 valueScale, ASSETCONVERTER::CAssetSequence::TKeyVector& keys )
{GUCEF_TRACE;

    TRangedSectionVector sections;
    RangeSections( movieScene, track.sections, sections );
    for ( size_t s=0; s<sections.size(); ++s )
    {
        GUCEF::map< CORE::CString, CUnrealMovieSceneChannel >::const_iterator found = sections[ s ].section->channels.find( channelName );
        if ( found == sections[ s ].section->channels.end() )
            continue;
        const CUnrealMovieSceneChannel& channel = (*found).second;
        if ( channel.times.empty() )
        {
            if ( channel.hasDefaultValue )
            {
                ASSETCONVERTER::CAssetSequence::SKey key;
                key.time = TickSeconds( movieScene, sections[ s ].start );
                key.value = (Float32) ( channel.defaultValue * valueScale );
                key.interpolation = (UInt8) ASSETCONVERTER::CAssetSequence::INTERPOLATION_STEP;
                keys.push_back( key );
            }
            continue;
        }
        AddKeys( movieScene, channel, valueScale, keys );
    }
}

/*-------------------------------------------------------------------------*/

/** The horizontal field of view keys that follow from focal length keys: the keys of the focal length, resampled at the display rate when one is cubic */
static void
DeriveFieldOfView( const CUnrealMovieScene& movieScene, const CUnrealMovieScene::STrack& track, Float32 sensorWidth, ASSETCONVERTER::CAssetSequence::TKeyVector& keys )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetSequence::TKeyVector focal;
    CollectKeys( movieScene, track, track.propertyName, 1.0, focal );
    bool cubic = false;
    for ( size_t k=0; k<focal.size(); ++k )
        cubic = cubic || ASSETCONVERTER::CAssetSequence::INTERPOLATION_CUBIC == focal[ k ].interpolation;

    if ( !cubic || focal.size() < 2 )
    {
        for ( size_t k=0; k<focal.size(); ++k )
        {
            ASSETCONVERTER::CAssetSequence::SKey key = focal[ k ];
            key.value = ASSETCONVERTER::CAssetCamera::GetFovFromFocalLength( focal[ k ].value, sensorWidth );
            key.inTangent = key.outTangent = 0.0f;
            keys.push_back( key );
        }
        return;
    }

    // sampled at the display rate: the evaluation of the channels of the sections
    TRangedSectionVector sections;
    RangeSections( movieScene, track.sections, sections );
    const Float64 framesPerSecond = (Float64) movieScene.displayNumerator / (Float64) movieScene.displayDenominator;
    const Float64 first = focal.front().time;
    const Float64 last = focal.back().time;
    for ( Float64 t=first; t<=last + 1.0e-6; t+=1.0 / framesPerSecond )
    {
        Float64 value = focal.front().value;
        for ( size_t s=0; s<sections.size(); ++s )
        {
            GUCEF::map< CORE::CString, CUnrealMovieSceneChannel >::const_iterator found = sections[ s ].section->channels.find( track.propertyName );
            if ( found == sections[ s ].section->channels.end() || (*found).second.times.empty() )
                continue;
            const CUnrealMovieSceneChannel& channel = (*found).second;
            const Float64 perSecond = (Float64) channel.tickNumerator / (Float64) channel.tickDenominator;
            value = channel.Evaluate( (Int64) floor( t * perSecond + 0.5 ) );
            break;
        }
        ASSETCONVERTER::CAssetSequence::SKey key;
        key.time = (Float32) t;
        key.value = ASSETCONVERTER::CAssetCamera::GetFovFromFocalLength( (Float32) value, sensorWidth );
        key.interpolation = (UInt8) ASSETCONVERTER::CAssetSequence::INTERPOLATION_LINEAR;
        keys.push_back( key );
    }
}

/*-------------------------------------------------------------------------*/

/**
 *  The step keys of a bool channel of the sections: 1 for true; the value is inverted for hidden flags (and for an externally inverted section of another bool property; both together cancel). A ranged track (spawn) holds
 *  the value false outside of its sections: a section that starts after the playback range starts adds a false key at the start
 *  of the playback range and a section that ends before the end adds a false key at its end.
 */
static void
CollectBoolKeys( const CUnrealMovieScene& movieScene, const CUnrealMovieScene::STrack& track, bool invertTrack, bool ranged, ASSETCONVERTER::CAssetSequence::TKeyVector& keys )
{GUCEF_TRACE;

    TRangedSectionVector sections;
    RangeSections( movieScene, track.sections, sections );
    for ( size_t s=0; s<sections.size(); ++s )
    {
        const CUnrealMovieScene::SSection& section = *sections[ s ].section;
        // the property receives the inverse of the channel of an externally inverted section: a hidden flag then holds the visibility
        const bool invert = invertTrack != section.boolExternallyInverted;
        if ( ranged && sections[ s ].start > movieScene.playbackStart )
        {
            ASSETCONVERTER::CAssetSequence::SKey off;
            off.time = TickSeconds( movieScene, movieScene.playbackStart );
            off.value = 0.0f;
            off.interpolation = (UInt8) ASSETCONVERTER::CAssetSequence::INTERPOLATION_STEP;
            keys.push_back( off );
        }
        if ( section.boolTimes.empty() )
        {
            if ( section.hasBoolDefault )
            {
                ASSETCONVERTER::CAssetSequence::SKey key;
                key.time = TickSeconds( movieScene, sections[ s ].start );
                key.value = ( section.boolDefault != invert ) ? 1.0f : 0.0f;
                key.interpolation = (UInt8) ASSETCONVERTER::CAssetSequence::INTERPOLATION_STEP;
                keys.push_back( key );
            }
        }
        else
            for ( size_t k=0; k<section.boolTimes.size() && k<section.boolValues.size(); ++k )
            {
                ASSETCONVERTER::CAssetSequence::SKey key;
                key.time = TickSeconds( movieScene, section.boolTimes[ k ] );
                key.value = ( ( 0 != section.boolValues[ k ] ) != invert ) ? 1.0f : 0.0f;
                key.interpolation = (UInt8) ASSETCONVERTER::CAssetSequence::INTERPOLATION_STEP;
                keys.push_back( key );
            }
        if ( ranged && sections[ s ].end < movieScene.playbackEnd )
        {
            ASSETCONVERTER::CAssetSequence::SKey off;
            off.time = TickSeconds( movieScene, sections[ s ].end );
            off.value = 0.0f;
            off.interpolation = (UInt8) ASSETCONVERTER::CAssetSequence::INTERPOLATION_STEP;
            keys.push_back( off );
        }
    }
}

/*-------------------------------------------------------------------------*/

static void
AddPropertyTrack( ASSETCONVERTER::CAssetSequence& sequence, UInt32 node, const CORE::CString& property, const ASSETCONVERTER::CAssetSequence::TKeyVector& keys )
{GUCEF_TRACE;

    if ( keys.empty() )
        return;
    ASSETCONVERTER::CAssetSequence::SPropertyTrack track;
    track.node = (Int32) node;
    track.property = property;
    track.keys = keys;
    sequence.m_properties.push_back( track );
}

/*-------------------------------------------------------------------------*/

/** The sequence of the package of the path converted for the level; -1 when the package is not in the pack or holds no sequence */
static Int32 ConvertLevelSequence( SLevelSequenceContext& context, CUnrealPackage& package, const CORE::CString& sequencePath, const CUnrealMovieScene& movieScene, UInt32 actorNode, const CORE::CDataNode* actorProperties, UInt32 depth );

/** The conversion of the sequence a sub-sequence or shot section plays: the index in the sequences of the scene, -1 when it was not converted */
static Int32
ConvertSubSequence( SLevelSequenceContext& context, const CORE::CString& sequencePath, const CORE::CString& subject, UInt32 actorNode, const CORE::CDataNode* actorProperties, UInt32 depth )
{GUCEF_TRACE;

    const CORE::CString packageName = CUnrealObjectPathResolver::PackageNameOf( sequencePath );
    for ( size_t c=0; c<context.chain.size(); ++c )
        if ( context.chain[ c ] == packageName )
        {
            context.report->AddWarning( SourceName, subject, "The sequence " + sequencePath + " plays itself through its shots or sub-sequences: the cycle is cut here" );
            return -1;
        }
    CORE::CString vfsPath;
    if ( !context.resolver->ResolveReference( sequencePath, ASSETCONVERTER::CAssetReference::KindDependsOn, vfsPath, true ) )
    {
        context.report->AddWarning( SourceName, subject, "The sequence " + sequencePath + " is not in the pack: the shot is left out" );
        return -1;
    }
    CUnrealPackage package;
    if ( !package.Open( vfsPath ) )
    {
        context.report->AddWarning( SourceName, subject, "The package of the sequence " + sequencePath + " cannot be opened: " + package.GetError() );
        return -1;
    }
    context.scene->AddDependency( vfsPath );
    Int32 sequenceExport = -1;
    for ( size_t e=0; e<package.GetExports().size() && sequenceExport < 0; ++e )
        if ( "LevelSequence" == package.GetClassName( package.GetExports()[ e ] ) )
            sequenceExport = (Int32) e;
    if ( sequenceExport < 0 )
    {
        context.report->AddWarning( SourceName, subject, "The package of " + sequencePath + " holds no LevelSequence" );
        return -1;
    }
    CUnrealMovieSceneReader reader;
    CUnrealMovieScene movieScene;
    if ( !reader.Read( package, (UInt32) sequenceExport, movieScene ) )
    {
        context.report->AddWarning( SourceName, subject, "The sequence " + sequencePath + " cannot be read: " + reader.GetError() );
        return -1;
    }
    return ConvertLevelSequence( context, package, sequencePath, movieScene, actorNode, actorProperties, depth + 1 );
}

/*-------------------------------------------------------------------------*/

static Int32
ConvertLevelSequence( SLevelSequenceContext& context, CUnrealPackage& package, const CORE::CString& sequencePath, const CUnrealMovieScene& movieScene, UInt32 actorNode, const CORE::CDataNode* actorProperties, UInt32 depth )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetScene& scene = *context.scene;
    ASSETCONVERTER::CConversionReport& report = *context.report;
    CIUnrealSequenceBinder& binder = *context.binder;

    if ( depth > 16 )
    {
        report.AddWarning( SourceName, movieScene.name, "Sequences nested deeper than 16 levels are left out" );
        return -1;
    }
    const CORE::CString chainKey = sequencePath.IsNULLOrEmpty() ? movieScene.name : CUnrealObjectPathResolver::PackageNameOf( sequencePath );
    context.chain.push_back( chainKey );
    const Float64 sceneTicks = (Float64) movieScene.tickNumerator / (Float64) movieScene.tickDenominator;
    const bool ue5 = package.GetVersions().GetUe5Version() > 0;
    (void) ue5;

    ASSETCONVERTER::CAssetSequence sequence;
    sequence.m_name = movieScene.name;
    sequence.m_node = (Int32) actorNode;
    sequence.m_frameRate = (Float32) ( (Float64) movieScene.displayNumerator / (Float64) movieScene.displayDenominator );
    sequence.m_start = TickSeconds( movieScene, movieScene.playbackStart );
    sequence.m_end = TickSeconds( movieScene, movieScene.playbackEnd );
    if ( GUCEF_NULL != actorProperties )
        CUnrealLevelSequenceBinder::ReadPlaybackSettings( *actorProperties, sequence );

    ASSETCONVERTER::CAssetAnimation animation;
    animation.name = scene.m_nodes[ actorNode ].name + "/" + movieScene.name;
    animation.sampled = true;
    animation.frameRate = sequence.m_frameRate;
    animation.loop = false;

    // the nodes of every binding: spawnables are made below the sequence actor, possessables are looked up through the binder
    const size_t bindingCount = movieScene.bindings.size();
    GUCEF::vector< GUCEF::vector< UInt32 > > targets( bindingCount );
    GUCEF::vector< UInt8 > resolved( bindingCount, 0 );
    GUCEF::vector< GUCEF::map< CORE::CString, UInt32 > > spawnedComponents( bindingCount );
    UInt32 boundBindings = 0;
    UInt32 unresolvedBindings = 0;

    for ( UInt32 pass=0; pass<4; ++pass )
    {
        for ( size_t b=0; b<bindingCount; ++b )
        {
            if ( 0 != resolved[ b ] )
                continue;
            const CUnrealMovieScene::SBinding& binding = movieScene.bindings[ b ];

            if ( CUnrealMovieScene::BINDING_SPAWNABLE == binding.kind )
            {
                resolved[ b ] = 1;
                const UInt32 node = scene.AddNode( binding.name, (Int32) actorNode );
                SetString( scene.m_nodes[ node ].extras, "bindingGuid", binding.guid );
                SetString( scene.m_nodes[ node ].extras, "binding", "spawnable" );
                if ( binding.templateExport >= 0 )
                    AddTemplateComponents( package, binding.templateExport, node, *context.resolver, context.provider, scene, report, &spawnedComponents[ b ] );
                else
                    report.AddInfo( SourceName, binding.name, "The spawnable has no object template in this package" );
                targets[ b ].push_back( node );
                ++boundBindings;
                continue;
            }

            if ( !binding.parentGuid.IsNULLOrEmpty() )
            {
                // a component of another binding: wait for the parent
                Int32 parent = -1;
                for ( size_t p=0; p<bindingCount; ++p )
                    if ( movieScene.bindings[ p ].guid == binding.parentGuid )
                        parent = (Int32) p;
                if ( parent >= 0 && 0 == resolved[ (size_t) parent ] && pass < 3 )
                    continue;
                resolved[ b ] = 1;
                if ( parent < 0 )
                {
                    report.AddWarning( SourceName, binding.name, "The binding is a component of the binding " + binding.parentGuid + ", which the movie scene does not hold" );
                    ++unresolvedBindings;
                    continue;
                }
                CORE::CString componentName = binding.name;
                if ( !binding.references.empty() )
                {
                    // the path of a component relative to its actor: the text behind the last separator
                    const CORE::CString& reference = binding.references[ 0 ];
                    Int32 cut = -1;
                    for ( UInt32 i=0; i<reference.Length(); ++i )
                        if ( '.' == reference[ i ] || ':' == reference[ i ] )
                            cut = (Int32) i;
                    componentName = cut >= 0 ? reference.SubstrFromRange( (UInt32) cut + 1, reference.Length() ) : reference;
                }
                const GUCEF::vector< UInt32 >& owners = targets[ (size_t) parent ];
                for ( size_t o=0; o<owners.size(); ++o )
                {
                    UInt32 node = 0;
                    GUCEF::map< CORE::CString, UInt32 >::const_iterator local = spawnedComponents[ (size_t) parent ].find( componentName );
                    if ( local != spawnedComponents[ (size_t) parent ].end() )
                        targets[ b ].push_back( (*local).second );
                    else
                    if ( binder.BindComponent( owners[ o ], componentName, node ) )
                        targets[ b ].push_back( node );
                }
                if ( targets[ b ].empty() )
                {
                    if ( !owners.empty() )
                        report.AddWarning( SourceName, binding.name, "The component " + componentName + " is not a component of the bound actor: its tracks are left out" );
                    ++unresolvedBindings;
                }
                else
                    ++boundBindings;
                continue;
            }

            // an actor of a level: the objects the sequence names, with the overrides of the sequence actor
            resolved[ b ] = 1;
            bool replaces = false;
            GUCEF::vector< UInt32 > overrides;
            const bool overridden = binder.BindOverride( binding.guid, overrides, replaces );
            if ( !( overridden && replaces ) )
            {
                for ( size_t r=0; r<binding.references.size(); ++r )
                    binder.BindActor( binding.references[ r ], targets[ b ] );
                if ( binding.references.empty() && !binding.possessedPath.IsNULLOrEmpty() )
                    binder.BindActor( binding.possessedPath, targets[ b ] );
            }
            if ( overridden )
                targets[ b ].insert( targets[ b ].end(), overrides.begin(), overrides.end() );
            if ( targets[ b ].empty() )
            {
                ++unresolvedBindings;
                report.AddWarning( SourceName, binding.name, "The possessable is bound to " + ( binding.possessedPath.IsNULLOrEmpty() ? CORE::CString( "an object that the sequence does not name" ) : binding.possessedPath ) + ", which is not an actor of the converted level: its tracks are left out" );
            }
            else
                ++boundBindings;
        }
    }

    // the tracks of the bindings
    for ( size_t b=0; b<bindingCount; ++b )
    {
        const CUnrealMovieScene::SBinding& binding = movieScene.bindings[ b ];
        const GUCEF::vector< UInt32 >& nodes = targets[ b ];
        if ( nodes.empty() )
            continue;
        for ( size_t n=0; n<nodes.size(); ++n )
            SampleTransforms( movieScene, binding, nodes[ n ], animation, scene, report );

        for ( size_t t=0; t<binding.tracks.size(); ++t )
        {
            const CUnrealMovieScene::STrack& track = binding.tracks[ t ];
            const bool isFloat = track.className.HasSubstr( "FloatTrack" ) >= 0 || track.className.HasSubstr( "DoubleTrack" ) >= 0;
            const bool isBool = track.className.HasSubstr( "BoolTrack" ) >= 0;
            if ( track.className.HasSubstr( "3DTransformTrack" ) >= 0 )
                continue;
            for ( size_t n=0; n<nodes.size(); ++n )
            {
                const UInt32 node = nodes[ n ];
                if ( isFloat )
                {
                    const Int32 cameraNode = FindCameraNode( scene, node );
                    const CORE::CString& name = track.propertyName;
                    ASSETCONVERTER::CAssetSequence::TKeyVector keys;
                    if ( cameraNode >= 0 && ( "CurrentFocalLength" == name || "FieldOfView" == name || "CurrentAperture" == name || "ManualFocusDistance" == name || "AspectRatio" == name ) )
                    {
                        const ASSETCONVERTER::CAssetCamera& camera = scene.m_cameras[ (size_t) scene.m_nodes[ (size_t) cameraNode ].camera ];
                        if ( "CurrentFocalLength" == name )
                        {
                            CollectKeys( movieScene, track, name, 1.0, keys );
                            AddPropertyTrack( sequence, (UInt32) cameraNode, "focalLength", keys );
                            keys.clear();
                            DeriveFieldOfView( movieScene, track, camera.sensorWidth, keys );
                            AddPropertyTrack( sequence, (UInt32) cameraNode, "horizontalFov", keys );
                        }
                        else
                        if ( "FieldOfView" == name )
                        {
                            CollectKeys( movieScene, track, name, 0.017453292519943295, keys );
                            AddPropertyTrack( sequence, (UInt32) cameraNode, "horizontalFov", keys );
                        }
                        else
                        if ( "CurrentAperture" == name )
                        {
                            CollectKeys( movieScene, track, name, 1.0, keys );
                            AddPropertyTrack( sequence, (UInt32) cameraNode, "aperture", keys );
                        }
                        else
                        if ( "ManualFocusDistance" == name )
                        {
                            CollectKeys( movieScene, track, name, 1.0, keys );
                            AddPropertyTrack( sequence, (UInt32) cameraNode, "focusDistance", keys );
                        }
                        else
                        {
                            CollectKeys( movieScene, track, name, 1.0, keys );
                            AddPropertyTrack( sequence, (UInt32) cameraNode, binding.name + ".AspectRatio", keys );
                        }
                    }
                    else
                    if ( scene.m_nodes[ node ].light >= 0 && "Intensity" == name )
                    {
                        CollectKeys( movieScene, track, name, 1.0, keys );
                        AddPropertyTrack( sequence, node, "lightIntensity", keys );
                    }
                    else
                    {
                        CollectKeys( movieScene, track, name, 1.0, keys );
                        AddPropertyTrack( sequence, node, binding.name + "." + name, keys );
                    }
                }
                else
                if ( isBool || track.className.HasSubstr( "VisibilityTrack" ) >= 0 )
                {
                    ASSETCONVERTER::CAssetSequence::TKeyVector keys;
                    const bool hidden = track.className.HasSubstr( "VisibilityTrack" ) >= 0 || track.propertyName.HasSubstr( "Hidden" ) >= 0;
                    CollectBoolKeys( movieScene, track, hidden, false, keys );
                    AddPropertyTrack( sequence, node, hidden ? CORE::CString( "visible" ) : binding.name + "." + track.propertyName, keys );
                }
                else
                if ( track.className.HasSubstr( "SpawnTrack" ) >= 0 )
                {
                    ASSETCONVERTER::CAssetSequence::TKeyVector keys;
                    CollectBoolKeys( movieScene, track, false, true, keys );
                    AddPropertyTrack( sequence, node, "spawned", keys );
                }
                else
                if ( track.className.HasSubstr( "AudioTrack" ) >= 0 || track.className.HasSubstr( "SkeletalAnimationTrack" ) >= 0 || track.className.HasSubstr( "EventTrack" ) >= 0 )
                    continue;   // below, once per binding
            }

            // the tracks that are converted once per binding and not once per bound node
            const bool audio = track.className.HasSubstr( "AudioTrack" ) >= 0;
            const bool skeletal = track.className.HasSubstr( "SkeletalAnimationTrack" ) >= 0;
            if ( audio || skeletal || track.className.HasSubstr( "EventTrack" ) >= 0 )
            {
                TRangedSectionVector sections;
                RangeSections( movieScene, track.sections, sections );
                for ( size_t s=0; s<sections.size(); ++s )
                {
                    const CUnrealMovieScene::SSection& section = *sections[ s ].section;
                    if ( audio )
                    {
                        ASSETCONVERTER::CAssetSequence::SAudio entry;
                        entry.start = TickSeconds( movieScene, sections[ s ].start );
                        entry.end = TickSeconds( movieScene, sections[ s ].end );
                        entry.offset = TickSeconds( movieScene, section.startOffset );
                        entry.node = (Int32) nodes[ 0 ];
                        if ( GUCEF_NULL != context.cache && !section.assetPath.IsNULLOrEmpty() )
                            entry.audioEffect = context.cache->GetAudioEffect( section.assetPath );
                        GUCEF::map< CORE::CString, CUnrealMovieSceneChannel >::const_iterator volume = section.channels.find( "SoundVolume" );
                        if ( volume != section.channels.end() )
                            AddKeys( movieScene, (*volume).second, 1.0, entry.volume );
                        GUCEF::map< CORE::CString, CUnrealMovieSceneChannel >::const_iterator pitch = section.channels.find( "PitchMultiplier" );
                        if ( pitch != section.channels.end() )
                            AddKeys( movieScene, (*pitch).second, 1.0, entry.pitch );
                        if ( entry.audioEffect < 0 )
                            report.AddSkipped( SourceName, binding.name, "Audio track: " + ( section.assetPath.IsNULLOrEmpty() ? CORE::CString( "a sound" ) : section.assetPath ) + " is not converted to an audio effect of the scene: the section keeps no sound" );
                        else
                            sequence.m_audio.push_back( entry );
                    }
                    else
                    if ( skeletal )
                    {
                        ASSETCONVERTER::CAssetSequence::SClip clip;
                        clip.start = TickSeconds( movieScene, sections[ s ].start );
                        clip.end = TickSeconds( movieScene, sections[ s ].end );
                        clip.offset = TickSeconds( movieScene, section.startOffset );
                        clip.playRate = (Float32) section.playRate;
                        clip.reverse = section.reverse;
                        clip.node = (Int32) nodes[ 0 ];
                        clip.clip = section.assetPath;
                        sequence.m_clips.push_back( clip );
                    }
                    else
                    {
                        // events
                        for ( size_t k=0; k<section.eventKeys.size(); ++k )
                        {
                            ASSETCONVERTER::CAssetSequence::SEvent event;
                            event.time = event.endTime = TickSeconds( movieScene, section.eventKeys[ k ].tick );
                            event.name = section.eventKeys[ k ].name;
                            event.node = (Int32) nodes[ 0 ];
                            event.forwards = track.fireEventsForwards;
                            event.backwards = track.fireEventsBackwards;
                            sequence.m_events.push_back( event );
                        }
                        if ( section.eventRepeater )
                        {
                            ASSETCONVERTER::CAssetSequence::SEvent event;
                            event.time = TickSeconds( movieScene, sections[ s ].start );
                            event.endTime = TickSeconds( movieScene, sections[ s ].end );
                            event.name = section.eventName;
                            event.node = (Int32) nodes[ 0 ];
                            event.forwards = track.fireEventsForwards;
                            event.backwards = track.fireEventsBackwards;
                            sequence.m_events.push_back( event );
                        }
                    }
                }
                continue;
            }
            const bool handled = isFloat || isBool || track.className.HasSubstr( "VisibilityTrack" ) >= 0 || track.className.HasSubstr( "SpawnTrack" ) >= 0;
            if ( !handled && context.reportedClasses.find( track.className ) == context.reportedClasses.end() )
            {
                context.reportedClasses[ track.className ] = 1;
                report.AddSkipped( SourceName, binding.name, "Track class " + track.className + ": the track kind is not converted" );
            }
        }
    }

    // the tracks that belong to no binding
    for ( size_t t=0; t<movieScene.masterTracks.size(); ++t )
    {
        const CUnrealMovieScene::STrack& track = movieScene.masterTracks[ t ];
        TRangedSectionVector sections;
        RangeSections( movieScene, track.sections, sections );
        if ( track.className.HasSubstr( "FadeTrack" ) >= 0 )
        {
            ASSETCONVERTER::CAssetSequence::TKeyVector keys;
            CollectKeys( movieScene, track, "Value", 1.0, keys );
            AddPropertyTrack( sequence, actorNode, "fade", keys );
            for ( size_t s=0; s<sections.size(); ++s )
            {
                if ( !sections[ s ].section->hasFadeColour )
                    continue;
                static const char* const names[ 3 ] = { "fadeColour.r", "fadeColour.g", "fadeColour.b" };
                for ( UInt32 c=0; c<3; ++c )
                {
                    ASSETCONVERTER::CAssetSequence::TKeyVector colour;
                    ASSETCONVERTER::CAssetSequence::SKey key;
                    key.time = TickSeconds( movieScene, sections[ s ].start );
                    key.value = (Float32) sections[ s ].section->fadeColour[ c ];
                    key.interpolation = (UInt8) ASSETCONVERTER::CAssetSequence::INTERPOLATION_STEP;
                    colour.push_back( key );
                    AddPropertyTrack( sequence, actorNode, names[ c ], colour );
                }
                if ( sections[ s ].section->fadeAudio )
                    sequence.m_extras.SetAttribute( "fadeAudio", true );
            }
        }
        else
        if ( track.className.HasSubstr( "EventTrack" ) >= 0 || track.className.HasSubstr( "EventRepeaterTrack" ) >= 0 )
        {
            for ( size_t s=0; s<sections.size(); ++s )
            {
                const CUnrealMovieScene::SSection& section = *sections[ s ].section;
                for ( size_t k=0; k<section.eventKeys.size(); ++k )
                {
                    ASSETCONVERTER::CAssetSequence::SEvent event;
                    event.time = event.endTime = TickSeconds( movieScene, section.eventKeys[ k ].tick );
                    event.name = section.eventKeys[ k ].name;
                    event.node = -1;
                    event.forwards = track.fireEventsForwards;
                    event.backwards = track.fireEventsBackwards;
                    sequence.m_events.push_back( event );
                }
                if ( section.eventRepeater )
                {
                    ASSETCONVERTER::CAssetSequence::SEvent event;
                    event.time = TickSeconds( movieScene, sections[ s ].start );
                    event.endTime = TickSeconds( movieScene, sections[ s ].end );
                    event.name = section.eventName;
                    event.node = -1;
                    event.forwards = track.fireEventsForwards;
                    event.backwards = track.fireEventsBackwards;
                    sequence.m_events.push_back( event );
                }
            }
        }
        else
        if ( track.className.HasSubstr( "SubTrack" ) >= 0 || track.className.HasSubstr( "CinematicShotTrack" ) >= 0 )
        {
            for ( size_t s=0; s<sections.size(); ++s )
            {
                const CUnrealMovieScene::SSection& section = *sections[ s ].section;
                ASSETCONVERTER::CAssetSequence::SSubSequence entry;
                entry.start = TickSeconds( movieScene, sections[ s ].start );
                entry.end = TickSeconds( movieScene, sections[ s ].end );
                entry.offset = TickSeconds( movieScene, section.startOffset );
                entry.timeScale = (Float32) section.playRate;
                entry.source = section.assetPath;
                if ( section.assetPath.IsNULLOrEmpty() )
                    report.AddWarning( SourceName, movieScene.name, "A shot of the sequence plays no sequence" );
                else
                    entry.sequence = ConvertSubSequence( context, section.assetPath, movieScene.name, actorNode, GUCEF_NULL, depth );
                sequence.m_subSequences.push_back( entry );
            }
        }
        else
        if ( track.className.HasSubstr( "AudioTrack" ) >= 0 )
        {
            for ( size_t s=0; s<sections.size(); ++s )
            {
                const CUnrealMovieScene::SSection& section = *sections[ s ].section;
                ASSETCONVERTER::CAssetSequence::SAudio entry;
                entry.start = TickSeconds( movieScene, sections[ s ].start );
                entry.end = TickSeconds( movieScene, sections[ s ].end );
                entry.offset = TickSeconds( movieScene, section.startOffset );
                entry.node = -1;
                if ( GUCEF_NULL != context.cache && !section.assetPath.IsNULLOrEmpty() )
                    entry.audioEffect = context.cache->GetAudioEffect( section.assetPath );
                GUCEF::map< CORE::CString, CUnrealMovieSceneChannel >::const_iterator volume = section.channels.find( "SoundVolume" );
                if ( volume != section.channels.end() )
                    AddKeys( movieScene, (*volume).second, 1.0, entry.volume );
                GUCEF::map< CORE::CString, CUnrealMovieSceneChannel >::const_iterator pitch = section.channels.find( "PitchMultiplier" );
                if ( pitch != section.channels.end() )
                    AddKeys( movieScene, (*pitch).second, 1.0, entry.pitch );
                if ( entry.audioEffect < 0 )
                    report.AddSkipped( SourceName, movieScene.name, "Audio track: " + ( section.assetPath.IsNULLOrEmpty() ? CORE::CString( "a sound" ) : section.assetPath ) + " is not converted to an audio effect of the scene: the section keeps no sound" );
                else
                    sequence.m_audio.push_back( entry );
            }
        }
        else
        if ( context.reportedClasses.find( track.className ) == context.reportedClasses.end() )
        {
            context.reportedClasses[ track.className ] = 1;
            report.AddSkipped( SourceName, movieScene.name, "Track class " + track.className + ": the track kind is not converted" );
        }
    }

    // the camera cuts
    for ( size_t c=0; c<movieScene.cameraCuts.size(); ++c )
    {
        const CUnrealMovieScene::SCameraCut& cut = movieScene.cameraCuts[ c ];
        ASSETCONVERTER::CAssetSequence::SCameraCut entry;
        entry.time = TickSeconds( movieScene, cut.tick );
        entry.cameraNode = -1;
        for ( size_t b=0; b<bindingCount && entry.cameraNode < 0; ++b )
            if ( movieScene.bindings[ b ].guid == cut.bindingGuid )
                for ( size_t n=0; n<targets[ b ].size() && entry.cameraNode < 0; ++n )
                    entry.cameraNode = FindCameraNode( scene, targets[ b ][ n ] );
        if ( entry.cameraNode < 0 )
            report.AddWarning( SourceName, movieScene.name, "The camera cut at " + CORE::DoubleToString( (Float64) entry.time ) + " seconds names the binding " + cut.bindingGuid + ", which has no camera in the converted level: the cut shows no camera" );
        sequence.m_cameraCuts.push_back( entry );
    }

    // the animation, the playback range
    if ( !animation.channels.empty() )
    {
        Float32 first = animation.channels[ 0 ].times[ 0 ];
        Float32 last = first;
        for ( size_t c=0; c<animation.channels.size(); ++c )
        {
            first = first < animation.channels[ c ].times.front() ? first : animation.channels[ c ].times.front();
            last = last > animation.channels[ c ].times.back() ? last : animation.channels[ c ].times.back();
        }
        animation.firstFrame = (Float32) floor( (Float64) first * animation.frameRate + 1.0e-4 );
        animation.lastFrame = (Float32) ceil( (Float64) last * animation.frameRate - 1.0e-4 );
        scene.m_animations.push_back( animation );
        sequence.m_animation = (Int32) scene.m_animations.size() - 1;
        if ( movieScene.playbackEnd <= movieScene.playbackStart )
        {
            sequence.m_start = first;
            sequence.m_end = last;
        }
    }
    if ( movieScene.playbackEnd <= movieScene.playbackStart && sequence.m_end <= sequence.m_start )
        for ( size_t p=0; p<sequence.m_properties.size(); ++p )
            for ( size_t k=0; k<sequence.m_properties[ p ].keys.size(); ++k )
                if ( sequence.m_properties[ p ].keys[ k ].time > sequence.m_end )
                    sequence.m_end = sequence.m_properties[ p ].keys[ k ].time;

    sequence.m_extras.SetAttribute( "boundBindings", boundBindings );
    sequence.m_extras.SetAttribute( "unresolvedBindings", unresolvedBindings );
    sequence.m_extras.SetAttribute( "sequenceSource", sequencePath );
    scene.m_sequences.push_back( sequence );
    const Int32 index = (Int32) scene.m_sequences.size() - 1;
    context.chain.pop_back();

    report.AddInfo( SourceName, movieScene.name, "Level sequence of " + CORE::UInt64ToString( movieScene.bindings.size() ) + " binding(s): " + CORE::UInt32ToString( boundBindings ) + " bound, " + CORE::UInt32ToString( unresolvedBindings ) + " not bound, " +
                    CORE::UInt64ToString( animation.channels.size() ) + " transform channel(s), " + CORE::UInt64ToString( sequence.m_properties.size() ) + " property track(s), " + CORE::UInt64ToString( movieScene.cameraCuts.size() ) + " camera cut(s), " +
                    CORE::UInt64ToString( sequence.m_events.size() ) + " event(s), " + CORE::UInt64ToString( sequence.m_subSequences.size() ) + " shot(s)" );
    return index;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CUnrealLevelSequenceConverter::AddToScene( CUnrealPackage& package, const CUnrealMovieScene& movieScene, const CUnrealObjectPathResolver& resolver, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, UInt32& rootNode, CIUnrealOodleProvider* provider )
{GUCEF_TRACE;

    if ( movieScene.bindings.empty() )
    {
        report.AddSkipped( SourceName, movieScene.name, "Class LevelSequence: the movie scene has no object bindings" );
        return false;
    }

    if ( scene.m_nodes.empty() )
        scene.m_coordinateSystem = CUnrealStaticMeshConverter::GetCoordinateSystem();

    const UInt32 root = scene.AddNode( movieScene.name );
    rootNode = root;
    SetString( scene.m_nodes[ root ].extras, "unrealClass", "LevelSequence" );

    ASSETCONVERTER::CAssetAnimation animation;
    animation.name = movieScene.name;
    animation.sampled = true;
    animation.frameRate = (Float32) ( (Float64) movieScene.displayNumerator / (Float64) movieScene.displayDenominator );
    animation.loop = false;

    GUCEF::map< CORE::CString, UInt32 > guidToNode;
    GUCEF::map< CORE::CString, UInt32 > reportedClasses;
    UInt32 propertyCurves = 0;
    UInt32 possessables = 0;

    for ( size_t b=0; b<movieScene.bindings.size(); ++b )
    {
        const CUnrealMovieScene::SBinding& binding = movieScene.bindings[ b ];
        const UInt32 node = scene.AddNode( binding.name, (Int32) root );
        guidToNode[ binding.guid ] = node;
        SetString( scene.m_nodes[ node ].extras, "bindingGuid", binding.guid );

        if ( CUnrealMovieScene::BINDING_SPAWNABLE == binding.kind )
        {
            SetString( scene.m_nodes[ node ].extras, "binding", "spawnable" );
            if ( binding.templateExport >= 0 )
                AddTemplateComponents( package, binding.templateExport, node, resolver, provider, scene, report );
            else
                report.AddInfo( SourceName, binding.name, "The spawnable has no object template in this package" );
        }
        else
        {
            ++possessables;
            SetString( scene.m_nodes[ node ].extras, "binding", "possessable" );
            SetString( scene.m_nodes[ node ].extras, "possessedObject", binding.possessedPath );
            report.AddInfo( SourceName, binding.name, "The possessable is bound to " + ( binding.possessedPath.IsNULLOrEmpty() ? CORE::CString( "an object of a level" ) : binding.possessedPath ) + ", which the sequence package does not hold: its node keeps the animation without the object" );
        }

        SampleTransforms( movieScene, binding, node, animation, scene, report );
        propertyCurves += AddPropertyCurves( movieScene, binding, node, scene );

        for ( size_t t=0; t<binding.tracks.size(); ++t )
        {
            const CUnrealMovieScene::STrack& track = binding.tracks[ t ];
            const bool handled = track.className.HasSubstr( "3DTransformTrack" ) >= 0 || track.className.HasSubstr( "FloatTrack" ) >= 0 || track.className.HasSubstr( "DoubleTrack" ) >= 0;
            if ( handled )
                continue;
            if ( track.className.HasSubstr( "AudioTrack" ) >= 0 || track.className.HasSubstr( "SkeletalAnimationTrack" ) >= 0 )
            {
                const bool audio = track.className.HasSubstr( "AudioTrack" ) >= 0;
                for ( size_t s=0; s<track.sections.size(); ++s )
                {
                    const CUnrealMovieScene::SSection& section = track.sections[ s ];
                    const CORE::CString range = section.rangeStartOpen || section.rangeEndOpen ? CORE::CString( "an open range" ) : CORE::DoubleToString( (Float64) section.rangeStart * movieScene.tickDenominator / movieScene.tickNumerator ) + " to " + CORE::DoubleToString( (Float64) section.rangeEnd * movieScene.tickDenominator / movieScene.tickNumerator ) + " seconds";
                    if ( audio && !section.assetPath.IsNULLOrEmpty() )
                    {
                        CORE::CString vfsPath;
                        resolver.ResolveReference( section.assetPath, ASSETCONVERTER::CAssetReference::KindUsesSound, vfsPath, true );
                    }
                    report.AddSkipped( SourceName, binding.name, CORE::CString( audio ? "Audio track" : "Skeletal animation track" ) + ": " + ( section.assetPath.IsNULLOrEmpty() ? CORE::CString( "an asset" ) : section.assetPath ) + " plays over " + range + ", which is not converted" );
                }
                continue;
            }
            if ( reportedClasses.find( track.className ) == reportedClasses.end() )
            {
                reportedClasses[ track.className ] = 1;
                report.AddSkipped( SourceName, binding.name, "Track class " + track.className + ": the track kind is not converted" );
            }
        }
    }

    if ( movieScene.masterTrackCount > 0 )
        report.AddSkipped( SourceName, movieScene.name, CORE::UInt32ToString( movieScene.masterTrackCount ) + " sequence track(s) that belong to no object binding (shots, fades, events, ...) are not converted" );

    // the camera cuts
    if ( !movieScene.cameraCuts.empty() )
    {
        const Float64 sceneTicks = (Float64) movieScene.tickNumerator / (Float64) movieScene.tickDenominator;
        CORE::CDataNode* cuts = scene.m_nodes[ root ].extras.FindOrAddChild( "cameraCuts" );
        for ( size_t c=0; c<movieScene.cameraCuts.size(); ++c )
        {
            const CUnrealMovieScene::SCameraCut& cut = movieScene.cameraCuts[ c ];
            CORE::CDataNode* entry = cuts->AddChild( "cut" );
            SetNumber( *entry, "time", (Float64) cut.tick / sceneTicks );
            SetString( *entry, "binding", cut.bindingGuid );
            GUCEF::map< CORE::CString, UInt32 >::const_iterator target = guidToNode.find( cut.bindingGuid );
            if ( target != guidToNode.end() )
                SetString( *entry, "node", scene.m_nodes[ (*target).second ].name );
            else
                report.AddWarning( SourceName, movieScene.name, "A camera cut refers to the binding " + cut.bindingGuid + ", which the movie scene does not hold" );
        }
    }
    if ( !movieScene.cameraCuts.empty() || propertyCurves > 0 )
        report.AddApproximation( SourceName, movieScene.name, "Camera cuts and float property curves are kept as extras of the nodes: the intermediate has no cameras" );

    if ( !animation.channels.empty() )
    {
        Float32 first = animation.channels[ 0 ].times[ 0 ];
        Float32 last = first;
        for ( size_t c=0; c<animation.channels.size(); ++c )
        {
            first = first < animation.channels[ c ].times.front() ? first : animation.channels[ c ].times.front();
            last = last > animation.channels[ c ].times.back() ? last : animation.channels[ c ].times.back();
        }
        animation.firstFrame = (Float32) floor( (Float64) first * animation.frameRate + 1.0e-4 );
        animation.lastFrame = (Float32) ceil( (Float64) last * animation.frameRate - 1.0e-4 );
        scene.m_animations.push_back( animation );
    }
    report.AddInfo( SourceName, movieScene.name, "Level sequence of " + CORE::UInt64ToString( movieScene.bindings.size() ) + " binding(s) (" + CORE::UInt32ToString( possessables ) + " possessable), " + CORE::UInt64ToString( animation.channels.size() ) + " animation channel(s), " + CORE::UInt64ToString( movieScene.cameraCuts.size() ) + " camera cut(s)" );
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealLevelSequenceConverter::AddToLevel( CUnrealPackage& sequencePackage, const CORE::CString& sequencePath, const CUnrealMovieScene& movieScene, const CUnrealObjectPathResolver& resolver, CIUnrealSequenceBinder& binder, UInt32 actorNode, const CORE::CDataNode& actorProperties, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, CIUnrealOodleProvider* provider, CUnrealSceneAssetCache* cache )
{GUCEF_TRACE;

    if ( actorNode >= scene.m_nodes.size() )
        return -1;
    SLevelSequenceContext context;
    context.resolver = &resolver;
    context.binder = &binder;
    context.scene = &scene;
    context.report = &report;
    context.provider = provider;
    context.cache = cache;
    return ConvertLevelSequence( context, sequencePackage, sequencePath, movieScene, actorNode, &actorProperties, 1 );
}

/*-------------------------------------------------------------------------*/

Int32
CUnrealLevelSequenceConverter::AddAssetToLevel( const CORE::CString& sequencePath, const CUnrealObjectPathResolver& resolver, CIUnrealSequenceBinder& binder, UInt32 actorNode, const CORE::CDataNode& actorProperties, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, CIUnrealOodleProvider* provider, CUnrealSceneAssetCache* cache )
{GUCEF_TRACE;

    if ( actorNode >= scene.m_nodes.size() )
        return -1;
    SLevelSequenceContext context;
    context.resolver = &resolver;
    context.binder = &binder;
    context.scene = &scene;
    context.report = &report;
    context.provider = provider;
    context.cache = cache;
    return ConvertSubSequence( context, sequencePath, scene.m_nodes[ actorNode ].name, actorNode, &actorProperties, 0 );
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
