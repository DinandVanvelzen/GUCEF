/*
 *  AssetConverterLib: the platform profiles by id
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

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H
#define ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H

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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#include "AssetConverterLib_CPackProjectProblem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILE_H
#include "AssetConverterLib_CPlatformProfile.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILE_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILE_H ? */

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

/**
 *  The platform profiles by id. Of two profiles with one id the last one that was registered is the one used, and the
 *  replacement is logged: shipped profiles load first, those of a project last. The registry of the shipped profiles is
 *  owned by CAssetConverterGlobal; a project works on a copy with its own profiles over it.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPlatformProfileRegistry
{
    public:

    CPlatformProfileRegistry( void );

    ~CPlatformProfileRegistry();

    /**
     *  Registers the profiles that are part of the library, from the folder "platformprofiles" of its data files. Load them
     *  before those of a project, whose profiles then replace them. The JSON codec has to be loaded
     */
    UInt32 LoadShipped( TPackProjectProblemVector& problems );

    /**
     *  Registers every "*.platformprofile.json" of a folder in the order of the names; the number registered. A file that cannot
     *  be read or does not fit the schema gives a problem with its path and is left out
     */
    UInt32 LoadFolder( const CORE::CString& vfsFolder, TPackProjectProblemVector& problems );

    /** Replaces a profile with the same id, which is logged. False without an id */
    bool Register( const CPlatformProfile& profile );

    const CPlatformProfile* Find( const CORE::CString& id ) const;

    /** In the order of the ids */
    void GetIds( CORE::CString::StringVector& ids, bool includeBases ) const;

    void Clear( void );

    private:

    TPlatformProfileVector m_profiles;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H ? */
