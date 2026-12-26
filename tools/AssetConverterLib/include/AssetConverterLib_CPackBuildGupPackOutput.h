/*
 *  AssetConverterLib: writes the staged content of an output as a GUPPACK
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDGUPPACKOUTPUT_H
#define ASSETCONVERTERLIB_CPACKBUILDGUPPACKOUTPUT_H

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

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTAGEDFILE_H
#include "AssetConverterLib_CPackBuildStagedFile.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTAGEDFILE_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTAGEDFILE_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDOUTPUT_H
#include "AssetConverterLib_CIPackBuildOutput.h"
#define ASSETCONVERTERLIB_CIPACKBUILDOUTPUT_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDOUTPUT_H ? */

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

class CPackBuildMountDescription;
class CPackBuildOutputRequest;
class CPackBuildOutputResult;

/*-------------------------------------------------------------------------*/

/**
 *  Writes a pack with CGupPackBuilder: one file, or an index with volumes beside it. The only class of the module that uses
 *  gucefGUPPACK.
 *
 *  A pack with an overlay base holds what differs from the base, which has to be a signed output of this class in the same
 *  folder. Its mount description names the file of the base and has this pack at the end of the patch packs.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildGupPackOutput : public CIPackBuildOutput
{
    public:

    CPackBuildGupPackOutput( void );

    virtual ~CPackBuildGupPackOutput() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool CheckKeys( const CPackBuildOutputRequest& request, TPackProjectProblemVector& problems ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Write( const CPackBuildOutputRequest& request, CPackBuildOutputResult& result ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Verify( const CPackBuildOutputRequest& request, CPackBuildOutputResult& result ) GUCEF_VIRTUAL_OVERRIDE;

    /** 64 hexadecimal digits: the public part of the signing key with this seed of 32 bytes; false without the cipher plugin */
    static bool MakePublicKey( const CORE::CSecureBuffer& seed, CORE::CString& publicKey );

    private:

    /** CompareMounted() with a provider that has the content key, under a name that no other mount uses */
    static bool CompareWithKeys( const CPackBuildMountDescription& description, const CORE::CString& vfsPath, const CPackBuildOutputRequest& request, TPackProjectProblemVector& problems );

    /** The staged content that differs from the base and the paths of the base that are gone */
    static bool CompareWithBase( const CPackBuildMountDescription& baseDescription, const CORE::CString& baseVfsPath, const CPackBuildOutputRequest& request, TPackBuildStagedFileVector& changed, CORE::CString::StringVector& removed, TPackProjectProblemVector& problems );

    CPackBuildGupPackOutput( const CPackBuildGupPackOutput& src );              /**< not implemented */
    CPackBuildGupPackOutput& operator=( const CPackBuildGupPackOutput& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDGUPPACKOUTPUT_H ? */
