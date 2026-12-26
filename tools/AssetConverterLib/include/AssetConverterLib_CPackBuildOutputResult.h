/*
 *  AssetConverterLib: what became of an output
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDOUTPUTRESULT_H
#define ASSETCONVERTERLIB_CPACKBUILDOUTPUTRESULT_H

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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#include "AssetConverterLib_CPackProjectProblem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H ? */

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

/** what became of an output */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildOutputResult
{
    public:

    CPackBuildOutputResult( void );

    bool IsSuccess( void ) const { return m_success; }
    void SetIsSuccess( bool value ) { m_success = value; }

    /** The name of the output class */
    const CORE::CString& GetKind( void ) const { return m_kind; }
    void SetKind( const CORE::CString& value ) { m_kind = value; }

    /** VFS paths: the pack or its volumes, or the folder */
    const CORE::CString::StringVector& GetFiles( void ) const { return m_files; }
    CORE::CString::StringVector& GetFiles( void ) { return m_files; }

    const CORE::CString& GetMountDescriptionVfsPath( void ) const { return m_mountDescriptionVfsPath; }
    void SetMountDescriptionVfsPath( const CORE::CString& value ) { m_mountDescriptionVfsPath = value; }

    const CORE::CString& GetRootDigest( void ) const { return m_rootDigest; }
    CORE::CString& GetRootDigest( void ) { return m_rootDigest; }
    void SetRootDigest( const CORE::CString& value ) { m_rootDigest = value; }

    const CORE::CString& GetPackId( void ) const { return m_packId; }
    void SetPackId( const CORE::CString& value ) { m_packId = value; }

    UInt32 GetEntryCount( void ) const { return m_entryCount; }
    void SetEntryCount( UInt32 value ) { m_entryCount = value; }

    UInt64 GetContentSize( void ) const { return m_contentSize; }
    void SetContentSize( UInt64 value ) { m_contentSize = value; }

    UInt64 GetPackedSize( void ) const { return m_packedSize; }
    void SetPackedSize( UInt64 value ) { m_packedSize = value; }

    const TPackProjectProblemVector& GetProblems( void ) const { return m_problems; }
    TPackProjectProblemVector& GetProblems( void ) { return m_problems; }

    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    private:

    bool m_success;
    CORE::CString m_kind;
    CORE::CString::StringVector m_files;
    CORE::CString m_mountDescriptionVfsPath;
    CORE::CString m_rootDigest;
    CORE::CString m_packId;
    UInt32 m_entryCount;
    UInt64 m_contentSize;
    UInt64 m_packedSize;
    TPackProjectProblemVector m_problems;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CPackBuildOutputResult > TPackBuildOutputResultVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDOUTPUTRESULT_H ? */
