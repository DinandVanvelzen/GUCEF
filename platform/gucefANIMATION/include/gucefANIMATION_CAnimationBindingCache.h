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

#ifndef GUCEF_ANIMATION_CANIMATIONBINDINGCACHE_H
#define GUCEF_ANIMATION_CANIMATIONBINDINGCACHE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CCLIPBINDING_H
#include "gucefANIMATION_CClipBinding.h"
#define GUCEF_ANIMATION_CCLIPBINDING_H
#endif /* GUCEF_ANIMATION_CCLIPBINDING_H ? */

#ifndef GUCEF_ANIMATION_CRIGMAPPING_H
#include "gucefANIMATION_CRigMapping.h"
#define GUCEF_ANIMATION_CRIGMAPPING_H
#endif /* GUCEF_ANIMATION_CRIGMAPPING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CRigProfileRegistry;

/*-------------------------------------------------------------------------*/

/**
 *  Shares bindings between the instances that play the same clip on the same skeleton with the same mapping:
 *  clip bindings per (clip, skeleton, mapping) and retarget bindings per (profile, skeleton, mapping). Entries are
 *  keyed by the identity of the shared definitions, which the cache holds on to, so a definition that is replaced
 *  (an edit makes a new object) gets new bindings. Thread-safe; obtaining a binding that is not cached yet allocates.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationBindingCache
{
    public:

    /** 'profiles' must outlive the cache */
    explicit CAnimationBindingCache( const CRigProfileRegistry& profiles );
    ~CAnimationBindingCache();

    /**
     *  @param mapping  required for role space clips, ignored for skeleton space clips
     *  @return false, with 'binding' NULL, when the clip cannot be bound
     */
    bool ObtainClipBinding( const TAnimationClipPtr& clip            ,
                            const TSkeletonDefinitionPtr& skeleton   ,
                            const TRigMappingPtr& mapping            ,
                            TClipBindingPtr& binding                 );

    /** @param profileId empty for the profile of the first binding of the mapping */
    bool ObtainRetargetBinding( const CORE::CString& profileId          ,
                                const TSkeletonDefinitionPtr& skeleton  ,
                                const TRigMappingPtr& mapping           ,
                                TRetargetBindingPtr& binding            );

    UInt32 GetClipBindingCount( void ) const;
    UInt32 GetRetargetBindingCount( void ) const;

    /** Forgets the bindings of a clip; instances that hold them keep them */
    void RemoveClip( const TAnimationClipPtr& clip );

    /** Forgets the bindings of a skeleton and of its mappings */
    void RemoveSkeleton( const TSkeletonDefinitionPtr& skeleton );

    void Clear( void );

    private:

    CAnimationBindingCache( const CAnimationBindingCache& src );                /**< not implemented */
    CAnimationBindingCache& operator=( const CAnimationBindingCache& src );     /**< not implemented */

    struct SKey
    {
        const void* first;          /**< the clip, or the skeleton of a retarget binding */
        const void* second;         /**< the skeleton, or the mapping */
        const void* third;          /**< the mapping, or NULL */
        CORE::CString profileId;    /**< retarget bindings only */
        SKey( void );
        bool operator<( const SKey& other ) const;
    };

    struct SClipEntry
    {
        TAnimationClipPtr clip;
        TSkeletonDefinitionPtr skeleton;
        TRigMappingPtr mapping;
        TClipBindingPtr binding;
    };

    struct SRetargetEntry
    {
        TSkeletonDefinitionPtr skeleton;
        TRigMappingPtr mapping;
        TRetargetBindingPtr binding;
    };

    typedef GUCEF::map< SKey, SClipEntry > TClipMap;
    typedef GUCEF::map< SKey, SRetargetEntry > TRetargetMap;
    typedef GUCEF::map< CORE::CString, TSkeletonDefinitionPtr > TSourceSkeletonMap;

    bool ObtainRetargetBindingLocked( const CORE::CString& profileId          ,
                                      const TSkeletonDefinitionPtr& skeleton  ,
                                      const TRigMappingPtr& mapping           ,
                                      TRetargetBindingPtr& binding            );

    /** The skeleton a clip names in its extras (member "sourceSkeleton"); NULL for none or one that cannot be loaded */
    TSkeletonDefinitionPtr ObtainSourceSkeletonLocked( const CAnimationClip& clip );

    private:

    const CRigProfileRegistry& m_profiles;
    mutable MT::CMutex m_lock;
    TClipMap m_clipBindings;
    TRetargetMap m_retargetBindings;
    TSourceSkeletonMap m_sourceSkeletons;       /**< by path; a path that failed to load is held as NULL */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONBINDINGCACHE_H ? */
