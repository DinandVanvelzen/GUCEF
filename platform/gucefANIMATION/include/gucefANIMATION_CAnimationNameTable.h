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

#ifndef GUCEF_ANIMATION_CANIMATIONNAMETABLE_H
#define GUCEF_ANIMATION_CANIMATIONNAMETABLE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
 *  A table that gives every distinct name a stable UInt32 id, so hot paths compare and store ids instead of strings
 *  (event names, marker names, curve names). Append-only: a name keeps its id and its storage for the lifetime of the
 *  table. Ids start at 1; InvalidId (0) stands for "no name" and the empty string. Ids are specific to a run: data
 *  files hold the names. The module-wide table is owned by CAnimationGlobal.
 *
 *  GetName() and GetCount() take no lock and are realtime-safe. GetOrAddId() and FindId() lock; they belong to loading
 *  and binding.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationNameTable
{
    public:

    static const UInt32 InvalidId = 0;

    CAnimationNameTable( void );

    ~CAnimationNameTable();

    /** The id of the name, which is added when it is new. InvalidId for the empty string or a full table */
    UInt32 GetOrAddId( const CORE::CString& name );

    /** The id of the name, InvalidId when it is not in the table */
    UInt32 FindId( const CORE::CString& name ) const;

    /** The name of an id, the empty string for InvalidId and unknown ids. The reference stays valid with the table */
    const CORE::CString& GetName( UInt32 id ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The number of names; the ids are 1 .. GetCount() */
    UInt32 GetCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    CAnimationNameTable( const CAnimationNameTable& src );              /**< not implemented */
    CAnimationNameTable& operator=( const CAnimationNameTable& src );   /**< not implemented */

    private:

    /* names are kept in blocks that never move, which is what makes GetName() free of locks */
    static const UInt32 BlockSize = 256;
    static const UInt32 MaxBlocks = 4096;

    typedef GUCEF::map< CORE::CString, UInt32 > TNameToIdMap;

    mutable MT::CMutex m_lock;
    TNameToIdMap m_ids;
    CORE::CString* m_blocks[ MaxBlocks ];
    MT::CTAtomic< UInt32 > m_count;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONNAMETABLE_H ? */
