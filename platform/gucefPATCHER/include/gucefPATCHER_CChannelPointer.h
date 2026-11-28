/*
 *  gucefPATCHER: GUCEF module providing a release distribution and update engine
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

#ifndef GUCEF_PATCHER_CCHANNELPOINTER_H
#define GUCEF_PATCHER_CCHANNELPOINTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_PATCHER_CRELEASEVALIDATIONREPORT_H
#include "gucefPATCHER_CReleaseValidationReport.h"
#define GUCEF_PATCHER_CRELEASEVALIDATIONREPORT_H
#endif /* GUCEF_PATCHER_CRELEASEVALIDATIONREPORT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CReleaseManifest;

/**
 *  The channel pointer (design section 5.1): the small, signed document at <product>/channels/<channel>.json that
 *  names the current release of a channel, by sequence, by the name of its immutable manifest under
 *  <product>/manifests/ and by the SHA-256 of that manifest's bytes. The publisher writes it last, so a half finished
 *  publish is never pointed at.
 */
class GUCEF_PATCHER_EXPORT_CPP CChannelPointer : public CORE::CIDataNodeSerializable
{
    public:

    static const CORE::CString FormatName;          /**< "gucef-patcher-pointer-v1" */

    CORE::CString format;
    CORE::CString product;                          /**< identifier */
    CORE::CString channel;                          /**< identifier */
    UInt64 sequence;                                /**< of the manifest pointed at, at least 1 */
    CORE::CString manifestName;                     /**< relative to <product>/manifests/, a safe relative path */
    CORE::CString manifestSha256;                   /**< of the manifest bytes as published, 64 lower case hex digits */
    UInt64 createdUtc;                              /**< milliseconds since 1970-01-01 UTC */

    CChannelPointer( void );

    CChannelPointer( const CChannelPointer& src );

    virtual ~CChannelPointer();

    CChannelPointer& operator=( const CChannelPointer& src );

    bool operator==( const CChannelPointer& other ) const;

    void Validate( CReleaseValidationReport& report ) const;

    bool IsValid( void ) const;

    /**
     *  Whether a manifest is the one pointed at: the same product, channel and sequence, and the digest of the bytes the
     *  manifest was read from (as fetched, not re-serialised) equals manifestSha256
     */
    bool IsConsistentWith( const CReleaseManifest& manifest, const CORE::CString& manifestBytesSha256 ) const;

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

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CCHANNELPOINTER_H ? */
