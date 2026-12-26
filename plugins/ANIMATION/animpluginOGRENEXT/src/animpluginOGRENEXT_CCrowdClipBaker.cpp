/*
 *  animpluginOGRENEXT: GUCEF plugin joining gucefANIMATION and Ogre-Next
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


#ifndef GUCEF_ANIMATION_CMODELSPACEPOSE_H
#include "gucefANIMATION_CModelSpacePose.h"
#define GUCEF_ANIMATION_CMODELSPACEPOSE_H
#endif /* GUCEF_ANIMATION_CMODELSPACEPOSE_H ? */

#ifndef GUCEF_ANIMATION_CSKINNINGPALETTE_H
#include "gucefANIMATION_CSkinningPalette.h"
#define GUCEF_ANIMATION_CSKINNINGPALETTE_H
#endif /* GUCEF_ANIMATION_CSKINNINGPALETTE_H ? */

#ifndef GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#include "gucefANIMATION_CTransformHierarchySolver.h"
#define GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H
#endif /* GUCEF_ANIMATION_CTRANSFORMHIERARCHYSOLVER_H ? */

#include "animpluginOGRENEXT_CCrowdClipBaker.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CCrowdClipBaker::ValuesPerBone;
const UInt32 CCrowdClipBaker::DefaultFrameRate;

/*-------------------------------------------------------------------------*/

CCrowdClipBaker::CCrowdClipBaker( const ANIMATION::TSkeletonDefinitionPtr& skeleton, Float32 frameRate )
    : m_skeleton( skeleton )
    , m_frameRate( frameRate >= 1.0f ? frameRate : 1.0f )
    , m_clips()
    , m_frames()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CCrowdClipBaker::AddClip( const CORE::CString& name, const ANIMATION::CClipBinding& clip, bool isLooped, CORE::CString& problem )
{GUCEF_TRACE;

    if ( m_skeleton.IsNULL() || 0 == m_skeleton->GetBoneCount() )
    {
        problem = "there is no skeleton";
        return false;
    }
    if ( !clip.IsBound() || clip.GetSkeleton().GetPointerAlways() != m_skeleton.GetPointerAlways() )
    {
        problem = "the clip " + name + " is not bound to the skeleton";
        return false;
    }
    if ( FindClip( name ) >= 0 )
    {
        problem = "there is a clip " + name + " already";
        return false;
    }

    const Float32 clipDuration = clip.GetClip()->GetInfo().duration;
    // a clip of one pose has two frames of it
    const Float32 duration = clipDuration > 0.0f ? clipDuration : 1.0f / m_frameRate;
    const UInt32 intervals = (UInt32) ceilf( duration * m_frameRate - 0.001f );
    const CCrowdClip added( name, GetFrameCount(), intervals, duration, isLooped );

    const UInt32 boneCount = GetBoneCount();
    ANIMATION::CClipBinding::SState state;
    clip.PrepareState( state );
    ANIMATION::CPose local( boneCount );
    ANIMATION::CModelSpacePose model( boneCount );
    ANIMATION::CSkinningPalette palette;
    palette.Bind( *m_skeleton );

    const size_t start = m_frames.size();
    const size_t frameSize = (size_t) boneCount * ValuesPerBone;
    m_frames.resize( start + frameSize * ( added.GetIntervalCount() + 1 ) );
    for ( UInt32 f=0; f<=added.GetIntervalCount(); ++f )
    {
        const Float32 time = clipDuration > 0.0f ? clipDuration * (Float32) f / (Float32) added.GetIntervalCount() : 0.0f;
        if ( !clip.Sample( time, state, local ) || !ANIMATION::CTransformHierarchySolver::LocalToModel( *m_skeleton, local, model ) || !palette.Compute( model ) )
        {
            m_frames.resize( start );
            problem = "the clip " + name + " cannot be sampled";
            return false;
        }
        palette.CopyTo3x4Rows( &m_frames[ start + f * frameSize ] );
    }
    m_clips.push_back( added );
    return true;
}

/*-------------------------------------------------------------------------*/

const ANIMATION::TSkeletonDefinitionPtr&
CCrowdClipBaker::GetSkeleton( void ) const
{GUCEF_TRACE;

    return m_skeleton;
}

/*-------------------------------------------------------------------------*/

UInt32
CCrowdClipBaker::GetBoneCount( void ) const
{GUCEF_TRACE;

    return m_skeleton.IsNULL() ? 0 : m_skeleton->GetBoneCount();
}

/*-------------------------------------------------------------------------*/

UInt32
CCrowdClipBaker::GetClipCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_clips.size();
}

/*-------------------------------------------------------------------------*/

const CCrowdClip&
CCrowdClipBaker::GetClip( UInt32 index ) const
{GUCEF_TRACE;

    return m_clips[ index ];
}

/*-------------------------------------------------------------------------*/

Int32
CCrowdClipBaker::FindClip( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t c=0; c<m_clips.size(); ++c )
        if ( m_clips[ c ].GetName() == name )
            return (Int32) c;
    return -1;
}

/*-------------------------------------------------------------------------*/

UInt32
CCrowdClipBaker::GetFrameCount( void ) const
{GUCEF_TRACE;

    return m_clips.empty() ? 0 : m_clips.back().GetFirstFrame() + m_clips.back().GetIntervalCount() + 1;
}

/*-------------------------------------------------------------------------*/

const Float32*
CCrowdClipBaker::GetFrames( void ) const
{GUCEF_TRACE;

    return m_frames.empty() ? GUCEF_NULL : &m_frames[ 0 ];
}

/*-------------------------------------------------------------------------*/

void
CCrowdClipBaker::GetMatrix( Float32 frame, UInt32 bone, Float32* rows ) const
{GUCEF_TRACE;

    const UInt32 before = (UInt32) frame;
    const Float32 part = frame - (Float32) before;
    const size_t frameSize = (size_t) GetBoneCount() * ValuesPerBone;
    const Float32* a = &m_frames[ before * frameSize + (size_t) bone * ValuesPerBone ];
    const Float32* b = a + frameSize;
    for ( UInt32 v=0; v<ValuesPerBone; ++v )
        rows[ v ] = a[ v ] + ( b[ v ] - a[ v ] ) * part;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRENEXT */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
