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

#ifndef GUCEF_ANIMATION_CRIGALIASTABLE_H
#define GUCEF_ANIMATION_CRIGALIASTABLE_H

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

#ifndef GUCEF_ANIMATION_CRIGPROFILE_H
#include "gucefANIMATION_CRigProfile.h"
#define GUCEF_ANIMATION_CRIGPROFILE_H
#endif /* GUCEF_ANIMATION_CRIGPROFILE_H ? */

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
 *  The names that one naming family (Mixamo, Unreal, Blender, ...) gives the roles of a rig profile.
 *
 *  Aliases are compared with bone names after normalisation (CBoneNameNormalizer), so case, separators, namespaces and
 *  the place of the side letter do not matter, numbers do (one written with leading zeros, as in "spine_01", only matches written that
 *  way, so "Spine1" is left to the other evidence). An alias without a side of a sided role stands for that
 *  side. An alias with '*' is a wildcard pattern over the bone name without its namespace. For a chain role an alias
 *  names the bones of the chain whatever their numbers are. The aliases of a role are in order of preference.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigAliasTable : public CORE::CIDataNodeSerializable
{
    public:

    typedef CORE::CString::StringVector TStringVector;
    typedef GUCEF::map< CORE::CString, TStringVector > TRoleAliasMap;

    /** The value of the format member of the DataNode form (.rigaliases.json) */
    static const char* const FormatName;

    static const UInt32 FormatVersion = 1;

    CORE::CString id;
    CORE::CString profileId;
    TStringVector prefixes;         /**< name prefixes of the family that are cut off before the comparison */
    TRoleAliasMap aliases;          /**< role id to names */
    TStringVector ignore;           /**< wildcard patterns of bones that take no role (IK helpers, leaf ends) */
    TRoleAliasMap derived;          /**< derived role id to names */

    CRigAliasTable( void );

    CRigAliasTable( const CRigAliasTable& src );

    virtual ~CRigAliasTable() GUCEF_VIRTUAL_OVERRIDE;

    CRigAliasTable& operator=( const CRigAliasTable& src );

    /** Appends names to a role; 'names' holds them separated by '|' */
    void AddAliases( const CORE::CString& role, const CORE::CString& names );

    void AddDerivedAliases( const CORE::CString& role, const CORE::CString& names );

    /** An id, a profile and no empty names */
    bool Validate( TStringVector* problems = GUCEF_NULL ) const;

    /** As Validate(), and every role is a role of the profile, the derived ones derived roles */
    bool ValidateAgainst( const CRigProfile& profile, TStringVector* problems = GUCEF_NULL ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Invalid data fails and leaves this table unchanged */
    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    void CollectProblems( const CRigProfile* profile, TStringVector& found ) const;
};

/*-------------------------------------------------------------------------*/

/** A shared, immutable alias table */
typedef CORE::CTSharedPtr< const CRigAliasTable, MT::CMutex > TRigAliasTablePtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGALIASTABLE_H ? */
