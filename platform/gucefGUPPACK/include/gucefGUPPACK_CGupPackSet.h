/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

#ifndef GUCEF_GUPPACK_CGUPPACKSET_H
#define GUCEF_GUPPACK_CGUPPACKSET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_CGUPPACKREADER_H
#include "gucefGUPPACK_CGupPackReader.h"
#define GUCEF_GUPPACK_CGUPPACKREADER_H
#endif /* GUCEF_GUPPACK_CGUPPACKREADER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A chain of packs that serve one tree of paths: a base and the patch packs that were made for it, in the order of
 *  the chain (spec section 8.8). A path is served by the latest pack that has it, and a tombstone in a patch pack
 *  hides the entry of the packs before it. The order is the order of the chain, never an order that a pack asks for.
 *
 *  A patch pack is accepted only when it is verified (signed, and the signature is checked against the trust anchors
 *  of the policy), binds the pack before it by pack id and by the exact root digest, is of the same title and channel,
 *  is of a later generation, and has a pack id that no other pack of the set has.
 *
 *  Every entry of every pack of the set has a global entry id, which is what the archive hands around.
 *  Not thread safe while packs are added; read only afterwards.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackSet
{
    public:

    CGupPackSet( void );
    ~CGupPackSet();

    /** adds the next pack of the chain, the first one is the base. False with the reason in 'error' if it does not belong to the chain */
    bool Add( const TGupPackReaderPtr& reader, CORE::CString& error );

    void Clear( void );

    UInt32 GetPackCount( void ) const;
    const TGupPackReaderPtr& GetReader( UInt32 pack ) const;

    /** the number of entries of all packs together, which is the range of the global entry ids */
    UInt32 GetTotalEntryCount( void ) const;

    const CGupPackIndex& GetIndexOf( UInt32 globalId ) const;
    const SGupPackEntry& GetEntry( UInt32 globalId ) const;

    /** the reader that has the entry and the number of the entry in its index */
    TGupPackReaderPtr GetReaderOf( UInt32 globalId, UInt32& localEntry ) const;

    /** the global id of the entry that serves a path: the one of the latest pack that has the path. It can be a tombstone or a directory */
    bool Resolve( const CORE::CString& canonicalPath, UInt32& globalId ) const;

    /**
     *  The global id of the file that serves a path as a consumer writes it (a leading slash and either separator are
     *  accepted, spec section 5 gives the canonical form). False when nothing serves the path, and for the entries that
     *  are not files: a tombstone and a directory.
     */
    bool ResolveFile( const CORE::CString& path, UInt32& globalId ) const;

    /** the global ids of the entries that are not hidden by a later pack, in the order of the chain from the latest pack down; entries without a name are left out */
    void GetVisibleEntries( GUCEF::vector< UInt32 >& globalIds ) const;

    private:

    CGupPackSet( const CGupPackSet& src );
    CGupPackSet& operator=( const CGupPackSet& src );

    bool Locate( UInt32 globalId, UInt32& pack, UInt32& entry ) const;

    private:

    GUCEF::vector< TGupPackReaderPtr > m_packs;
    GUCEF::vector< UInt32 > m_base;         /**< the first global id of every pack, and the total at the end */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKSET_H ? */
