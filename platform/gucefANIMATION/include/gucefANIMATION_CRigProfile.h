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

#ifndef GUCEF_ANIMATION_CRIGPROFILE_H
#define GUCEF_ANIMATION_CRIGPROFILE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_ANIMATION_CRIGROLE_H
#include "gucefANIMATION_CRigRole.h"
#define GUCEF_ANIMATION_CRIGROLE_H
#endif /* GUCEF_ANIMATION_CRIGROLE_H ? */

#ifndef GUCEF_ANIMATION_CBONEMASKDEFINITION_H
#include "gucefANIMATION_CBoneMaskDefinition.h"
#define GUCEF_ANIMATION_CBONEMASKDEFINITION_H
#endif /* GUCEF_ANIMATION_CBONEMASKDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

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

/**
 *  A rig profile: the roles (semantic bones and chains) of a kind of body, their hierarchy, the directions of the
 *  reference pose, limits, masks, mirror pairs and the alias tables that name the roles.
 *
 *  Roles are added with AddRole() in any order and the profile is then finalised, which checks it and orders the roles
 *  parent-first. The role queries by name and index work on a finalised profile. A profile does not change after it is
 *  shared through TRigProfilePtr.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigProfile : public CORE::CIDataNodeSerializable
{
    public:

    typedef GUCEF::vector< CRigRole > TRoleVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::map< CORE::CString, CBoneMaskDefinition > TMaskMap;
    typedef CORE::CString::StringVector TStringVector;

    /** The value of the format member of the DataNode form (.rigprofile.json) */
    static const char* const FormatName;

    static const UInt32 FormatVersion = 1;

    CORE::CString id;
    CORE::CString displayName;
    CORE::CString spaceUp;                  /**< "+Y" */
    CORE::CString spaceForward;             /**< "+Z" */
    CORE::CString spaceLeft;                /**< "+X" */
    CORE::CString spaceUnits;               /**< "m" */
    CORE::CString referencePose;            /**< the name of the reference pose, "T" for a humanoid */
    CORE::CString heightRole;               /**< the role whose height scales root translation, may be empty */
    CORE::CString rootRole;                 /**< the role that carries the root translation, may be empty */
    TMaskMap masks;                         /**< by mask name */
    TStringVector aliasTableIds;            /**< the alias tables of this profile, the preferred one first */
    CORE::CString muscleTableId;            /**< may be empty */

    CRigProfile( void );

    CRigProfile( const CRigProfile& src );

    virtual ~CRigProfile() GUCEF_VIRTUAL_OVERRIDE;

    CRigProfile& operator=( const CRigProfile& src );

    /** Removes everything */
    void Clear( void );

    /** Appends a role; the profile has to be finalised again */
    void AddRole( const CRigRole& role );

    /** Adds or replaces a mask; its id becomes 'name' and its profile this one */
    void AddMask( const CORE::CString& name, const CBoneMaskDefinition& mask );

    /**
     *  Checks the profile and orders its roles parent-first, keeping the order of adding as far as that allows.
     *  Refused: no id, duplicate or invalid roles, parents that do not exist, cycles, mirror pairs that are not
     *  symmetric, derive, height, root and mask roles that do not exist, invalid masks.
     *
     *  @param problems     receives the reasons of a refusal; they are logged in either case
     */
    bool Finalize( TStringVector* problems = GUCEF_NULL );

    /** True after a successful Finalize() with no role added since */
    bool IsFinalized( void ) const;

    UInt32 GetRoleCount( void ) const;

    /** 'index' must be below GetRoleCount() */
    const CRigRole& GetRole( UInt32 index ) const;

    /** The index of the role, -1 when there is none */
    Int32 FindRole( const CORE::CString& roleId ) const;

    /** -1 for a root role and for an index out of range */
    Int32 GetParentIndex( UInt32 index ) const;

    /** -1 for a role without mirror and for an index out of range */
    Int32 GetMirrorIndex( UInt32 index ) const;

    /** 'out' receives the roles whose parent is 'index', in order */
    void GetChildRoles( UInt32 index, TUInt32Vector& out ) const;

    UInt32 GetRequiredRoleCount( void ) const;

    /** The mask of this name, NULL when there is none */
    const CBoneMaskDefinition* FindMask( const CORE::CString& name ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Reads and finalises a profile. Invalid data fails and leaves this profile unchanged */
    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::map< CORE::CString, UInt32 > TNameToIndexMap;
    typedef GUCEF::vector< Int32 > TInt32Vector;

    TRoleVector m_roles;
    TNameToIndexMap m_nameToIndex;
    TInt32Vector m_parents;
    TInt32Vector m_mirrors;
    bool m_finalized;
};

/*-------------------------------------------------------------------------*/

/** A shared, immutable rig profile */
typedef CORE::CTSharedPtr< const CRigProfile, MT::CMutex > TRigProfilePtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGPROFILE_H ? */
