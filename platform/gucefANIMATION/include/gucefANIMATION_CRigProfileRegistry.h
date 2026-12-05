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

#ifndef GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H
#define GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROFILE_H
#include "gucefANIMATION_CRigProfile.h"
#define GUCEF_ANIMATION_CRIGPROFILE_H
#endif /* GUCEF_ANIMATION_CRIGPROFILE_H ? */

#ifndef GUCEF_ANIMATION_CRIGALIASTABLE_H
#include "gucefANIMATION_CRigAliasTable.h"
#define GUCEF_ANIMATION_CRIGALIASTABLE_H
#endif /* GUCEF_ANIMATION_CRIGALIASTABLE_H ? */

#ifndef GUCEF_ANIMATION_CRIGSYNONYMTABLE_H
#include "gucefANIMATION_CRigSynonymTable.h"
#define GUCEF_ANIMATION_CRIGSYNONYMTABLE_H
#endif /* GUCEF_ANIMATION_CRIGSYNONYMTABLE_H ? */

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
 *  The rig profiles and alias tables by id, and the synonym table. It starts with the delivered definitions compiled
 *  in (CRigBuiltInData), so the module works without a data mount; files loaded from VFS folders add to them and
 *  replace those with the same id. A definition handed out stays valid after it is replaced. The module's registry is
 *  owned by CAnimationGlobal. Thread-safe.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigProfileRegistry
{
    public:

    typedef CORE::CString::StringVector TStringVector;
    typedef GUCEF::vector< TRigProfilePtr > TProfileVector;
    typedef GUCEF::vector< TRigAliasTablePtr > TAliasTableVector;

    /** The VFS folder applications put their profile files in */
    static const char* const DefaultSearchPath;

    explicit CRigProfileRegistry( bool registerBuiltIns = true );

    ~CRigProfileRegistry();

    /** Adds a profile or replaces the one with its id. Only finalised profiles are taken */
    bool RegisterProfile( const TRigProfilePtr& profile );

    /** Adds a table or replaces the one with its id. Refused: an invalid table, roles its registered profile lacks */
    bool RegisterAliasTable( const TRigAliasTablePtr& table, TStringVector* problems = GUCEF_NULL );

    bool SetSynonymTable( const TRigSynonymTablePtr& table );

    bool UnregisterProfile( const CORE::CString& id );

    bool UnregisterAliasTable( const CORE::CString& id );

    bool TryGetProfile( const CORE::CString& id, TRigProfilePtr& profile ) const;

    bool TryGetAliasTable( const CORE::CString& id, TRigAliasTablePtr& table ) const;

    /** Never NULL, an empty table until one is set */
    TRigSynonymTablePtr GetSynonymTable( void ) const;

    /** The profiles in the order of their first registration */
    void ObtainProfiles( TProfileVector& profiles ) const;

    void ObtainProfileIds( TStringVector& ids ) const;

    void ObtainAliasTableIds( TStringVector& ids ) const;

    /** The tables of a profile: those it lists in their order, then others that name it */
    void ObtainAliasTablesOfProfile( const CRigProfile& profile, TAliasTableVector& tables ) const;

    /**
     *  Registers every *.rigprofile.json, then *.rigaliases.json and *.rigsynonyms.json file at and below a VFS folder.
     *  Files that fail are reported and skipped.
     *
     *  @param loaded       receives the number of definitions registered
     *  @return             false when the folder cannot be listed or a file failed
     */
    bool LoadFromVfsPath( const CORE::CString& path, TStringVector* problems = GUCEF_NULL, UInt32* loaded = GUCEF_NULL );

    /** Writes every registered definition as a file into a writeable VFS folder, for tools and as a start for own ones */
    bool SaveToVfsPath( const CORE::CString& path ) const;

    private:

    CRigProfileRegistry( const CRigProfileRegistry& src );              /**< not implemented */
    CRigProfileRegistry& operator=( const CRigProfileRegistry& src );   /**< not implemented */

    bool LoadFile( const CORE::CString& path, TStringVector& problems );

    private:

    typedef GUCEF::map< CORE::CString, TRigProfilePtr > TProfileMap;
    typedef GUCEF::map< CORE::CString, TRigAliasTablePtr > TAliasTableMap;

    mutable MT::CMutex m_lock;
    TProfileMap m_profiles;
    TStringVector m_profileOrder;
    TAliasTableMap m_aliasTables;
    TRigSynonymTablePtr m_synonyms;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGPROFILEREGISTRY_H ? */
