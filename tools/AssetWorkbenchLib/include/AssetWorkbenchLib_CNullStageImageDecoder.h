/*
 *  AssetWorkbenchLib: the image decoder that stands in when no stage backend is registered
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

#ifndef ASSETWORKBENCHLIB_CNULLSTAGEIMAGEDECODER_H
#define ASSETWORKBENCHLIB_CNULLSTAGEIMAGEDECODER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CISTAGEIMAGEDECODER_H
#include "AssetWorkbenchLib_CIStageImageDecoder.h"
#define ASSETWORKBENCHLIB_CISTAGEIMAGEDECODER_H
#endif /* ASSETWORKBENCHLIB_CISTAGEIMAGEDECODER_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The image decoder of a workbench without a stage backend: it reads no file and says that no backend is registered */
class ASSETWORKBENCHLIB_PUBLIC_CPP CNullStageImageDecoder : public CIStageImageDecoder
{
    public:

    static CNullStageImageDecoder& GetInstance( void );

    virtual ~CNullStageImageDecoder() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Read( const CORE::CString& vfsPath, CStageDecodedImage& image, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ReadFirstPicture( const CORE::CString& vfsPath, CStageDecodedImage& image, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CNullStageImageDecoder( void );

    CNullStageImageDecoder( const CNullStageImageDecoder& src );
    CNullStageImageDecoder& operator=( const CNullStageImageDecoder& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CNULLSTAGEIMAGEDECODER_H ? */
