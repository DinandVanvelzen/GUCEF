/*
 *  AssetConverterLib: the reference codecs by name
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDREFERENCECODECREGISTRY_H
#define ASSETCONVERTERLIB_CPACKBUILDREFERENCECODECREGISTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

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

#ifndef ASSETCONVERTERLIB_CIPACKBUILDREFERENCECODEC_H
#include "AssetConverterLib_CIPackBuildReferenceCodec.h"
#define ASSETCONVERTERLIB_CIPACKBUILDREFERENCECODEC_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDREFERENCECODEC_H ? */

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

typedef GUCEF::vector< TIPackBuildReferenceCodecPtr > TPackBuildReferenceCodecVector;

/**
 *  The reference codecs by name. Of two codecs with one name the last one registered is the one used. Owned by
 *  CAssetConverterGlobal; safe to use from several threads.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildReferenceCodecRegistry
{
    public:

    CPackBuildReferenceCodecRegistry( void );

    ~CPackBuildReferenceCodecRegistry();

    void RegisterBuiltIns( void );

    void Register( const TIPackBuildReferenceCodecPtr& codec );

    bool Unregister( const TIPackBuildReferenceCodecPtr& codec );

    /** NULL when there is none */
    TIPackBuildReferenceCodecPtr Find( const CORE::CString& name ) const;

    private:

    CPackBuildReferenceCodecRegistry( const CPackBuildReferenceCodecRegistry& src );              /**< not implemented */
    CPackBuildReferenceCodecRegistry& operator=( const CPackBuildReferenceCodecRegistry& src );   /**< not implemented */

    mutable MT::CMutex m_lock;
    TPackBuildReferenceCodecVector m_codecs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDREFERENCECODECREGISTRY_H ? */
