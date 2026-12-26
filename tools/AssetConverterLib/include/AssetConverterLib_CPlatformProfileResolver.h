/*
 *  AssetConverterLib: the effective values of a platform profile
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

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H
#define ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CVARIANT_H
#include "gucefCORE_CVariant.h"
#define GUCEF_CORE_CVARIANT_H
#endif /* GUCEF_CORE_CVARIANT_H ? */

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

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILEVALUE_H
#include "AssetConverterLib_CPlatformProfileValue.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILEVALUE_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILEVALUE_H ? */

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

class CPackProjectPlacement;
class CPackProjectVariant;
class CPlatformProfile;
class CPlatformProfileRegistry;

/*-------------------------------------------------------------------------*/

/** Resolves a profile with its parents and the layers over it: objects merge by member, lists are replaced as a whole. A cycle of parents is an error. */
class ASSETCONVERTERLIB_PUBLIC_CPP CPlatformProfileResolver
{
    public:

    explicit CPlatformProfileResolver( const CPlatformProfileRegistry& registry );

    ~CPlatformProfileResolver();

    /**
     *  The profile with its parents applied, and the digest of the result: of the id, the platforms, the facts, the defaults
     *  and the ratios, so that other texts or source marks do not change it. "sources" has an entry for every single value that
     *  has a mark: a value of a child does not take over the mark of the value it replaces
     */
    bool Resolve( const CORE::CString& profileId, CPlatformProfile& resolved, CORE::CString& digest, TPackProjectProblemVector& problems ) const;

    /** As Resolve(), with the overrides of the variant over the defaults. The digest is that of the profile without the overrides. False for a base profile */
    bool ResolveVariant( const CPackProjectVariant& variant, CPlatformProfile& resolved, CORE::CString& digest, TPackProjectProblemVector& problems ) const;

    /**
     *  Every value with its origin, in the order of the paths: "facts.*", "defaults.*", "ratios.*" and, for a placement that
     *  names a format, "format". 'packRules' is laid over the defaults as the overrides are; it and the placement may be NULL
     */
    bool GetEffectiveValues( const CPackProjectVariant& variant, const CORE::CDataNode* packRules, const CPackProjectPlacement* placement, TPlatformProfileValueVector& values, TPackProjectProblemVector& problems ) const;

    /** A value by member names with "." between them, such as "image.maxSize" in the defaults; false for an object, a list or nothing */
    static bool FindValue( const CORE::CDataNode& document, const CORE::CString& path, CORE::CVariant& value );

    /** The texts of a list, by member names as FindValue(); such as "gpu.textureFamilies" in the facts */
    static bool FindList( const CORE::CDataNode& document, const CORE::CString& path, CORE::CString::StringVector& values );

    /** Lays the members of a document over another: objects merge by member, lists and single values are replaced as a whole */
    static void Merge( CORE::CDataNode& document, const CORE::CDataNode& overrides );

    /**
     *  "<container>:<encoding>" of the block format whose rate is nearest, such as "ktx:astc_6x6", from the texture families of the
     *  facts; empty when none fits. Without alpha the formats that keep none count too. For normals only formats that keep two
     *  precise channels count. Of two that are as near, the one with the better picture
     */
    static CORE::CString SelectTextureFormat( Float64 bitsPerPixel, const CORE::CString::StringVector& families, bool withAlpha, bool isNormalMap );

    private:

    CPlatformProfileResolver( const CPlatformProfileResolver& src );              /**< not implemented */
    CPlatformProfileResolver& operator=( const CPlatformProfileResolver& src );   /**< not implemented */

    const CPlatformProfileRegistry* m_registry;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H ? */
