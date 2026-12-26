/*
 *  AssetConverterLib: a resolved source of an item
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDSOURCE_H
#define ASSETCONVERTERLIB_CPACKBUILDSOURCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTLINK_H
#include "AssetConverterLib_CPackProjectLink.h"
#define ASSETCONVERTERLIB_CPACKPROJECTLINK_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTLINK_H ? */

#ifndef ASSETCONVERTERLIB_EPACKTYPES_H
#include "AssetConverterLib_EPackTypes.h"
#define ASSETCONVERTERLIB_EPACKTYPES_H
#endif /* ASSETCONVERTERLIB_EPACKTYPES_H ? */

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

/** What a resolver knows about the source of an item on this machine. */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildSource
{
    public:

    CPackBuildSource( void );

    /** The traced link */
    const CPackProjectLink& GetLink( void ) const { return m_link; }
    void SetLink( const CPackProjectLink& value ) { m_link = value; }

    TPackSourceAvailability GetAvailability( void ) const { return m_availability; }
    void SetAvailability( TPackSourceAvailability value ) { m_availability = value; }

    /** Empty when it is not on this machine */
    const CORE::CString& GetOriginalVfsPath( void ) const { return m_originalVfsPath; }
    void SetOriginalVfsPath( const CORE::CString& value ) { m_originalVfsPath = value; }

    /** Of the file as it is */
    const CORE::CString& GetOriginalSha256( void ) const { return m_originalSha256; }
    void SetOriginalSha256( const CORE::CString& value ) { m_originalSha256 = value; }

    UInt64 GetOriginalSize( void ) const { return m_originalSize; }
    void SetOriginalSize( UInt64 value ) { m_originalSize = value; }

    /** The main file of the intermediate, empty for none */
    const CORE::CString& GetIntermediateVfsPath( void ) const { return m_intermediateVfsPath; }
    void SetIntermediateVfsPath( const CORE::CString& value ) { m_intermediateVfsPath = value; }

    /** The intermediate folder of the source pack */
    const CORE::CString& GetIntermediateVfsFolder( void ) const { return m_intermediateVfsFolder; }
    void SetIntermediateVfsFolder( const CORE::CString& value ) { m_intermediateVfsFolder = value; }

    bool IsIntermediateStale( void ) const { return m_intermediateStale; }
    void SetIsIntermediateStale( bool value ) { m_intermediateStale = value; }

    /** Per cook target: "vfsPath", "stale", "settingsHash", "cookerVersion", "resourcePath" */
    const CORE::CDataNode& GetCooked( void ) const { return m_cooked; }
    CORE::CDataNode& GetCooked( void ) { return m_cooked; }
    void SetCooked( const CORE::CDataNode& value ) { m_cooked = value; }

    /** Information */
    const CORE::CString& GetLicence( void ) const { return m_licence; }
    void SetLicence( const CORE::CString& value ) { m_licence = value; }

    /** Whether the asset store said what the licence restricts */
    bool IsLicenceKnown( void ) const { return m_isLicenceKnown; }

    /** The restriction flags of the licence as the asset store has them; not serialised */
    const CORE::CString::StringSet& GetRestrictions( void ) const { return m_restrictions; }
    void SetRestrictions( const CORE::CString::StringSet& value ) { m_restrictions = value; m_isLicenceKnown = true; }

    /** Why it is not available */
    const CORE::CString& GetReason( void ) const { return m_reason; }
    CORE::CString& GetReason( void ) { return m_reason; }
    void SetReason( const CORE::CString& value ) { m_reason = value; }

    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    private:

    CPackProjectLink m_link;
    TPackSourceAvailability m_availability;
    CORE::CString m_originalVfsPath;
    CORE::CString m_originalSha256;
    UInt64 m_originalSize;
    CORE::CString m_intermediateVfsPath;
    CORE::CString m_intermediateVfsFolder;
    bool m_intermediateStale;
    CORE::CDataNode m_cooked;
    CORE::CString m_licence;
    CORE::CString::StringSet m_restrictions;
    bool m_isLicenceKnown;
    CORE::CString m_reason;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CPackBuildSource > TPackBuildSourceVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDSOURCE_H ? */
