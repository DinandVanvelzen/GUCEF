/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_MT_COBJECTSCOPELOCK_H
#include "gucefMT_CObjectScopeLock.h"
#define GUCEF_MT_COBJECTSCOPELOCK_H
#endif /* GUCEF_MT_COBJECTSCOPELOCK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONRESOURCELOADER_H
#include "gucefANIMATION_CAnimationResourceLoader.h"
#define GUCEF_ANIMATION_CANIMATIONRESOURCELOADER_H
#endif /* GUCEF_ANIMATION_CANIMATIONRESOURCELOADER_H ? */

#ifndef GUCEF_ANIMATION_CPROCEDURALSETUP_H
#include "gucefANIMATION_CProceduralSetup.h"
#define GUCEF_ANIMATION_CPROCEDURALSETUP_H
#endif /* GUCEF_ANIMATION_CPROCEDURALSETUP_H ? */

#ifndef GUCEF_ANIMATION_CRETARGETER_H
#include "gucefANIMATION_CRetargeter.h"
#define GUCEF_ANIMATION_CRETARGETER_H
#endif /* GUCEF_ANIMATION_CRETARGETER_H ? */

#include "gucefANIMATION_CAnimationBindingCache.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAnimationBindingCache::SKey::SKey( void )
    : first( GUCEF_NULL )
    , second( GUCEF_NULL )
    , third( GUCEF_NULL )
    , profileId()
{
}

/*-------------------------------------------------------------------------*/

bool
CAnimationBindingCache::SKey::operator<( const SKey& other ) const
{
    if ( first != other.first )
        return first < other.first;
    if ( second != other.second )
        return second < other.second;
    if ( third != other.third )
        return third < other.third;
    return profileId < other.profileId;
}

/*-------------------------------------------------------------------------*/

CAnimationBindingCache::CAnimationBindingCache( const CRigProfileRegistry& profiles )
    : m_profiles( profiles )
    , m_lock()
    , m_clipBindings()
    , m_retargetBindings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimationBindingCache::~CAnimationBindingCache()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

bool
CAnimationBindingCache::ObtainRetargetBindingLocked( const CORE::CString& profileId          ,
                                                     const TSkeletonDefinitionPtr& skeleton  ,
                                                     const TRigMappingPtr& mapping           ,
                                                     TRetargetBindingPtr& binding            )
{GUCEF_TRACE;

    binding = TRetargetBindingPtr();
    if ( skeleton.IsNULL() || mapping.IsNULL() )
        return false;

    CORE::CString id = profileId;
    if ( id.IsNULLOrEmpty() && !mapping->bindings.empty() )
        id = mapping->bindings[ 0 ].profileId;

    SKey key;
    key.first = skeleton.GetPointerAlways();
    key.second = mapping.GetPointerAlways();
    key.profileId = id;
    TRetargetMap::iterator i = m_retargetBindings.find( key );
    if ( i != m_retargetBindings.end() )
    {
        binding = (*i).second.binding;
        return true;
    }

    TRetargetBindingPtr made = CRetargeter( m_profiles ).Bind( id, *skeleton, *mapping );
    if ( made.IsNULL() )
        return false;
    SRetargetEntry& entry = m_retargetBindings[ key ];
    entry.skeleton = skeleton;
    entry.mapping = mapping;
    entry.binding = made;
    binding = made;
    return true;
}

/*-------------------------------------------------------------------------*/

TSkeletonDefinitionPtr
CAnimationBindingCache::ObtainSourceSkeletonLocked( const CAnimationClip& clip )
{GUCEF_TRACE;

    if ( ANIMATIONCLIPSPACE_ROLE == clip.GetInfo().space )
        return TSkeletonDefinitionPtr();
    const CORE::CString path = CProceduralSetup::ReadText( clip.GetExtras(), CTranslationRetarget::SourceSkeletonMember );
    if ( path.IsNULLOrEmpty() )
        return TSkeletonDefinitionPtr();
    TSourceSkeletonMap::const_iterator i = m_sourceSkeletons.find( path );
    if ( i != m_sourceSkeletons.end() )
        return (*i).second;
    TSkeletonDefinitionPtr skeleton;
    CORE::CString reason;
    if ( !CAnimationResourceLoader().LoadSkeleton( path, skeleton, &reason ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "AnimationBindingCache: The source skeleton \"" << path << "\" of clip \"" << clip.GetInfo().name <<
            "\" cannot be loaded (" << reason << "); the clip is bound without translation retargeting" );
        skeleton = TSkeletonDefinitionPtr();
    }
    m_sourceSkeletons[ path ] = skeleton;
    return skeleton;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationBindingCache::ObtainRetargetBinding( const CORE::CString& profileId          ,
                                               const TSkeletonDefinitionPtr& skeleton  ,
                                               const TRigMappingPtr& mapping           ,
                                               TRetargetBindingPtr& binding            )
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( &m_lock );
    return ObtainRetargetBindingLocked( profileId, skeleton, mapping, binding );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationBindingCache::ObtainClipBinding( const TAnimationClipPtr& clip            ,
                                           const TSkeletonDefinitionPtr& skeleton   ,
                                           const TRigMappingPtr& mapping            ,
                                           TClipBindingPtr& binding                 )
{GUCEF_TRACE;

    binding = TClipBindingPtr();
    if ( clip.IsNULL() || skeleton.IsNULL() )
        return false;

    const bool roleSpace = ANIMATIONCLIPSPACE_ROLE == clip->GetInfo().space;
    if ( roleSpace && mapping.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationBindingCache: Role space clip \"" << clip->GetInfo().name << "\" needs a mapping" );
        return false;
    }

    MT::CObjectScopeLock lock( &m_lock );

    SKey key;
    key.first = clip.GetPointerAlways();
    key.second = skeleton.GetPointerAlways();
    key.third = roleSpace ? static_cast< const void* >( mapping.GetPointerAlways() ) : GUCEF_NULL;
    TClipMap::iterator i = m_clipBindings.find( key );
    if ( i != m_clipBindings.end() )
    {
        binding = (*i).second.binding;
        return true;
    }

    TRetargetBindingPtr retarget;
    if ( roleSpace && !ObtainRetargetBindingLocked( clip->GetInfo().profileId, skeleton, mapping, retarget ) )
        return false;

    // bound through a pointer to the mutable object, shared as immutable
    CORE::CTSharedPtr< CClipBinding, MT::CMutex > made( GUCEF_NEW CClipBinding() );
    if ( !made.GetPointerAlways()->Bind( clip, skeleton, retarget, ObtainSourceSkeletonLocked( *clip ) ) )
        return false;
    SClipEntry& entry = m_clipBindings[ key ];
    entry.clip = clip;
    entry.skeleton = skeleton;
    if ( roleSpace )
        entry.mapping = mapping;
    entry.binding = TClipBindingPtr( made );
    binding = entry.binding;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationBindingCache::GetClipBindingCount( void ) const
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( &m_lock );
    return static_cast< UInt32 >( m_clipBindings.size() );
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationBindingCache::GetRetargetBindingCount( void ) const
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( &m_lock );
    return static_cast< UInt32 >( m_retargetBindings.size() );
}

/*-------------------------------------------------------------------------*/

void
CAnimationBindingCache::RemoveClip( const TAnimationClipPtr& clip )
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( &m_lock );
    const void* target = clip.GetPointerAlways();
    TClipMap::iterator i = m_clipBindings.begin();
    while ( i != m_clipBindings.end() )
    {
        if ( (*i).first.first == target )
            m_clipBindings.erase( i++ );
        else
            ++i;
    }
}

/*-------------------------------------------------------------------------*/

void
CAnimationBindingCache::RemoveSkeleton( const TSkeletonDefinitionPtr& skeleton )
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( &m_lock );
    const void* target = skeleton.GetPointerAlways();
    TClipMap::iterator i = m_clipBindings.begin();
    while ( i != m_clipBindings.end() )
    {
        if ( (*i).first.second == target )
            m_clipBindings.erase( i++ );
        else
            ++i;
    }
    TRetargetMap::iterator r = m_retargetBindings.begin();
    while ( r != m_retargetBindings.end() )
    {
        if ( (*r).first.first == target )
            m_retargetBindings.erase( r++ );
        else
            ++r;
    }
}

/*-------------------------------------------------------------------------*/

void
CAnimationBindingCache::Clear( void )
{GUCEF_TRACE;

    MT::CObjectScopeLock lock( &m_lock );
    m_clipBindings.clear();
    m_retargetBindings.clear();
    m_sourceSkeletons.clear();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
