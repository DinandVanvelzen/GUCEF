/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#ifndef GUCEF_ASSETSTORE_CASSETADJUSTMENTKIND_H
#define GUCEF_ASSETSTORE_CASSETADJUSTMENTKIND_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_ASSETSTORE_MACROS_H
#include "gucefASSETSTORE_macros.h"
#define GUCEF_ASSETSTORE_MACROS_H
#endif /* GUCEF_ASSETSTORE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One row of the adjustment kind table (CAssetAdjustmentKindTable): what an adjustment file of this kind is, the tier it is
 *  materialised in ("intermediate" or "target", with the target ids it is valid for), where it is placed relative to the place
 *  of its asset in that tier, which file names it may have, how large it may be, what reads it and what a change of it makes
 *  the pipeline do ("reimport", "recook", "overlay").
 *
 *  The placement is a path template: "{stem}" is the file name of the asset without its extension, "{name}" one path part
 *  chosen by the author of the entry; every other character is literal ("{stem}.rigedit.json", "{stem}.replace/{name}").
 *  The patterns are file name globs ('*' any run of characters, '?' one character) the last part of the path must match one of.
 *  An authored input is a file of the intermediate area that the conversion does not make and keeps (CPackStorageLayout::IsAuthoredInput()).
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetAdjustmentKind : public CORE::CIDataNodeSerializable
{
    public:

    static const CORE::CString EffectReimport;      /**< "reimport": the intermediate of the asset is made again */
    static const CORE::CString EffectRecook;        /**< "recook": the cook of the asset runs again from its intermediate */
    static const CORE::CString EffectOverlay;       /**< "overlay": applied on the cooked files, no import or cook */

    CORE::CString kind;
    CORE::CString tier;                          /**< CAssetRevisionEntry::TierIntermediate or TierTarget */
    CORE::CString::StringSet targets;            /**< for the target tier: the target ids the kind is valid for */
    CORE::CString placement;
    CORE::CString::StringVector patterns;
    UInt64 maxBytes;                             /**< 0: the limit of the service */
    CORE::CString consumer;
    CORE::CString effect;
    bool authoredInput;
    bool addsFiles;

    CAssetAdjustmentKind( void );
    virtual ~CAssetAdjustmentKind() GUCEF_VIRTUAL_OVERRIDE;

    /** Every member back to its default */
    void Clear( void );

    /** Whether the row is complete: a kind, a known tier and effect, a placement with at most one "{stem}" at its start, targets for the target tier */
    bool IsValid( CORE::CString& problem ) const;

    /** Whether the relative path of an entry fits the placement for the asset whose file name without extension is 'assetStem' */
    bool MatchesPlacement( const CORE::CString& relativePath, const CORE::CString& assetStem ) const;

    /** Whether a path of any depth ends in a file this placement makes, for any asset (a path, or a bare name, of the intermediate area) */
    bool MatchesPlacementOfAnyAsset( const CORE::CString& path ) const;

    /** Whether the last part of the path matches one of the patterns; true when there are none */
    bool MatchesPattern( const CORE::CString& path ) const;

    /** A glob of '*' and '?' on the text */
    static bool MatchesGlob( const CORE::CString& text, const CORE::CString& glob );

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETADJUSTMENTKIND_H ? */
