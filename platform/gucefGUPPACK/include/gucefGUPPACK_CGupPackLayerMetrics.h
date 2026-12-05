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

#ifndef GUCEF_GUPPACK_CGUPPACKLAYERMETRICS_H
#define GUCEF_GUPPACK_CGUPPACKLAYERMETRICS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUPPACK_ETYPES_H
#include "gucefGUPPACK_ETypes.h"
#define GUCEF_GUPPACK_ETYPES_H
#endif /* GUCEF_GUPPACK_ETYPES_H ? */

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
 *  What a chain of layers costs, the figures that the compaction policy decides on. Gathered by CGupPackLayerChain::GetMetrics().
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackLayerMetrics
{
    public:

    CGupPackLayerMetrics( void );

    ~CGupPackLayerMetrics();

    /** the number of delta packs above the base */
    UInt32 GetLayerCount( void ) const;
    void SetLayerCount( UInt32 value );

    /** the size of the base pack: the index file and its volumes */
    UInt64 GetBaseBytes( void ) const;
    void SetBaseBytes( UInt64 value );

    /** the size of all the delta pack files together */
    UInt64 GetDeltaBytes( void ) const;
    void SetDeltaBytes( UInt64 value );

    /** the size of the content that the layers replace or delete, which stays in the layers below until they are compacted */
    UInt64 GetReplacedBytes( void ) const;
    void SetReplacedBytes( UInt64 value );

    /** the files of the merged tree */
    UInt32 GetFileCount( void ) const;
    void SetFileCount( UInt32 value );

    /** the files of the merged tree whose content a layer gives */
    UInt32 GetChangedFileCount( void ) const;
    void SetChangedFileCount( UInt32 value );

    /** the blocks of the content of those files */
    UInt64 GetChangedBlockCount( void ) const;
    void SetChangedBlockCount( UInt64 value );

    /** of those blocks, the ones that lie in a delta pack and not in the base pack */
    UInt64 GetBlocksOutsideBase( void ) const;
    void SetBlocksOutsideBase( UInt64 value );

    /** for every changed file the number of different layers that hold its blocks, added up */
    UInt64 GetLayersTouchedTotal( void ) const;
    void SetLayersTouchedTotal( UInt64 value );

    /** the size of what is installed: the base and all the delta packs */
    UInt64 GetInstalledBytes( void ) const;

    /** the delta packs as a share of the base pack, in percent */
    UInt32 GetDeltaPercentOfBase( void ) const;

    /** the share of the base that the layers replace or delete, in percent */
    UInt32 GetReplacedPercentOfBase( void ) const;

    /** the share of the blocks of changed files that lie outside the base, in percent */
    UInt32 GetOutsideBasePercent( void ) const;

    /** the estimate of the read amplification: the layers that a read of a changed file touches on average, in hundredths (100 = one layer) */
    UInt32 GetReadAmplificationHundredths( void ) const;

    private:

    UInt32 m_layerCount;
    UInt64 m_baseBytes;
    UInt64 m_deltaBytes;
    UInt64 m_replacedBytes;
    UInt32 m_fileCount;
    UInt32 m_changedFileCount;
    UInt64 m_changedBlockCount;
    UInt64 m_blocksOutsideBase;
    UInt64 m_layersTouchedTotal;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKLAYERMETRICS_H ? */
