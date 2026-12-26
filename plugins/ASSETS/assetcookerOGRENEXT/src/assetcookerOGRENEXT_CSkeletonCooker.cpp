/*
 *  assetcookerOGRENEXT: Asset converter plugin: the cooker for OgreNext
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

#include "Animation/OgreSkeletonManager.h"
#include "Animation/OgreSkeletonDef.h"

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H
#include "pluginglueOGRENEXT_COgreNextLineLockScope.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLAN_H
#include "assetcookerOGRECOMMON_CSkeletonPlan.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLAN_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CSKELETONPLAN_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CCOOKEDFILEBUFFER_H
#include "assetcookerOGRENEXT_CCookedFileBuffer.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CCOOKEDFILEBUFFER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CCOOKEDFILEBUFFER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H
#include "assetcookerOGRENEXT_COgreNextCookEnvironment.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#include "assetcookerOGRENEXT_COgreNextCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H ? */

#include "assetcookerOGRENEXT_CSkeletonCooker.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using PLUGINGLUE::OGRENEXTCOMMON::TOgreV1Animation;
using PLUGINGLUE::OGRENEXTCOMMON::TOgreV1Bone;
using PLUGINGLUE::OGRENEXTCOMMON::TOgreV1NodeAnimationTrack;
using PLUGINGLUE::OGRENEXTCOMMON::TOgreV1Skeleton;
using PLUGINGLUE::OGRENEXTCOMMON::TOgreV1SkeletonManager;
using PLUGINGLUE::OGRENEXTCOMMON::TOgreV1SkeletonPtr;
using PLUGINGLUE::OGRENEXTCOMMON::TOgreV1SkeletonSerializer;
using PLUGINGLUE::OGRENEXTCOMMON::TOgreV1TransformKeyFrame;

/*-------------------------------------------------------------------------*/

static Ogre::Vector3
ToEngine( const MATH::TFloat32Vector3D& v )
{GUCEF_TRACE;

    return Ogre::Vector3( v.x, v.y, v.z );
}

/*-------------------------------------------------------------------------*/

static Ogre::Quaternion
ToEngine( const MATH::TFloat32Quaternion& q )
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

const TOgreV1SkeletonPtr&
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

    if ( !m_skeleton )
        return;
    PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lineLock;
    if ( GUCEF_NULL != TOgreV1SkeletonManager::getSingletonPtr() )
        TOgreV1SkeletonManager::getSingleton().remove( m_skeleton->getHandle() );
    m_skeleton.reset();
}

/*-------------------------------------------------------------------------*/

void
CSkeletonCooker::Keep( void )
{GUCEF_TRACE;

    m_skeleton.reset();
}

/*-------------------------------------------------------------------------*/

void
CSkeletonCooker::ForgetDefinition( const TOgreV1SkeletonPtr& skeleton )
{GUCEF_TRACE;

    if ( !skeleton || GUCEF_NULL == Ogre::SkeletonManager::getSingletonPtr() )
        return;
    // the manager cannot be asked whether it has a name and throws for one that it does not have: with this it has it
    Ogre::SkeletonManager& definitions = Ogre::SkeletonManager::getSingleton();
    definitions.getSkeletonDef( skeleton.get() );
    definitions.remove( skeleton->getName() );
}

/*-------------------------------------------------------------------------*/

bool
CSkeletonCooker::Build( UInt32 skinIndex, const CORE::CString& resourceName )
{GUCEF_TRACE;

    Destroy();
    OGRECOMMON::CSkeletonPlan plan;
    plan.SetKeyTolerance( m_keyTolerance );
    if ( !plan.Build( m_scene, skinIndex, COgreNextCooker::TargetName, m_report ) )
        return false;
    PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lineLock;
    try
    {
        m_skeleton = std::static_pointer_cast< TOgreV1Skeleton >(
            TOgreV1SkeletonManager::getSingleton().create( resourceName.STL_String(), COgreNextCookEnvironment::ResourceGroupName.STL_String(), true ) );

        const OGRECOMMON::CSkeletonPlan::TBoneVector& bones = plan.GetBones();
        for ( size_t b=0; b<bones.size(); ++b )
        {
            TOgreV1Bone* bone = m_skeleton->createBone( bones[ b ].GetName().STL_String(), (unsigned short) b );
            bone->setPosition( ToEngine( bones[ b ].GetBindingPose().position ) );
            bone->setOrientation( ToEngine( bones[ b ].GetBindingPose().rotation ) );
            bone->setScale( ToEngine( bones[ b ].GetBindingPose().scale ) );
        }
        for ( size_t b=0; b<bones.size(); ++b )
            if ( bones[ b ].GetParent() >= 0 )
                m_skeleton->getBone( (unsigned short) bones[ b ].GetParent() )->addChild( m_skeleton->getBone( (unsigned short) b ) );
        m_skeleton->setBindingPose();

        const OGRECOMMON::CSkeletonPlan::TClipVector& clips = plan.GetClips();
        for ( size_t c=0; c<clips.size(); ++c )
        {
            TOgreV1Animation* animation = m_skeleton->createAnimation( clips[ c ].GetName().STL_String(), clips[ c ].GetLength() );
            animation->setInterpolationMode( TOgreV1Animation::IM_LINEAR );
            const OGRECOMMON::CSkeletonPlanClip::TTrackVector& tracks = clips[ c ].GetTracks();
            for ( size_t t=0; t<tracks.size(); ++t )
            {
                const unsigned short handle = (unsigned short) tracks[ t ].GetBone();
                TOgreV1NodeAnimationTrack* track = animation->createOldNodeTrack( handle, m_skeleton->getBone( handle ) );
                for ( UInt32 k=0; k<tracks[ t ].GetKeyCount(); ++k )
                {
                    TOgreV1TransformKeyFrame* key = track->createNodeKeyFrame( tracks[ t ].GetKeyTime( k ) );
                    key->setTranslate( ToEngine( tracks[ t ].GetKey( k ).position ) );
                    key->setRotation( ToEngine( tracks[ t ].GetKey( k ).rotation ) );
                    key->setScale( ToEngine( tracks[ t ].GetKey( k ).scale ) );
                }
            }
        }
    }
    catch ( const Ogre::Exception& e )
    {
        m_report.AddError( COgreNextCooker::TargetName, m_scene.m_skins[ skinIndex ].name, "the skeleton cannot be built: " + CORE::CString( e.getDescription() ) );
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
    CCookedFileBuffer file;
    try
    {
        PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lineLock;
        TOgreV1SkeletonSerializer serializer;
        serializer.exportSkeleton( m_skeleton.get(), file.OpenStream( vfsPath ), PLUGINGLUE::OGRENEXTCOMMON::OgreV1::SKELETON_VERSION_LATEST, Ogre::Serializer::ENDIAN_LITTLE );
    }
    catch ( const Ogre::Exception& e )
    {
        m_report.AddError( COgreNextCooker::TargetName, vfsPath, "the skeleton cannot be serialised: " + CORE::CString( e.getDescription() ) );
        return false;
    }
    if ( !file.StoreInVfs( vfsPath ) )
    {
        m_report.AddError( COgreNextCooker::TargetName, vfsPath, "the skeleton cannot be written" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
