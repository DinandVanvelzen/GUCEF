/*
 *  AssetConverterLib: the records of the pack index for the animation clips of a conversion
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

#ifndef ASSETCONVERTERLIB_CPACKINDEXCLIPRECORDS_H
#define ASSETCONVERTERLIB_CPACKINDEXCLIPRECORDS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CPACKINDEXDOCUMENT_H
#include "AssetConverterLib_CPackIndexDocument.h"
#define ASSETCONVERTERLIB_CPACKINDEXDOCUMENT_H
#endif /* ASSETCONVERTERLIB_CPACKINDEXDOCUMENT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The resources of kind "animation-clip" of a pack index. A clip is no file of
 *  the pack but one that a conversion wrote: its path is that of the clip file relative to the intermediate (as in its
 *  "outputs"), and its relation "dependsOn" names the asset it was converted from. The statistics are "lengthS",
 *  "frameRate", "tracks", "skeleton", "clipSpace" (role, skeleton), "rigProfile", "loop", "rootMotion", "additive" and
 *  "sourceAssetId", and "muscleDecode" (avatarLimits, defaultLimits) for a clip decoded from muscle space, whose
 *  "skeleton" is empty; the tag paths of a clip are among the tags of the record. The records are made from the "rig" /
 *  "animation" facts of the sidecar of the asset.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackIndexClipRecords
{
    public:

    static const CORE::CString Kind;            /**< "animation-clip": the kind and the store kind of the records */
    static const CORE::CString SourceRelation;  /**< "dependsOn" */

    static bool IsClip( const CPackIndexResource& resource );

    /** The path in the pack of the asset a clip record came from; empty for another record */
    static CORE::CString GetSourcePath( const CPackIndexResource& resource );

    /** Appends the records of the clips the sidecar of 'source' lists; clip files that are not there are left out */
    static void FromSidecar( const CORE::CDataNode& sidecar                  ,
                             const CPackIndexResource& source                ,
                             const CORE::CString& intermediateDir            ,
                             const CORE::CString& idBase                     ,
                             CPackIndexResource::TResourceVector& records    );

    /** Takes the clip records of the assets in 'sources' out of the document and adds 'records' */
    static void Replace( CPackIndexDocument& document                           ,
                         const CORE::CString::StringSet& sources                ,
                         const CPackIndexResource::TResourceVector& records     );

    private:

    CPackIndexClipRecords( void );
    ~CPackIndexClipRecords();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKINDEXCLIPRECORDS_H ? */
