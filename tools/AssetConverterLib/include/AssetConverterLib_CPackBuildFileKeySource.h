/*
 *  AssetConverterLib: reads the secrets of a build from files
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDFILEKEYSOURCE_H
#define ASSETCONVERTERLIB_CPACKBUILDFILEKEYSOURCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CSECUREBUFFER_H
#include "gucefCORE_CSecureBuffer.h"
#define GUCEF_CORE_CSECUREBUFFER_H
#endif /* GUCEF_CORE_CSECUREBUFFER_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDKEYSOURCE_H
#include "AssetConverterLib_CIPackBuildKeySource.h"
#define ASSETCONVERTERLIB_CIPACKBUILDKEYSOURCE_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDKEYSOURCE_H ? */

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

class CPackBuildKeyRequest;

/*-------------------------------------------------------------------------*/

/**
 *  Reads secrets from files that only their owner can read (CORE::ReadOwnerOnlyFile(), CORE::ReadMountedSecretFile()). A
 *  name leads to a file by AddKeyFile(), else by the environment variable GUCEF_PACK_KEYFILE_<NAME>.
 *  A file holds 32 bytes, or 64 hexadecimal digits. With a folder for new keys it also has "<name>.key" and, for development
 *  keys, "<name>.devkey" of that folder.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildFileKeySource : public CIPackBuildKeySource
{
    public:

    CPackBuildFileKeySource( void );

    virtual ~CPackBuildFileKeySource() GUCEF_VIRTUAL_OVERRIDE;

    /** A path of the disk, not of the VFS */
    void AddKeyFile( const CORE::CString& name, const CORE::CString& path );

    void SetUseEnvironment( bool useEnvironment );

    /** A folder of the disk outside of any project, made when the first key is kept; empty keeps none, which is the default */
    void SetKeyFolder( const CORE::CString& path );

    /** Letters, digits, '-', '_' and '.', not at the start: what a name can be for a file of the key folder */
    static bool IsFileName( const CORE::CString& name );

    /** "release-signing" gives "GUCEF_PACK_KEYFILE_RELEASE_SIGNING" */
    static CORE::CString MakeEnvironmentName( const CORE::CString& name );

    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual EPackKeyAnswer GetSecret( const CPackBuildKeyRequest& request, CORE::CSecureBuffer& secret, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    virtual EPackKeyAnswer StoreSecret( const CPackBuildKeyRequest& request, const CORE::CSecureBuffer& secret, bool isDevelopment, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsDevelopmentKey( const CPackBuildKeyRequest& request ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CPackBuildFileKeySource( const CPackBuildFileKeySource& src );              /**< not implemented */
    CPackBuildFileKeySource& operator=( const CPackBuildFileKeySource& src );   /**< not implemented */

    CORE::CDataNode m_keyFiles;
    bool m_useEnvironment;
    CORE::CString m_keyFolder;

    /** The path of the file for a name, empty for none */
    CORE::CString FindKeyFile( const CORE::CString& name, bool& isDevelopment ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDFILEKEYSOURCE_H ? */
