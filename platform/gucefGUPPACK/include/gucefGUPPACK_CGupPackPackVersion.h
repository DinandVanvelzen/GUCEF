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

#ifndef GUCEF_GUPPACK_CGUPPACKPACKVERSION_H
#define GUCEF_GUPPACK_CGUPPACKPACKVERSION_H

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
 *  Finds the logical identity of the version that an installed pack is (see CGupPackVersionId): the digest of the signed
 *  root for a signed pack, the content catalog digest for a pack that is not signed. The identity does not depend on
 *  how the pack is laid out in files, which is what lets a compacted pack take the deltas of the pack it was made from.
 *
 *  A signed pack has two logical identities: the digest of its signed root, and the content catalog digest of what it
 *  holds. A delta that a publisher made from two directories names versions by the content catalog digest, a delta made
 *  from two signed packs names them by the signed root. Match() accepts either, so that a pack that was built again from
 *  the same content (a compaction) takes the deltas of the version it stands for.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackPackVersion
{
    public:

    /**
     *  @param useWorkers the content digests that an unsigned pack needs are made on the workers of the library
     *  @param error why the identity cannot be found
     */
    static bool Resolve( const TGupPackReaderPtr& reader   ,
                         const CORE::CString& description  ,
                         bool useWorkers                   ,
                         CGupPackVersionId& id             ,
                         CORE::CString& error              );

    /** the identity of a pack by its content catalog digest, also for a pack that is signed; reads all the content of the pack */
    static bool ResolveCatalog( const TGupPackReaderPtr& reader   ,
                                const CORE::CString& description  ,
                                bool useWorkers                   ,
                                CGupPackVersionId& id             ,
                                CORE::CString& error              );

    /**
     *  Whether the delta applies to the pack, by either identity of the pack. The content of the pack is only read for the
     *  catalog digest when the delta names its base that way and the pack is signed.
     *  @param identity the identity of the pack that the check was made with: the one that matched, or the one that is the best explanation of the refusal
     *  @param reason the words for a refusal
     */
    static CGupPackDeltaReader::EBaseCheck Match( const CGupPackDeltaReader& delta ,
                                                  const TGupPackReaderPtr& reader  ,
                                                  const CORE::CString& description ,
                                                  bool useWorkers                  ,
                                                  CGupPackVersionId& identity      ,
                                                  CORE::CString& reason            );

    private:

    CGupPackPackVersion( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKPACKVERSION_H ? */
