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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ANIMATION_CBONEMASK_H
#include "gucefANIMATION_CBoneMask.h"
#define GUCEF_ANIMATION_CBONEMASK_H
#endif /* GUCEF_ANIMATION_CBONEMASK_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H
#include "gucefANIMATION_CRigProfileRegistry.h"
#define GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H
#endif /* GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H ? */

#include "gucefANIMATION_CBoneMaskBuilder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** True when a bone received the entry */
static bool
ApplyToBones( const CBoneMaskDefinition::SEntry& entry ,
              const CORE::CString::StringVector& bones ,
              const CSkeletonDefinition& skeleton      ,
              CBoneMask& mask                          )
{GUCEF_TRACE;

    bool applied = false;
    for ( size_t i=0; i<bones.size(); ++i )
    {
        const Int32 bone = skeleton.FindBone( bones[ i ] );
        if ( bone < 0 )
            continue;
        if ( entry.subtree )
        {
            // the subtree of the first bone of a chain holds the rest of the chain
            return mask.SetSubtreeWeight( skeleton, static_cast< UInt32 >( bone ), entry.weight, entry.falloff );
        }
        Float32 weight = entry.weight;
        if ( bones.size() > 1 && i < entry.falloff )
            weight *= static_cast< Float32 >( i + 1 ) / static_cast< Float32 >( entry.falloff + 1 );
        applied = mask.SetWeight( static_cast< UInt32 >( bone ), weight ) || applied;
    }
    return applied;
}

/*-------------------------------------------------------------------------*/

static bool
ApplyRole( const CBoneMaskDefinition::SEntry& entry ,
           const CORE::CString& role                ,
           const CRigMapping::SBinding& binding     ,
           const CRigProfile* profile               ,
           const CSkeletonDefinition& skeleton      ,
           CBoneMask& mask                          )
{GUCEF_TRACE;

    CRigMapping::TRoleToBoneMap::const_iterator r = binding.roles.find( role );
    if ( r != binding.roles.end() )
    {
        CORE::CString::StringVector bones;
        bones.push_back( (*r).second );
        return ApplyToBones( entry, bones, skeleton, mask );
    }
    CRigMapping::TChainMap::const_iterator c = binding.chains.find( role );
    if ( c != binding.chains.end() )
        return ApplyToBones( entry, (*c).second, skeleton, mask );

    // not mapped: a subtree continues at the roles below
    if ( !entry.subtree || GUCEF_NULL == profile )
        return false;
    const Int32 index = profile->FindRole( role );
    if ( index < 0 )
        return false;
    CRigProfile::TUInt32Vector children;
    profile->GetChildRoles( static_cast< UInt32 >( index ), children );
    bool applied = false;
    for ( size_t i=0; i<children.size(); ++i )
        applied = ApplyRole( entry, profile->GetRole( children[ i ] ).id, binding, profile, skeleton, mask ) || applied;
    return applied;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBoneMaskBuilder::CBoneMaskBuilder( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CBoneMaskBuilder::Apply( const CBoneMaskDefinition& definition , const CSkeletonDefinition& skeleton ,
                         const CRigMapping* mapping            , const CRigProfileRegistry* profiles ,
                         CBoneMask& mask                       , SReport& report                     ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<definition.include.size(); ++i )
    {
        const CBoneMaskDefinition::SEntry& entry = definition.include[ i ];
        bool applied = false;
        if ( !entry.bone.IsNULLOrEmpty() )
        {
            CORE::CString::StringVector bones;
            bones.push_back( entry.bone );
            applied = ApplyToBones( entry, bones, skeleton, mask );
        }
        else
        if ( GUCEF_NULL != mapping )
        {
            for ( size_t b=0; b<mapping->bindings.size(); ++b )
            {
                const CRigMapping::SBinding& binding = mapping->bindings[ b ];
                if ( !definition.profileId.IsNULLOrEmpty() && !( binding.profileId == definition.profileId ) )
                    continue;
                TRigProfilePtr profile;
                if ( GUCEF_NULL != profiles )
                    profiles->TryGetProfile( binding.profileId, profile );
                applied = ApplyRole( entry, entry.role, binding, profile.IsNULL() ? GUCEF_NULL : profile.GetPointerAlways(), skeleton, mask ) || applied;
            }
        }

        if ( applied )
            ++report.resolvedEntries;
        else
            report.unresolved.push_back( entry.bone.IsNULLOrEmpty() ? entry.role : entry.bone );
    }
}

/*-------------------------------------------------------------------------*/

bool
CBoneMaskBuilder::Build( const CBoneMaskDefinition& definition ,
                         const CSkeletonDefinition& skeleton   ,
                         CBoneMask& mask                       ,
                         const CRigMapping* mapping            ,
                         const CRigProfileRegistry* profiles   ,
                         SReport* report                       ) const
{GUCEF_TRACE;

    CORE::CString problem;
    if ( !definition.Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BoneMaskBuilder: Invalid " << problem );
        return false;
    }
    mask.Reset( skeleton.GetBoneCount(), 0.0f );
    SReport result;
    Apply( definition, skeleton, mapping, profiles, mask, result );
    if ( GUCEF_NULL != report )
        *report = result;
    return definition.include.empty() || result.resolvedEntries > 0;
}

/*-------------------------------------------------------------------------*/

bool
CBoneMaskBuilder::BuildProfileMask( const CORE::CString& maskName       ,
                                    const CSkeletonDefinition& skeleton ,
                                    const CRigMapping& mapping          ,
                                    const CRigProfileRegistry& profiles ,
                                    CBoneMask& mask                     ,
                                    SReport* report                     ) const
{GUCEF_TRACE;

    mask.Reset( skeleton.GetBoneCount(), 0.0f );
    SReport result;
    bool found = false;
    for ( size_t i=0; i<mapping.bindings.size(); ++i )
    {
        TRigProfilePtr profile;
        if ( !profiles.TryGetProfile( mapping.bindings[ i ].profileId, profile ) )
            continue;
        const CBoneMaskDefinition* definition = profile->FindMask( maskName );
        if ( GUCEF_NULL == definition )
            continue;
        found = true;
        Apply( *definition, skeleton, &mapping, &profiles, mask, result );
    }
    if ( !found )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BoneMaskBuilder: No profile of the mapping of \"" << mapping.skeletonPath << "\" has a mask \"" << maskName << "\"" );
    if ( GUCEF_NULL != report )
        *report = result;
    return found && result.resolvedEntries > 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
