/*
 *  AssetConverterLib: an entry of the build cache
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDCACHEENTRY_H
#define ASSETCONVERTERLIB_CPACKBUILDCACHEENTRY_H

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

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEPRESULT_H
#include "AssetConverterLib_CPackBuildStepResult.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEPRESULT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEPRESULT_H ? */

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

/** an entry of the build cache */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildCacheEntry
{
    public:

    CPackBuildCacheEntry( void );

    const CORE::CString& GetKey( void ) const { return m_key; }
    void SetKey( const CORE::CString& value ) { m_key = value; }

    const CORE::CString& GetVfsFolder( void ) const { return m_vfsFolder; }
    CORE::CString& GetVfsFolder( void ) { return m_vfsFolder; }
    void SetVfsFolder( const CORE::CString& value ) { m_vfsFolder = value; }

    /** An attribute per file, relative to the folder: its SHA-256 */
    const CORE::CDataNode& GetFiles( void ) const { return m_files; }
    CORE::CDataNode& GetFiles( void ) { return m_files; }
    void SetFiles( const CORE::CDataNode& value ) { m_files = value; }

    const CORE::CDataNode& GetKeyParts( void ) const { return m_keyParts; }
    void SetKeyParts( const CORE::CDataNode& value ) { m_keyParts = value; }

    const CPackBuildStepResult& GetResult( void ) const { return m_result; }
    CPackBuildStepResult& GetResult( void ) { return m_result; }
    void SetResult( const CPackBuildStepResult& value ) { m_result = value; }

    UInt64 GetSizeInBytes( void ) const { return m_sizeInBytes; }
    void SetSizeInBytes( UInt64 value ) { m_sizeInBytes = value; }

    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    private:

    CORE::CString m_key;
    CORE::CString m_vfsFolder;
    CORE::CDataNode m_files;
    CORE::CDataNode m_keyParts;
    CPackBuildStepResult m_result;
    UInt64 m_sizeInBytes;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CPackBuildCacheEntry > TPackBuildCacheEntryVector;
typedef GUCEF::map< CORE::CString, CPackBuildCacheEntry > TPackBuildStepOutputMap;   /**< the results of the steps of a plan by the id of the step */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDCACHEENTRY_H ? */
