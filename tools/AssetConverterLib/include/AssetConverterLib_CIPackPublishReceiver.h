/*
 *  AssetConverterLib: takes a publication to an asset store of another machine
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

#ifndef ASSETCONVERTERLIB_CIPACKPUBLISHRECEIVER_H
#define ASSETCONVERTERLIB_CIPACKPUBLISHRECEIVER_H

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

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPUBLISHFILE_H
#include "AssetConverterLib_CPackPublishFile.h"
#define ASSETCONVERTERLIB_CPACKPUBLISHFILE_H
#endif /* ASSETCONVERTERLIB_CPACKPUBLISHFILE_H ? */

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

class CIPackBuildObserver;

/*-------------------------------------------------------------------------*/

/**
 *  The way to an asset store whose storage locations this program cannot write: the store service carries out the publication
 *  (CPackPublishTransfer::Receive()) and gets the files it does not have. Implemented where there is a connection to a store.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CIPackPublishReceiver
{
    public:

    CIPackPublishReceiver( void );

    virtual ~CIPackPublishReceiver();

    /**
     *  Hands the files over, then has the request (CPackPublishTransfer::WriteRequest()) carried out and waits for its answer. No
     *  files for a comparison. False with a code of CPackProjectOperationResult or CPackProjectProblem and the reason; the answer
     *  is what there is of it
     */
    virtual bool Send( const CORE::CDataNode& request, const TPackPublishFileVector& files, CIPackBuildObserver* observer, CORE::CDataNode& answer, CORE::CString& code, CORE::CString& reason ) = 0;

    private:

    CIPackPublishReceiver( const CIPackPublishReceiver& src );              /**< not implemented */
    CIPackPublishReceiver& operator=( const CIPackPublishReceiver& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CIPACKPUBLISHRECEIVER_H ? */
