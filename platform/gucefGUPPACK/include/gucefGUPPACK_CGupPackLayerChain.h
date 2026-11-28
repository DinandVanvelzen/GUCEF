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

#ifndef GUCEF_GUPPACK_CGUPPACKLAYERCHAIN_H
#define GUCEF_GUPPACK_CGUPPACKLAYERCHAIN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_CGUPPACKREADER_H
#include "gucefGUPPACK_CGupPackReader.h"
#define GUCEF_GUPPACK_CGUPPACKREADER_H
#endif /* GUCEF_GUPPACK_CGUPPACKREADER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAREADER_H
#include "gucefGUPPACK_CGupPackDeltaReader.h"
#define GUCEF_GUPPACK_CGUPPACKDELTAREADER_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTAREADER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKLAYERBLOCKSOURCE_H
#include "gucefGUPPACK_CGupPackLayerBlockSource.h"
#define GUCEF_GUPPACK_CGUPPACKLAYERBLOCKSOURCE_H
#endif /* GUCEF_GUPPACK_CGUPPACKLAYERBLOCKSOURCE_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKLAYERENTRY_H
#include "gucefGUPPACK_CGupPackLayerEntry.h"
#define GUCEF_GUPPACK_CGUPPACKLAYERENTRY_H
#endif /* GUCEF_GUPPACK_CGUPPACKLAYERENTRY_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKLAYERMETRICS_H
#include "gucefGUPPACK_CGupPackLayerMetrics.h"
#define GUCEF_GUPPACK_CGUPPACKLAYERMETRICS_H
#endif /* GUCEF_GUPPACK_CGUPPACKLAYERMETRICS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDIRECTORYTREE_H
#include "gucefGUPPACK_CGupPackDirectoryTree.h"
#define GUCEF_GUPPACK_CGUPPACKDIRECTORYTREE_H
#endif /* GUCEF_GUPPACK_CGUPPACKDIRECTORYTREE_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKVERSIONID_H
#include "gucefGUPPACK_CGupPackVersionId.h"
#define GUCEF_GUPPACK_CGUPPACKVERSIONID_H
#endif /* GUCEF_GUPPACK_CGUPPACKVERSIONID_H ? */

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
 *  A pack with an ordered chain of delta packs above it, seen as one tree: the layers of a container image over a file
 *  system. The caller of the merged view never sees the layers.
 *
 *  The rules of the chain:
 *   - Every delta applies to the version below it. The first one is checked against the logical identity of the base pack
 *     (CGupPackPackVersion), every later one against the version that the delta below it makes (CheckBase()), so a chain
 *     is refused when a delta is of another pack, of another generation or of other content than the layer under it.
 *   - An ADD or a CHANGE puts the content of the instruction at the path, whatever lay there; a DELETE is a whiteout that
 *     removes the path; an ATTRIBUTES instruction changes the modification time and nothing else. A path that the layer
 *     below does not have cannot be changed, deleted or have its attributes changed, a path that it has cannot be added,
 *     and a path is never a file in one layer and a directory in another: the chain is refused with the reason.
 *   - The blocks of a file are found by block id in the base pack and in the blocks that the deltas carry, so a read is
 *     served by the layer that holds the block, nothing is copied to put the layers together, and the mount time grows
 *     with the instructions of the layers only.
 *  The identity of the merged tree is that of the version that the top layer makes (GetTopVersion()).
 *
 *  A chain is made by one thread; once built it can be read from several threads.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackLayerChain
{
    public:

    CGupPackLayerChain( void );

    ~CGupPackLayerChain();

    /** forgets the base, the layers and the merged tree */
    void Clear( void );

    /**
     *  Sets the pack that the first delta applies to, and finds its identity. A chain has a base before it has layers.
     *  @param useWorkers the digests that an unsigned base needs are made on the workers
     */
    bool SetBase( const TGupPackReaderPtr& base, bool useWorkers );

    /** puts the next delta on top; refused with the reason in GetErrorMessage() when it does not apply to the version below */
    bool AddLayer( const TGupPackDeltaReaderPtr& delta );

    /** merges the layers into the tree; needed before the tree or the files are used */
    bool Build( void );

    bool IsBuilt( void ) const;

    /** why the last call failed */
    const CORE::CString& GetErrorMessage( void ) const;

    const TGupPackReaderPtr& GetBase( void ) const;

    UInt32 GetLayerCount( void ) const;

    /** the delta of a layer, 0 based: the first delta above the base is 0 */
    const TGupPackDeltaReaderPtr& GetLayer( UInt32 index ) const;

    /** the version of the base pack */
    const CGupPackVersionId& GetBaseVersion( void ) const;

    /** the version that the merged tree is: that of the top layer, or the base when there are no layers */
    const CGupPackVersionId& GetTopVersion( void ) const;

    /** the files and the empty directories of the merged tree, in ascending order of their path */
    UInt32 GetEntryCount( void ) const;

    const CGupPackLayerEntry& GetEntry( UInt32 index ) const;

    bool FindEntry( const CORE::CString& canonicalPath, UInt32& index ) const;

    /** the directories and files of the merged tree, for listing; the entry id of a file is its index in the entries */
    const CGupPackDirectoryTree& GetTree( void ) const;

    /** the content of a file as a seekable read only stream; a NULL pointer with the reason when it cannot be given */
    CORE::IOAccessPtr OpenFile( UInt32 index, CORE::CString* refusal = GUCEF_NULL ) const;

    /** the layer that holds a block of the tree: 0 is the base pack, 1 the first delta above it; false when no layer has it */
    bool FindBlockLayer( const UInt8* blockId32, UInt32& layer ) const;

    /** where the blocks of all the layers come from: the base pack and the blocks of the deltas */
    TGupPackBlockSourcePtr GetBlockSource( void ) const;

    /** the figures that a compaction policy decides on */
    void GetMetrics( CGupPackLayerMetrics& metrics ) const;

    private:

    CGupPackLayerChain( const CGupPackLayerChain& src );
    CGupPackLayerChain& operator=( const CGupPackLayerChain& src );

    typedef GUCEF::map< CORE::CString, CGupPackLayerEntry >  TEntryMap;
    typedef GUCEF::set< CORE::CString >                      TPathSet;

    bool Fail( const CORE::CString& message );
    static bool HasFilesBelow( const TEntryMap& files, const CORE::CString& directory );
    static bool DirectoryExistsIn( const TEntryMap& files, const TPathSet& directories, const CORE::CString& path );
    bool MergeBase( TEntryMap& files, TPathSet& directories );
    bool MergeLayer( UInt32 layer, TEntryMap& files, TPathSet& directories );

    private:

    TGupPackReaderPtr m_base;
    CGupPackVersionId m_baseVersion;
    CGupPackVersionId m_topVersion;
    bool m_haveBase;
    bool m_useWorkers;
    GUCEF::vector< TGupPackDeltaReaderPtr > m_layers;
    GUCEF::vector< CGupPackLayerEntry > m_entries;
    CGupPackDirectoryTree m_tree;
    CORE::CTSharedPtr< CGupPackLayerBlockSource, MT::CMutex > m_blocks;
    UInt64 m_replacedBytes;
    bool m_built;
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

#endif /* GUCEF_GUPPACK_CGUPPACKLAYERCHAIN_H ? */
