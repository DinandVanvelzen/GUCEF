/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONREQUEST_H
#define GUCEF_ASSETSTORE_CASSETREVISIONREQUEST_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISION_H
#include "gucefASSETSTORE_CAssetRevision.h"
#define GUCEF_ASSETSTORE_CASSETREVISION_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISION_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A publication of adjusted revisions of assets of one pack (CIAssetStoreService::PublishRevision()), or the request to make
 *  an earlier revision of assets current again (CIAssetStoreService::SetCurrentRevision()), as a preview or applied.
 *
 *  Per asset an item of 'assets' (a CAssetRevision) carries the asset id, the revision the change was based on in
 *  'parentRevision', and for a publication the complete set of adjustment files of the new revision in 'entries'; for a
 *  make-current request 'revertsTo' names the revision (0: the plain conversion of the original) whose files become current.
 *  The other members of the items are not read.
 *
 *  The content of the entries the service does not hold yet (the preview names them as missing objects) comes with the apply:
 *  remotely as an upload of the files named by their SHA-256 ('uploadId'), in process from a folder that holds them under
 *  their SHA-256 ('sourceVfsFolder', not accepted from a remote caller). An apply carries the digest of its preview.
 *
 *  'caller', 'machine', 'authorDevice' and 'authorClient' say who asks. The host of the remote service sets caller, machine
 *  and authorDevice ("<device name> [<device id>]") from the device whatever the client sent; authorClient is the name the
 *  client reports (the agent or program behind the device), the device name when it reports none.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetRevisionRequest : public CORE::CIDataNodeSerializable
{
    public:

    typedef GUCEF::vector< CAssetRevision > TRevisionVector;

    static const CORE::CString ModePreview;      /**< "preview" */
    static const CORE::CString ModeApply;        /**< "apply" */

    CORE::CString m_mode;
    CORE::CString m_packId;
    CORE::CString m_notes;
    CORE::CString m_groupId;
    TRevisionVector m_assets;
    CORE::CString m_previewDigest;
    CORE::CString m_uploadId;
    CORE::CString m_sourceVfsFolder;
    CORE::CString m_caller;                        /**< "device:<id>", "mcp:<session>", "workbench", ... */
    bool m_machine;                                /**< a machine caller: the author is an agent and the machine limits apply */
    CORE::CString m_authorDevice;
    CORE::CString m_authorClient;

    CAssetRevisionRequest( void );

    virtual ~CAssetRevisionRequest() GUCEF_VIRTUAL_OVERRIDE;

    /** Every member back to its default */
    void Clear( void );

    bool IsApply( void ) const;

    /** The item of the asset, GUCEF_NULL when there is none */
    const CAssetRevision* FindAsset( const CORE::CString& assetId ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETREVISIONREQUEST_H ? */
