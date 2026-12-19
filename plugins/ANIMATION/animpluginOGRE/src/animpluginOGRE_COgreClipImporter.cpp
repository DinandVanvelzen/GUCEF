/*
 *  animpluginOGRE: GUCEF plugin joining gucefANIMATION and Ogre 1.x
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ANIMATION_CROTATIONTRACK_H
#include "gucefANIMATION_CRotationTrack.h"
#define GUCEF_ANIMATION_CROTATIONTRACK_H
#endif /* GUCEF_ANIMATION_CROTATIONTRACK_H ? */

#ifndef GUCEF_ANIMATION_CVECTORTRACK_H
#include "gucefANIMATION_CVectorTrack.h"
#define GUCEF_ANIMATION_CVECTORTRACK_H
#endif /* GUCEF_ANIMATION_CVECTORTRACK_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#include "animpluginOGRE_OgreMathFunctions.h"
#define GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H ? */

#include "animpluginOGRE_COgreClipImporter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUCEF_ANIMPLUGINOGRE_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef GUCEF::vector< Float32 > TFloat32Vector;
typedef GUCEF::vector< MATH::TFloat32Quaternion > TQuaternionVector;
typedef GUCEF::vector< MATH::TFloat32Vector3D > TVectorVector;

/** The start and end of a key range that spans an animation: the tolerance of Ogre's own times */
const Float32 TimeTolerance = 1.0e-5f;

/** The absolute locals of one bone along the keys or samples of a track */
struct STrackValues
{
    TFloat32Vector times;
    TVectorVector translations;
    TQuaternionVector rotations;
    TVectorVector scales;
    bool translated;
    bool rotated;
    bool scaled;

    STrackValues( void ) : times(), translations(), rotations(), scales(), translated( false ), rotated( false ), scaled( false ) {}
};

/*-------------------------------------------------------------------------*/

void
AddValue( STrackValues& values, Float32 time, const OgreV1Names::TOgreV1Bone& bone, const OgreV1Names::TOgreV1TransformKeyFrame& key )
{
    const Ogre::Vector3& translate = key.getTranslate();
    const Ogre::Quaternion& rotation = key.getRotation();
    const Ogre::Vector3& scale = key.getScale();
    values.translated = values.translated || translate != Ogre::Vector3::ZERO;
    values.rotated = values.rotated || rotation != Ogre::Quaternion::IDENTITY;
    values.scaled = values.scaled || scale != Ogre::Vector3::UNIT_SCALE;

    values.times.push_back( time );
    values.translations.push_back( ToMathVector( bone.getInitialPosition() + translate ) );
    values.rotations.push_back( ToMathQuaternion( bone.getInitialOrientation() * rotation ) );
    values.scales.push_back( ToMathVector( bone.getInitialScale() * scale ) );
}

/*-------------------------------------------------------------------------*/

/** Whether the keys of the track can be the keys of a linear track: they span the animation and turn the short way */
bool
ConvertsKeyForKey( const OgreV1Names::TOgreV1Animation& animation, const OgreV1Names::TOgreV1NodeAnimationTrack& track )
{
    if ( OgreV1Names::TOgreV1Animation::IM_LINEAR != animation.getInterpolationMode() )
        return false;
    const unsigned short keyCount = track.getNumKeyFrames();
    if ( 1 == keyCount )
        return true;
    if ( !track.getUseShortestRotationPath() )
        return false;
    const Float32 length = (Float32) animation.getLength();
    if ( fabsf( (Float32) track.getKeyFrame( 0 )->getTime() ) > TimeTolerance ||
         fabsf( (Float32) track.getKeyFrame( keyCount - 1 )->getTime() - length ) > TimeTolerance )
        return false;
    for ( unsigned short k=1; k<keyCount; ++k )
    {
        if ( !( track.getKeyFrame( k )->getTime() > track.getKeyFrame( k - 1 )->getTime() ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
AddTracks( ANIMATION::CAnimationClip& clip, const CORE::CString& boneName, const STrackValues& values, bool uniform, Float32 frameRate )
{
    const UInt32 count = (UInt32) values.times.size();
    const bool constant = 1 == count;
    if ( values.translated )
    {
        ANIMATION::CVectorTrack track;
        const bool set = constant ? track.SetConstant( values.translations[ 0 ] ) :
                         uniform ? track.SetUniform( frameRate, &values.translations[ 0 ], count ) :
                         track.SetKeyedLinear( &values.times[ 0 ], &values.translations[ 0 ], count );
        if ( !set || !clip.AddTranslationTrack( boneName, track ) )
            return false;
    }
    if ( values.rotated )
    {
        ANIMATION::CRotationTrack track;
        const bool set = constant ? track.SetConstant( values.rotations[ 0 ] ) :
                         uniform ? track.SetUniform( frameRate, &values.rotations[ 0 ], count ) :
                         track.SetKeyedLinear( &values.times[ 0 ], &values.rotations[ 0 ], count );
        if ( !set || !clip.AddRotationTrack( boneName, track ) )
            return false;
    }
    if ( values.scaled )
    {
        ANIMATION::CVectorTrack track;
        const bool set = constant ? track.SetConstant( values.scales[ 0 ] ) :
                         uniform ? track.SetUniform( frameRate, &values.scales[ 0 ], count ) :
                         track.SetKeyedLinear( &values.times[ 0 ], &values.scales[ 0 ], count );
        if ( !set || !clip.AddScaleTrack( boneName, track ) )
            return false;
    }
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float32 COgreClipImporter::DefaultBakeRate = 60.0f;

/*-------------------------------------------------------------------------*/

COgreClipImporter::SImportInfo::SImportInfo( void )
    : rotationBlendMode( ANIMATION::ROTATIONBLENDMODE_NLERP )
    , convertedTracks( 0 )
    , bakedTracks( 0 )
    , skippedTracks( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
COgreClipImporter::Import( const OgreV1Names::TOgreV1Animation& animation   ,
                           const OgreV1Names::TOgreV1Skeleton& skeleton     ,
                           ANIMATION::CAnimationClip& out                   ,
                           const ANIMATION::CSkeletonDefinition* definition ,
                           SImportInfo* info                                ,
                           Float32 bakeRate                                 ,
                           CORE::CString* error                             )
{GUCEF_TRACE;

    out.Clear();
    SImportInfo localInfo;
    SImportInfo& result = GUCEF_NULL != info ? *info : localInfo;
    result = SImportInfo();
    result.rotationBlendMode = OgreV1Names::TOgreV1Animation::RIM_SPHERICAL == animation.getRotationInterpolationMode() ? ANIMATION::ROTATIONBLENDMODE_SLERP : ANIMATION::ROTATIONBLENDMODE_NLERP;
    if ( !( bakeRate > 0.0f ) )
        bakeRate = DefaultBakeRate;

    const Float32 length = (Float32) animation.getLength();
    ANIMATION::CAnimationClipInfo& clipInfo = out.GetInfo();
    clipInfo.name = animation.getName();
    clipInfo.duration = length;
    clipInfo.frameRate = 0.0f;
    clipInfo.loop = true;       // as an Ogre AnimationState
    clipInfo.space = ANIMATION::ANIMATIONCLIPSPACE_SKELETON;
    clipInfo.skeletonId = GUCEF_NULL != definition ? definition->GetId() : CORE::CString( skeleton.getName() );
    clipInfo.skeletonHash = GUCEF_NULL != definition ? definition->GetContentHash() : 0;
    clipInfo.source = "ogre-skeleton:" + CORE::CString( skeleton.getName() );

    // the uniform frames of baked tracks: a whole number of frames over the length
    const UInt32 frameIntervals = length > 0.0f ? (UInt32) ceilf( length * bakeRate - TimeTolerance ) : 0;
    const Float32 frameRate = frameIntervals > 0 ? (Float32) frameIntervals / length : bakeRate;

    const OgreV1Names::TOgreV1NodeTrackList& tracks = PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE::GetOgreV1NodeTrackList( animation );
    STrackValues values;
    for ( OgreV1Names::TOgreV1NodeTrackList::const_iterator i = tracks.begin(); i != tracks.end(); ++i )
    {
        const OgreV1Names::TOgreV1NodeAnimationTrack* track = i->second;
        const unsigned short handle = i->first;
        if ( GUCEF_NULL == track || 0 == track->getNumKeyFrames() || handle >= skeleton.getNumBones() )
        {
            ++result.skippedTracks;
            continue;
        }
        const OgreV1Names::TOgreV1Bone& bone = *skeleton.getBone( handle );

        values = STrackValues();
        const bool keyForKey = ConvertsKeyForKey( animation, *track );
        if ( keyForKey )
        {
            for ( unsigned short k=0; k<track->getNumKeyFrames(); ++k )
            {
                const OgreV1Names::TOgreV1TransformKeyFrame* key = track->getNodeKeyFrame( k );
                AddValue( values, (Float32) key->getTime(), bone, *key );
            }
        }
        else
        {
            OgreV1Names::TOgreV1TransformKeyFrame sample( GUCEF_NULL, 0.0f );
            for ( UInt32 f=0; f<=frameIntervals; ++f )
            {
                const Float32 time = f == frameIntervals ? length : (Float32) f / frameRate;
                track->getInterpolatedKeyFrame( animation._getTimeIndex( time ), &sample );
                AddValue( values, time, bone, sample );
            }
        }

        if ( !AddTracks( out, bone.getName(), values, !keyForKey, frameRate ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreClipImporter: the track of bone \"" << bone.getName() << "\" of animation \""
                << animation.getName() << "\" gives no valid track and is skipped" );
            ++result.skippedTracks;
            continue;
        }
        if ( keyForKey )
            ++result.convertedTracks;
        else
            ++result.bakedTracks;
    }
    if ( result.bakedTracks > 0 )
        clipInfo.frameRate = frameRate;

    if ( 0 == result.convertedTracks + result.bakedTracks )
    {
        if ( GUCEF_NULL != error )
            *error = "the animation \"" + CORE::CString( animation.getName() ) + "\" has no track that animates a bone of the skeleton";
        out.Clear();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace GUCEF_ANIMPLUGINOGRE_LINE_NAMESPACE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
