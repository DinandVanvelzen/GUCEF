/*
 *  AssetConverterLib: writes the staged content of an output as a folder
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDFOLDEROUTPUT_H
#define ASSETCONVERTERLIB_CPACKBUILDFOLDEROUTPUT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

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

class CPackBuildOutputRequest;
class CPackBuildOutputResult;

/*-------------------------------------------------------------------------*/

/**
 *  Writes the files as a plain folder that an application can mount without a pack. A folder is not protected, whatever
 *  the configuration says. A folder with files that has no mount description beside it is not replaced: it is not an output.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildFolderOutput : public CIPackBuildOutput
{
    public:

    CPackBuildFolderOutput( void );

    virtual ~CPackBuildFolderOutput() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool CheckKeys( const CPackBuildOutputRequest& request, TPackProjectProblemVector& problems ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Write( const CPackBuildOutputRequest& request, CPackBuildOutputResult& result ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Verify( const CPackBuildOutputRequest& request, CPackBuildOutputResult& result ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CPackBuildFolderOutput( const CPackBuildFolderOutput& src );              /**< not implemented */
    CPackBuildFolderOutput& operator=( const CPackBuildFolderOutput& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDFOLDEROUTPUT_H ? */
