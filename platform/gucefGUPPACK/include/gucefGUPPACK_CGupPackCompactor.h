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

#ifndef GUCEF_GUPPACK_CGUPPACKCOMPACTOR_H
#define GUCEF_GUPPACK_CGUPPACKCOMPACTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKLAYERCHAIN_H
#include "gucefGUPPACK_CGupPackLayerChain.h"
#define GUCEF_GUPPACK_CGUPPACKLAYERCHAIN_H
#endif /* GUCEF_GUPPACK_CGUPPACKLAYERCHAIN_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKCOMPACTIONPOLICY_H
#include "gucefGUPPACK_CGupPackCompactionPolicy.h"
#define GUCEF_GUPPACK_CGUPPACKCOMPACTIONPOLICY_H
#endif /* GUCEF_GUPPACK_CGUPPACKCOMPACTIONPOLICY_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKCOMPACTIONDECISION_H
#include "gucefGUPPACK_CGupPackCompactionDecision.h"
#define GUCEF_GUPPACK_CGUPPACKCOMPACTIONDECISION_H
#endif /* GUCEF_GUPPACK_CGUPPACKCOMPACTIONDECISION_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKCOMPACTIONSETTINGS_H
#include "gucefGUPPACK_CGupPackCompactionSettings.h"
#define GUCEF_GUPPACK_CGUPPACKCOMPACTIONSETTINGS_H
#endif /* GUCEF_GUPPACK_CGUPPACKCOMPACTIONSETTINGS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKUPDATEOUTCOME_H
#include "gucefGUPPACK_CGupPackUpdateOutcome.h"
#define GUCEF_GUPPACK_CGUPPACKUPDATEOUTCOME_H
#endif /* GUCEF_GUPPACK_CGUPPACKUPDATEOUTCOME_H ? */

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

typedef CORE::CTSharedPtr< CGupPackLayerChain, MT::CMutex > TGupPackLayerChainPtr;

/**
 *  Compaction: a chain of layers (a base pack and the delta packs above it) becomes one pack of the same logical content,
 *  locally, without a download. The decision to do it is the policy's (Evaluate()), by the number of layers, the share
 *  of the installed size that the layers hold or replace, the share of blocks outside the base, an estimate of the read
 *  amplification and a mount time that the caller measured; the call can also be made by hand.
 *
 *  The new pack is made in the stage of a journal, verified, and moved into place with the crash safe switch of the
 *  updater; in place (no output path) the delta packs of the layers that are given are removed in the same switch, so a
 *  cut compaction is completed or taken back by the next recovery as an update is.
 *
 *  The identity of the version that the new pack is, which a delta that follows applies to (CGupPackVersionId):
 *   - reassembled (the default when the top layer carries the signed index of its result, which is the delta of a
 *     publisher that made its versions as signed packs): the pack that the top layer makes, with the signature of the
 *     publisher. Its signed root, and so its identity, is that of the top version, bit for bit what the top layer
 *     says. Blocks are moved sealed, nothing is signed here and no key is involved. A delta that was made for the
 *     version above the chain applies to the compacted pack as it does to the chain;
 *   - rebuilt (the top layer has no signed index, the settings ask for it, or an entry is to be stored in another way):
 *     the merged content goes through the builder, keeping the chunking mode, the block size, the codecs and the
 *     protection of the base pack unless they are overridden, signed with the key of the settings if there is one. The
 *     pack has the packId, the titleId and the generation of the top version, and its content catalog digest is the
 *     one of the top version, so a delta that names the version by its content (the delta of a publisher that made its
 *     versions from directories) applies to it, by CGupPackPackVersion::Match(). Its signed root is new: a delta that
 *     names the top version by a signed root of the publisher does not apply to a rebuilt pack, which is why the default
 *     reassembles when it can.
 *  A compaction reads the layers and the base through the chain, which is released before the switch and cannot be used
 *  afterwards.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackCompactor
{
    public:

    /** the figures of the chain, the policy's decision on them and why; changes nothing */
    static void Evaluate( const CGupPackLayerChain& chain                    ,
                          const CGupPackCompactionPolicy& policy             ,
                          UInt32 measuredMountMilliseconds                   ,
                          CGupPackCompactionDecision& decision               );

    /**
     *  Makes one pack of the chain.
     *  @param chain a built chain with at least one layer
     *  @param basePackPath the index file of the base pack of the chain
     *  @param outputPackPath where the new pack is made; empty to replace the base pack and remove the layers
     *  @param layerPaths the files of the delta packs of the layers, in the directory of the base pack: removed in the switch when the base pack is replaced
     */
    static bool Compact( CGupPackLayerChain& chain                           ,
                         const CORE::CString& basePackPath                   ,
                         const CORE::CString& outputPackPath                 ,
                         const GUCEF::vector< CORE::CString >& layerPaths    ,
                         const CGupPackCompactionSettings& settings          ,
                         CGupPackUpdateOutcome& outcome                      );

    /** Compact() as a task of the task manager */
    static CORE::CFutureResult CompactAsync( const TGupPackLayerChainPtr& chain                   ,
                                             const CORE::CString& basePackPath                    ,
                                             const CORE::CString& outputPackPath                  ,
                                             const GUCEF::vector< CORE::CString >& layerPaths     ,
                                             const CGupPackCompactionSettings& settings           ,
                                             TGupPackUpdateOutcomePtr& outcome                    );

    private:

    CGupPackCompactor( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKCOMPACTOR_H ? */
