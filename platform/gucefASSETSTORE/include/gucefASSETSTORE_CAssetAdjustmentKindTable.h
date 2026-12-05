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

#ifndef GUCEF_ASSETSTORE_CASSETADJUSTMENTKINDTABLE_H
#define GUCEF_ASSETSTORE_CASSETADJUSTMENTKINDTABLE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETSTORE_CASSETADJUSTMENTKIND_H
#include "gucefASSETSTORE_CAssetAdjustmentKind.h"
#define GUCEF_ASSETSTORE_CASSETADJUSTMENTKIND_H
#endif /* GUCEF_ASSETSTORE_CASSETADJUSTMENTKIND_H ? */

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
 *  The kinds of adjustment files an asset revision can hold, one row (CAssetAdjustmentKind) per kind. The built-in rows are a
 *  data document made in code (GetBuiltInDocument()); a configuration can add kinds and narrow the built-in ones (fewer
 *  targets, fewer file name patterns, a lower size limit) but not change their tier, placement or effect.
 *
 *  Built in: "rig-edit", "rig-mapping", "clip", "clip-meta", "material-params", "texture-replacement", "mesh-replacement" and
 *  "conversion-override" in the intermediate tier, all authored inputs; "ogre-material", "ogre-lod" (adds files) and
 *  "ogre-particle" for the target "ogre"; "ogrenext-hlms" for the target "ogrenext".
 *
 *  Serialized as an object with an array "kinds" of the rows.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetAdjustmentKindTable : public CORE::CIDataNodeSerializable
{
    public:

    typedef GUCEF::vector< CAssetAdjustmentKind > TKindVector;

    CAssetAdjustmentKindTable( void );
    virtual ~CAssetAdjustmentKindTable() GUCEF_VIRTUAL_OVERRIDE;

    /** No rows */
    void Clear( void );

    /** The built-in rows only */
    void LoadBuiltIn( void );

    /** The document of the built-in rows */
    static void GetBuiltInDocument( CORE::CDataNode& document );

    /**
     *  Applies the rows of a configuration (an object with an array "kinds", or the array itself): a new kind is added when its row
     *  is valid; a kind the table has is narrowed. False with the problem, and the table unchanged, when a row is invalid or
     *  would change the tier, placement or effect of a kind the table has.
     */
    bool ApplyConfiguration( const CORE::CDataNode& configuration, CORE::CString& problem );

    /** The row of the kind, GUCEF_NULL when there is none */
    const CAssetAdjustmentKind* Find( const CORE::CString& kind ) const;

    const TKindVector& GetKinds( void ) const;

    /** Whether the path (of any depth, or a bare name) is a file of the intermediate area that a row with authoredInput places */
    bool IsAuthoredInput( const CORE::CString& path ) const;

    /**
     *  The placements of the authored inputs of the intermediate area, the form the converter takes them in
     *  (ASSETCONVERTER::CAuthoredInputFiles): one per row with authoredInput, and for a row whose file name is "{name}"
     *  alone one per file name pattern with the pattern in place of the name ("{stem}.replace/{name}" and "*.png" give
     *  "{stem}.replace/{name}.png")
     */
    void GetAuthoredInputPlacements( CORE::CString::StringVector& placements ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    TKindVector m_kinds;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETADJUSTMENTKINDTABLE_H ? */
