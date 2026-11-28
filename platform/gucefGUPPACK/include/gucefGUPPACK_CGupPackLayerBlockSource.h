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

#ifndef GUCEF_GUPPACK_CGUPPACKLAYERBLOCKSOURCE_H
#define GUCEF_GUPPACK_CGUPPACKLAYERBLOCKSOURCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_IGUPPACKBLOCKSOURCE_H
#include "gucefGUPPACK_IGupPackBlockSource.h"
#define GUCEF_GUPPACK_IGUPPACKBLOCKSOURCE_H
#endif /* GUCEF_GUPPACK_IGUPPACKBLOCKSOURCE_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKREADER_H
#include "gucefGUPPACK_CGupPackReader.h"
#define GUCEF_GUPPACK_CGUPPACKREADER_H
#endif /* GUCEF_GUPPACK_CGUPPACKREADER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAREADER_H
#include "gucefGUPPACK_CGupPackDeltaReader.h"
#define GUCEF_GUPPACK_CGUPPACKDELTAREADER_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTAREADER_H ? */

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
 *  The blocks of a pack and of the delta packs that are laid over it, found by block id: the block table of the base
 *  pack, and the blocks that each delta carries. Layer 0 is the base pack, layer 1 the first delta, and so on in the
 *  order of the chain. A block that a delta refers to is a block of the version below it, which is always a block of the
 *  base or one that a lower delta carries, so one lookup by id serves the whole chain.
 *  Call Prepare() after the last layer was added and before the source is used from several threads.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackLayerBlockSource : public IGupPackBlockSource
{
    public:

    CGupPackLayerBlockSource( void );

    virtual ~CGupPackLayerBlockSource() GUCEF_VIRTUAL_OVERRIDE;

    /** the pack that the first delta applies to; a NULL pointer when the chain has no pack below it */
    void SetBase( const TGupPackReaderPtr& base );

    /** adds the next delta of the chain on top */
    void AddLayer( const TGupPackDeltaReaderPtr& delta );

    /** sorts the lookup table; to be called before the source is shared */
    void Prepare( void );

    /** the number of deltas that were added */
    UInt32 GetLayerCount( void ) const;

    /** the blocks that the layer holds: those of the base pack for layer 0, those that the delta carries otherwise */
    UInt32 GetBlockCountOfLayer( UInt32 layer ) const;

    /** the layer that holds the block, and the block in it: its index in the block table of the pack, or the row of the new block table of the delta */
    bool GetProvider( const UInt8* blockId32, UInt32& layer, UInt32& index ) const;

    virtual bool HasBlock( const UInt8* blockId32 ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ReadStored( const UInt8* blockId32, CORE::CDynamicBuffer& stored ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ReadPlain( const UInt8* blockId32, CORE::CDynamicBuffer& plain ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetErrorMessage( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void ReleaseFiles( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CGupPackLayerBlockSource( const CGupPackLayerBlockSource& src );
    CGupPackLayerBlockSource& operator=( const CGupPackLayerBlockSource& src );

    struct SEntry
    {
        UInt8 id[ 32 ];
        UInt32 layer;
        UInt32 index;
    };

    static bool EntryLess( const SEntry& a, const SEntry& b );

    const SEntry* Find( const UInt8* blockId32 ) const;

    private:

    TGupPackReaderPtr m_base;
    GUCEF::vector< TGupPackDeltaReaderPtr > m_layers;
    GUCEF::vector< SEntry > m_entries;
    GUCEF::vector< UInt32 > m_layerBlockCounts;
    bool m_prepared;
    CORE::CString m_error;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKLAYERBLOCKSOURCE_H ? */
