/*
 *  assetcookerOGRE: GUCEF asset converter plugin: the cooker of the intermediate into Ogre 1.x runtime files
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

#include "OgreSkeletonManager.h"
#include "OgreSkeletonSerializer.h"
#include "OgreBone.h"
#include "OgreAnimation.h"
#include "OgreKeyFrame.h"

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#include "assetcookerOGRE_CBufferDataStream.h"
#include "assetcookerOGRE_COgreCookEnvironment.h"

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLAN_H
#include "assetcookerOGRECOMMON_CSkeletonPlan.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLAN_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLAN_H ? */

#include "assetcookerOGRE_CSkeletonCooker.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const SourceName = "ogre";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static Ogre::Vector3
ToOgre( const MATH::TFloat32Vector3D& v )
{GUCEF_TRACE;

    return Ogre::Vector3( v.x, v.y, v.z );
}

/*-------------------------------------------------------------------------*/

static Ogre::Quaternion
ToOgre( const MATH::TFloat32Quaternion& q )
{GUCEF_TRACE;

    return Ogre::Quaternion( q.w, q.x, q.y, q.z );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSkeletonCooker::CSkeletonCooker( const ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
    : m_scene( scene )
    , m_report( report )
    , m_skeleton()
    , m_keyTolerance( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSkeletonCooker::~CSkeletonCooker()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

const Ogre::SkeletonPtr&
CSkeletonCooker::GetSkeleton( void ) const
{GUCEF_TRACE;

    return m_skeleton;
}

/*-------------------------------------------------------------------------*/

void
CSkeletonCooker::SetKeyTolerance( Float32 tolerance )
{GUCEF_TRACE;

    m_keyTolerance = tolerance;
}

/*-------------------------------------------------------------------------*/

void
CSkeletonCooker::Destroy( void )
{GUCEF_TRACE;

    if ( m_skeleton && GUCEF_NULL != Ogre::SkeletonManager::getSingletonPtr() )
        Ogre::SkeletonManager::getSingleton().remove( m_skeleton );
    m_skeleton.reset();
}

/*-------------------------------------------------------------------------*/

void
CSkeletonCooker::Keep( void )
{GUCEF_TRACE;

    m_skeleton.reset();
}

/*-------------------------------------------------------------------------*/

bool
CSkeletonCooker::Build( UInt32 skinIndex, const CORE::CString& resourceName )
{GUCEF_TRACE;

    Destroy();
    OGRECOMMON::CSkeletonPlan plan;
    plan.SetKeyTolerance( m_keyTolerance );
    if ( !plan.Build( m_scene, skinIndex, SourceName, m_report ) )
        return false;
    try
    {
        m_skeleton = Ogre::SkeletonManager::getSingleton().create( resourceName.STL_String(), COgreCookEnvironment::ResourceGroupName.STL_String(), true );

        const OGRECOMMON::CSkeletonPlan::TBoneVector& bones = plan.GetBones();
        for ( size_t b=0; b<bones.size(); ++b )
        {
            Ogre::Bone* bone = m_skeleton->createBone( bones[ b ].GetName().STL_String(), (unsigned short) b );
            bone->setPosition( ToOgre( bones[ b ].GetBindingPose().position ) );
            bone->setOrientation( ToOgre( bones[ b ].GetBindingPose().rotation ) );
            bone->setScale( ToOgre( bones[ b ].GetBindingPose().scale ) );
        }
        for ( size_t b=0; b<bones.size(); ++b )
            if ( bones[ b ].GetParent() >= 0 )
                m_skeleton->getBone( (unsigned short) bones[ b ].GetParent() )->addChild( m_skeleton->getBone( (unsigned short) b ) );
        m_skeleton->setBindingPose();

        const OGRECOMMON::CSkeletonPlan::TClipVector& clips = plan.GetClips();
        for ( size_t c=0; c<clips.size(); ++c )
        {
            Ogre::Animation* animation = m_skeleton->createAnimation( clips[ c ].GetName().STL_String(), clips[ c ].GetLength() );
            animation->setInterpolationMode( Ogre::Animation::IM_LINEAR );
            const OGRECOMMON::CSkeletonPlanClip::TTrackVector& tracks = clips[ c ].GetTracks();
            for ( size_t t=0; t<tracks.size(); ++t )
            {
                const unsigned short handle = (unsigned short) tracks[ t ].GetBone();
                Ogre::NodeAnimationTrack* track = animation->createNodeTrack( handle, m_skeleton->getBone( handle ) );
                for ( UInt32 k=0; k<tracks[ t ].GetKeyCount(); ++k )
                {
                    Ogre::TransformKeyFrame* key = track->createNodeKeyFrame( tracks[ t ].GetKeyTime( k ) );
                    key->setTranslate( ToOgre( tracks[ t ].GetKey( k ).position ) );
                    key->setRotation( ToOgre( tracks[ t ].GetKey( k ).rotation ) );
                    key->setScale( ToOgre( tracks[ t ].GetKey( k ).scale ) );
                }
            }
        }
    }
    catch ( const Ogre::Exception& e )
    {
        m_report.AddError( SourceName, m_scene.m_skins[ skinIndex ].name, "the skeleton cannot be built: " + CORE::CString( e.getDescription() ) );
        Destroy();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSkeletonCooker::Save( const CORE::CString& vfsPath ) const
{GUCEF_TRACE;

    if ( !m_skeleton )
        return false;
    try
    {
        CBufferDataStream* buffer = OGRE_NEW CBufferDataStream();
        Ogre::DataStreamPtr stream( buffer );
        Ogre::SkeletonSerializer serializer;
        serializer.exportSkeleton( m_skeleton.get(), stream, Ogre::SKELETON_VERSION_LATEST, Ogre::Serializer::ENDIAN_LITTLE );
        if ( !buffer->StoreInVfs( vfsPath ) )
        {
            m_report.AddError( SourceName, vfsPath, "the skeleton cannot be written" );
            return false;
        }
    }
    catch ( const Ogre::Exception& e )
    {
        m_report.AddError( SourceName, vfsPath, "the skeleton cannot be serialised: " + CORE::CString( e.getDescription() ) );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
