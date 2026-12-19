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

    const Int32 oldParent = scene.nodes[ node ].parent;
    if ( oldParent >= 0 )
    {
        ASSETCONVERTER::CAssetNode::TUInt32Vector& siblings = scene.nodes[ (size_t) oldParent ].children;
        for ( size_t c=0; c<siblings.size(); ++c )
            if ( siblings[ c ] == node )
            {
                siblings.erase( siblings.begin() + c );
                break;
            }
    }
    else
    {
        for ( size_t r=0; r<scene.rootNodes.size(); ++r )
            if ( scene.rootNodes[ r ] == node )
            {
                scene.rootNodes.erase( scene.rootNodes.begin() + r );
                break;
            }
    }
    scene.nodes[ node ].parent = (Int32) newParent;
    scene.nodes[ newParent ].children.push_back( node );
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
AddTemplateComponents( CUnrealPackage& package, Int32 templateExport, UInt32 bindingNode, const CUnrealObjectPathResolver& resolver, CIUnrealOodleProvider* provider, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    SetString( scene.nodes[ bindingNode ].extras, "unrealClass", package.GetClassName( exports[ (size_t) templateExport ] ) );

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
            CUnrealTransformMath::SetNodeTransform( scene.nodes[ componentNode ], translation, rotation, scale );
            SetString( scene.nodes[ componentNode ].extras, "unrealClass", className );
            const CORE::CString meshPath = props.GetString( "StaticMesh" );
            if ( meshPath.IsNULLOrEmpty() )
                report.AddInfo( SourceName, exports[ e ].objectName, "The static mesh component names no mesh" );
            else
                PlaceStaticMesh( meshPath, componentNode, resolver, provider, scene, report );
        }
        else
        if ( className.HasSubstr( "CameraComponent" ) >= 0 )
        {
            CORE::CDataNode* camera = scene.nodes[ bindingNode ].extras.FindOrAddChild( "camera" );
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
    for ( size_t k=0; k<ticks.size(); ++k )
    {
        const Float64 seconds = ticks[ k ] / sceneTicks;
        Float64 v[ 9 ];
        for ( UInt32 c=0; c<9; ++c )
            v[ c ] = present[ c ] ? SampleTransformChannel( sections, TransformChannelNames[ c ], ticks[ k ], sceneTicks, c >= 6 ? 1.0 : 0.0 ) : ( c >= 6 ? 1.0 : 0.0 );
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
    Float64 rest[ 3 ] = { 0.0, 0.0, 0.0 };
    Float64 restScale[ 3 ] = { 1.0, 1.0, 1.0 };
    Float64 restQuat[ 4 ] = { 0.0, 0.0, 0.0, 1.0 };
    for ( UInt32 a=0; a<3; ++a )
    {
        if ( hasTranslation ) rest[ a ] = translation.values[ a ];
        if ( hasScale ) restScale[ a ] = scale.values[ a ];
    }
    if ( hasRotation )
        for ( UInt32 q=0; q<4; ++q )
            restQuat[ q ] = rotation.values[ q ];
    CUnrealTransformMath::SetNodeTransform( scene.nodes[ node ], rest, restQuat, restScale );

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
                curve = scene.nodes[ node ].extras.FindOrAddChild( "propertyCurves" )->FindOrAddChild( track.propertyName );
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

    if ( scene.nodes.empty() )
        scene.coordinateSystem = CUnrealStaticMeshConverter::GetCoordinateSystem();

    const UInt32 root = scene.AddNode( movieScene.name );
    rootNode = root;
    SetString( scene.nodes[ root ].extras, "unrealClass", "LevelSequence" );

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
        SetString( scene.nodes[ node ].extras, "bindingGuid", binding.guid );

        if ( CUnrealMovieScene::BINDING_SPAWNABLE == binding.kind )
        {
            SetString( scene.nodes[ node ].extras, "binding", "spawnable" );
            if ( binding.templateExport >= 0 )
                AddTemplateComponents( package, binding.templateExport, node, resolver, provider, scene, report );
            else
                report.AddInfo( SourceName, binding.name, "The spawnable has no object template in this package" );
        }
        else
        {
            ++possessables;
            SetString( scene.nodes[ node ].extras, "binding", "possessable" );
            SetString( scene.nodes[ node ].extras, "possessedObject", binding.possessedPath );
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
        CORE::CDataNode* cuts = scene.nodes[ root ].extras.FindOrAddChild( "cameraCuts" );
        for ( size_t c=0; c<movieScene.cameraCuts.size(); ++c )
        {
            const CUnrealMovieScene::SCameraCut& cut = movieScene.cameraCuts[ c ];
            CORE::CDataNode* entry = cuts->AddChild( "cut" );
            SetNumber( *entry, "time", (Float64) cut.tick / sceneTicks );
            SetString( *entry, "binding", cut.bindingGuid );
            GUCEF::map< CORE::CString, UInt32 >::const_iterator target = guidToNode.find( cut.bindingGuid );
            if ( target != guidToNode.end() )
                SetString( *entry, "node", scene.nodes[ (*target).second ].name );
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
        scene.animations.push_back( animation );
    }
    report.AddInfo( SourceName, movieScene.name, "Level sequence of " + CORE::UInt64ToString( movieScene.bindings.size() ) + " binding(s) (" + CORE::UInt32ToString( possessables ) + " possessable), " + CORE::UInt64ToString( animation.channels.size() ) + " animation channel(s), " + CORE::UInt64ToString( movieScene.cameraCuts.size() ) + " camera cut(s)" );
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
